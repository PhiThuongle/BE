# BE — Broadcast Encryption (benchmark Bảng 3)

Lược đồ BE (OpenSSL, secp256r1), dựa trên repo gốc https://github.com/VietCuongTrinh/BE,
đã sửa để biên dịch và chạy được, kèm chương trình benchmark và xuất kết quả (có cấu hình máy).

- Mã nguồn + `CMakeLists.txt` trong `BE/src/`; bản `.exe` Windows x64 tĩnh trong `BE/bin/`.
- File chạy trên Windows: `BE/chay_BE.bat`.
- Chi tiết: `HUONG_DAN.md`. Các sửa đổi so với repo gốc: `BE/src/fixes.patch`.

> Lược đồ **MTBE** (Le et al., RELIC/BLS12-381, Bảng 4) đã tách sang repo riêng:
> https://github.com/PhiThuongle/MBTE
