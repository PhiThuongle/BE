/********************************************************************
*
* bench_be.cpp
*
* Benchmark reproducing Table 3 (our BE scheme, OpenSSL secp256r1).
*
* Setting "N users, k per group, G groups":
*   - N users are registered (KeyGen for all N).
*   - Target policy: G disjoint groups of k users,
*       (u1 AND ... AND uk) OR (u_{k+1} AND ... AND u_{2k}) OR ...
*   - Encryption            : Encrypt(policy) -> header
*   - Partial decryption    : the k members of group 1 each run
*                             PartialDecrypt; reported = total for k users
*                             (per-user average is also given)
*   - Collaborative decrypt : CollaborativeDecrypt on the k partial keys
*   - Each run checks that the recovered key equals g^s from Encrypt.
*
* Usage:
*   bench_be [runs] [out.csv]                  5 settings of Table 3
*   bench_be <runs> <out.csv> N k G [N k G...] custom settings
*
* Output:
*   out.csv          one row per setting, incl. machine configuration
*   out_report.txt   machine configuration + parameters + result table
*
********************************************************************/

#include "be.h"
#include "sysinfo.h"

#include <openssl/crypto.h>

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace BE;
using Clock = std::chrono::steady_clock;

struct Setting { int N; int k; int G; };

struct Stat
{
    std::vector<double> v;
    void add(double x) { v.push_back(x); }
    double mean() const
    {
        double s = 0; for(double x : v) s += x;
        return v.empty() ? 0 : s / v.size();
    }
    double sd() const
    {
        if(v.size() < 2) return 0;
        double m = mean(), s = 0;
        for(double x : v) s += (x - m) * (x - m);
        return std::sqrt(s / (v.size() - 1));
    }
};

static double ms(Clock::time_point a, Clock::time_point b)
{
    return std::chrono::duration<double, std::milli>(b - a).count();
}

static std::string BuildPolicy(int k, int G)
{
    std::string p;
    uint32_t uid = 1;
    for(int g = 0; g < G; ++g)
    {
        if(g) p += " OR ";
        p += "(";
        for(int i = 0; i < k; ++i)
        {
            if(i) p += " AND ";
            p += std::to_string(uid++);
        }
        p += ")";
    }
    return p;
}

static std::string ReportName(const std::string& csv)
{
    size_t dot = csv.find_last_of('.');
    size_t sep = csv.find_last_of("/\\");
    std::string base = (dot != std::string::npos && (sep == std::string::npos || dot > sep))
                       ? csv.substr(0, dot) : csv;
    return base + "_report.txt";
}

