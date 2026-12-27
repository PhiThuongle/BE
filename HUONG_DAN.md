# Hướng dẫn — BE (Broadcast Encryption, Bảng 3)

Lược đồ BE dùng OpenSSL (đường cong secp256r1). Repo này đã bỏ thư mục lồng, mọi thứ ở gốc:

```
BE\
  chay_BE.bat        file chạy (menu hoặc tham số)
  bin\  bench_be.exe (benchmark), BroadcastEncryption.exe (demo)
  src\  mã nguồn + CMakeLists.txt + fixes.patch
  ket_qua\<ngày_giờ>\  mỗi lần chạy một thư mục (tự sinh)
```

## Chạy trên Windows
- Nhấp đúp `chay_BE.bat` → chọn benchmark hoặc demo → nhập số lần chạy và cấu hình.
- Hoặc dòng lệnh:
  ```
  bin\bench_be.exe <so_lan> <file.csv> [N k G] [N k G] ...
  ```
  `N` = tổng số người dùng, `k` = số người mỗi nhóm, `G` = số nhóm (cần `k*G <= N`).
  Không nhập `N k G` thì chạy 5 cấu hình mặc định: (50,5,4) (60,6,4) (70,7,4) (80,8,4) (90,10,4).

## Kết quả
Mỗi lần chạy tạo `ket_qua\<ngày_giờ>\` gồm CSV (có cột cấu hình máy), báo cáo `_report.txt`,
`cau_hinh_may.txt`, `tham_so.txt`.

## Build lại từ mã nguồn
Cần C++17 + OpenSSL. (Windows: dùng MSYS2 UCRT64, `pacman -S mingw-w64-ucrt-x86_64-{gcc,cmake,openssl}`.)
```
cmake -S src -B build && cmake --build build      # -> src/bin/bench_be
```

## Chạy tự động trên GitHub (Actions)
Vào tab **Actions** → chọn workflow → **Run workflow**. GitHub tự build và chạy benchmark,
rồi tạo artifact `ket-qua-BE` để tải về.
