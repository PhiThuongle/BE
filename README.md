# BE — Thực nghiệm Broadcast Encryption (Bảng 3 & Bảng 4)

Dựa trên repo gốc https://github.com/VietCuongTrinh/BE, đã sửa để biên dịch và chạy được,
kèm chương trình benchmark và xuất kết quả (có cấu hình máy).

- **BE** (OpenSSL, secp256r1) — benchmark Bảng 3: `BE/`
- **MTBE** (RELIC, BLS12-381), lược đồ Le et al. — benchmark Bảng 4: `MTBE/`
- File chạy: `chay_thuc_nghiem.bat`, `BE/chay_BE.bat`, `MTBE/chay_MTBE.bat`
- Bản `.exe` trong `bin/` là Windows x64 tĩnh. Mã nguồn + `CMakeLists.txt` trong `src/`.

Xem chi tiết và cách build trong **HUONG_DAN.md**.