int main(int argc, char** argv)
{
    int runs = (argc > 1) ? std::atoi(argv[1]) : 30;
    std::string csv = (argc > 2) ? argv[2] : "table3_results.csv";
    if(runs < 1) runs = 1;

    std::vector<Setting> settings = {
        {50, 5, 4}, {60, 6, 4}, {70, 7, 4}, {80, 8, 4}, {90, 10, 4}
    };
    if(argc > 3)
    {
        if((argc - 3) % 3 != 0)
        {
            std::cerr << "Usage: bench_be <runs> <out.csv> N k G [N k G ...]\n";
            return 1;
        }
        settings.clear();
        for(int i = 3; i + 2 < argc; i += 3)
            settings.push_back({ std::atoi(argv[i]), std::atoi(argv[i + 1]), std::atoi(argv[i + 2]) });
    }

    const std::string library = std::string(OpenSSL_version(OPENSSL_VERSION)) + ", curve secp256r1";
    MachineInfo mi = GetMachineInfo();
    std::string machine = MachineInfoText(mi, library);

    std::ostringstream table;
    table << std::left << std::setw(34) << "Cau hinh"
          << std::right << std::setw(10) << "MaHoa(ms)"
          << std::setw(14) << "GMphan(ms)"
          << std::setw(12) << "GM/nguoi"
          << std::setw(11) << "GMhtac(ms)"
          << std::setw(9) << "DUNG" << "\n";

    std::cout << "==========================================================\n"
              << " Benchmark Bang 3 - he ma hoa BE (OpenSSL, secp256r1)\n"
              << "==========================================================\n"
              << machine
              << "So lan chay/cau hinh : " << runs << " (+1 lan khoi dong, khong tinh)\n\n"
              << table.str();

    std::ofstream out(csv);
    if(!out)
    {
        std::cerr << "Cannot write " << csv << "\n";
        return 1;
    }
    out << "setting,N,k,G,runs,correct_runs,"
           "enc_ms_mean,enc_ms_sd,"
           "pdec_total_ms_mean,pdec_total_ms_sd,pdec_per_user_ms_mean,"
           "cdec_ms_mean,cdec_ms_sd,"
           "timestamp,computer,cpu,cpu_mhz,cores,threads,ram_gb,os,compiler,library\n";

    for(const auto& s : settings)
    {
        if(s.N < 1 || s.k < 1 || s.G < 1 || s.k * s.G > s.N)
        {
            std::cerr << "Invalid setting N=" << s.N << " k=" << s.k << " G=" << s.G
                      << " (need k*G <= N)\n";
            return 1;
        }

        BroadcastEncryption be;
        if(!be.Setup()) { std::cerr << "Setup failed\n"; return 1; }

        std::vector<User> users(s.N);
        for(int i = 0; i < s.N; ++i)
        {
            users[i].id = i + 1;
            users[i].name = "user" + std::to_string(i + 1);
            if(!be.KeyGen(users[i])) { std::cerr << "KeyGen failed\n"; return 1; }
        }

        const std::string policy = BuildPolicy(s.k, s.G);

        std::vector<uint32_t> group1;
        for(int i = 0; i < s.k; ++i) group1.push_back(i + 1);

        Stat enc, pdec, cdec;
        int correct = 0;

        for(int r = 0; r <= runs; ++r)
        {
            Header hdr;
            SessionKey orig;

            auto t0 = Clock::now();
            bool ok = be.Encrypt(policy, hdr, orig);
            auto t1 = Clock::now();
            if(!ok) { std::cerr << "Encrypt failed\n"; return 1; }

            std::vector<PartialKey> partials(s.k);
            auto t2 = Clock::now();
            for(int i = 0; i < s.k; ++i)
            {
                if(!be.PartialDecrypt(hdr, users[i], group1, partials[i]))
                {
                    std::cerr << "PartialDecrypt failed (user " << i + 1 << ")\n";
                    return 1;
                }
            }
            auto t3 = Clock::now();

            SessionKey rec;
            auto t4 = Clock::now();
            ok = be.CollaborativeDecrypt(hdr, partials, rec);
            auto t5 = Clock::now();
            if(!ok) { std::cerr << "CollaborativeDecrypt failed\n"; return 1; }

            if(r == 0) continue;   // warm-up

            enc.add(ms(t0, t1));
            pdec.add(ms(t2, t3));
            cdec.add(ms(t4, t5));

            if(PointEqual(*be.GetPublicParameters().ecc, orig.K.get(), rec.K.get()))
                ++correct;
        }

        char name[96];
        std::snprintf(name, sizeof(name), "%d_users_%d_per_group_%d_groups", s.N, s.k, s.G);

        std::ostringstream row;
        row << std::left << std::setw(34) << name << std::right << std::fixed
            << std::setprecision(3)
            << std::setw(10) << enc.mean()
            << std::setw(14) << pdec.mean()
            << std::setw(12) << pdec.mean() / s.k
            << std::setw(11) << cdec.mean()
            << std::setw(6) << correct << "/" << runs << "\n";
        std::cout << row.str() << std::flush;
        table << row.str();

        out << name << "," << s.N << "," << s.k << "," << s.G << "," << runs << ","
            << correct << "," << std::fixed << std::setprecision(4)
            << enc.mean() << "," << enc.sd() << ","
            << pdec.mean() << "," << pdec.sd() << "," << pdec.mean() / s.k << ","
            << cdec.mean() << "," << cdec.sd() << ","
            << mi.timestamp << "," << CsvSafe(mi.computer) << "," << CsvSafe(mi.cpu) << ","
            << mi.cpuMHz << "," << mi.physicalCores << "," << mi.logicalThreads << ","
            << std::setprecision(1) << mi.ramGB << "," << CsvSafe(mi.os) << ","
            << CsvSafe(mi.compiler) << "," << CsvSafe(library) << "\n";
    }

    std::string report = ReportName(csv);
    std::ofstream rep(report);
    rep << "Bang 3 - Hieu nang he ma hoa BE cua bai bao\n"
        << "========================================\n\n"
        << "[Cau hinh may]\n" << machine << "\n"
        << "[Giao thuc thuc nghiem]\n"
        << "So lan chay moi cau hinh: " << runs << " (+1 lan khoi dong, khong tinh); gia tri la trung binh (ms)\n"
        << "Chinh sach: G nhom roi nhau, moi nhom k nguoi noi bang AND, cac nhom noi bang OR\n"
        << "GMphan = tong thoi gian giai ma tung phan cua k thanh vien mot nhom\n"
        << "GMhtac = giai ma hop tac tu k khoa thanh phan\n"
        << "DUNG = so lan khoa khoi phuc == khoa da ma hoa\n\n"
        << "[Ket qua]\n" << table.str();

    std::cout << "\nKet qua da luu tai:\n  " << csv << "\n  " << report << "\n";
    return 0;
}
