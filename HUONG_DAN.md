> **Lưu ý:** phần MTBE (Le et al., Bảng 4) đã tách sang repo riêng https://github.com/PhiThuongle/MBTE — các hướng dẫn MTBE dưới đây áp dụng cho repo đó.

# Thực nghiệm BE (Bảng 3) và MTBE (Bảng 4)

```
BE-ThucNghiem\
  chay_thuc_nghiem.bat     file chạy chính (menu hoặc tham số dòng lệnh)
  BE\    bin\  bench_be.exe, BroadcastEncryption.exe (demo)     src\  mã nguồn BE (OpenSSL)
  MTBE\  bin\  bench_mtbe.exe, mtbe.exe (demo)                  src\  mã nguồn Le et al. (RELIC)
  ket_qua\<ngày_giờ>\      mỗi lần chạy tạo một thư mục riêng
```
Nguồn: https://github.com/VietCuongTrinh/BE (commit 4d3f4e3), đã sửa để biên dịch và chạy được
(chi tiết sửa đổi trong `BE\src\fixes.patch`, `MTBE\src\fixes.patch`).

## Cách chạy

**Menu:** nhấp đúp `chay_thuc_nghiem.bat` → chọn hệ mã hóa (BE / MTBE / cả hai / demo) → số lần chạy
(mặc định 30) → cấu hình mặc định của bảng hoặc tự nhập từng bộ `N k G`.

**Tham số dòng lệnh** (mở Command Prompt tại thư mục này):
```
chay_thuc_nghiem.bat <be|mtbe|all> [so_lan] [N k G] [N k G] ...

chay_thuc_nghiem.bat be 30                    :: 5 cấu hình mặc định của Bảng 3
chay_thuc_nghiem.bat mtbe 50 40 4 4 80 8 4    :: MTBE, 50 lần, 2 cấu hình tự chọn
chay_thuc_nghiem.bat all 30 100 10 4          :: cả hai hệ mã hóa, cấu hình N=100 k=10 G=4
```
- `N` = tổng số người dùng, `k` = số người mỗi nhóm (BE) hoặc ngưỡng `t` (MTBE), `G` = số nhóm.
- Mặc định: (50,5,4) (60,6,4) (70,7,4) (80,8,4) (90,10,4).
- Giới hạn: BE cần `k·G ≤ N`; MTBE cần `N ≤ 100`, `G ≤ 10`, `t ≤ N/G` (giới hạn trong `params.h`).

Có thể gọi trực tiếp exe: `BE\bin\bench_be.exe <so_lan> <file.csv> [N k G ...]` (MTBE tương tự).

## Kết quả (trong `ket_qua\<ngày_giờ>\`)
| File | Nội dung |
|---|---|
| `BE_table3_results.csv`, `MTBE_table4_results.csv` | Mỗi dòng một cấu hình: trung bình và độ lệch chuẩn (ms) của mã hóa, giải mã từng phần, giải mã cộng tác, số lần giải mã đúng, **kèm cấu hình máy** (CPU, xung, số nhân/luồng, RAM, hệ điều hành, trình biên dịch, thư viện) |
| `*_results_report.txt` | Báo cáo đọc được: cấu hình máy, giao thức thực nghiệm, bảng kết quả |
| `cau_hinh_may.txt` | Cấu hình chi tiết lấy từ Windows: hãng/model, mainboard, CPU, cache, RAM từng thanh và bus, phiên bản Windows, power plan, cắm sạc hay dùng pin |
| `tham_so.txt` | Hệ mã hóa, số lần chạy, các cấu hình đã chọn |

Để số liệu ổn định: cắm sạc (laptop), chọn power plan High performance, tắt các chương trình nặng.

## Cách hiểu cấu hình (cần đối chiếu với bài báo)
- **BE:** KeyGen cho N người; chính sách = G nhóm rời nhau, mỗi nhóm k người nối bằng AND, các nhóm
  nối bằng OR. Giải mã từng phần = **tổng thời gian của k thành viên nhóm 1** (cột PDec/user là trung
  bình mỗi người). Giải mã cộng tác = gộp k khóa thành phần. Cột OK: số lần khóa khôi phục == g^s.
- **MTBE:** N người chia đều vào G nhóm (người u thuộc nhóm (u−1) mod G), ngưỡng t. Giải mã từng phần =
  tổng thời gian của t người đầu nhóm 0; Recover từ t khóa thành phần.
- Thời gian mã hóa không gồm Setup/KeyGen. Mỗi cấu hình có 1 lần chạy khởi động không tính.

**Cảnh báo về MTBE:** bản cài đặt Le et al. trong repo là bản rút gọn, khóa khôi phục **không khớp**
khóa phiên lúc mã hóa (cột OK = 0). Số pairing/phép mũ vẫn tương ứng nên đo được chi phí, nhưng cần ghi
chú điều này nếu dùng số liệu. RELIC được build với ARITH=easy (C thuần), chậm hơn bản dùng GMP/asm.

## Tự build lại (nếu sửa code)
Dùng MSYS2 (https://www.msys2.org), mở "MSYS2 UCRT64":
```
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-openssl git make
cmake -S BE/src -B build_be -G "MSYS Makefiles" && cmake --build build_be     # -> BE/src/bin/

git clone https://github.com/relic-toolkit/relic.git
cmake -S relic -B relic/build -G "MSYS Makefiles" -DALLOC=DYNAMIC -DFP_PRIME=381 -DARITH=easy \
      -DCHECK=off -DTESTS=0 -DBENCH=0 -DWSIZE=64 -DSHLIB=OFF -DOPSYS=WINDOWS -DSEED=WCGR \
      -DCMAKE_INSTALL_PREFIX=$HOME/relic-inst
cmake --build relic/build && cmake --install relic/build
cmake -S MTBE/src -B build_mtbe -G "MSYS Makefiles" -DRELIC_ROOT=$HOME/relic-inst && cmake --build build_mtbe
```
