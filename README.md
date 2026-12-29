# BE — Broadcast Encryption (benchmark Bảng 3)

Lược đồ BE (OpenSSL, secp256r1), dựa trên repo gốc https://github.com/VietCuongTrinh/BE,
đã sửa để biên dịch và chạy được, kèm chương trình benchmark và xuất kết quả (có cấu hình máy).

- Mã nguồn + `CMakeLists.txt` trong `src/`; bản `.exe` Windows x64 tĩnh trong `bin/`.
- File chạy trên Windows: `chay_BE.bat`.
- Chi tiết: `HUONG_DAN.md`. Các sửa đổi so với repo gốc: `src/fixes.patch`.

## So sánh với các lược đồ khác
Bảng so sánh đặc tính (Bảng 1 trong bài báo) với Kolonelos et al. [21] và Le et al. [30]: xem **[SO_SANH.md](SO_SANH.md)** (kèm **so_sanh.xlsx**).
