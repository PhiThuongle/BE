# So sánh với các lược đồ khác (Bảng 1 trong bài báo)

So sánh lược đồ BE đề xuất với hai lược đồ liên quan nhất:
- **[21] Kolonelos, Malavolta, Wee** — *Distributed Broadcast Encryption from Bilinear Groups* (ASIACRYPT 2023): lược đồ tiêu biểu loại bỏ vấn đề key escrow.
- **[30] Le, Le, Susilo, Trinh** — *Identity-based multi-group threshold broadcast encryption* (Comput. Stand. Interfaces, 2026): lược đồ BE duy nhất hiện có vừa hỗ trợ giải mã phân tán vừa mã hóa đồng thời cho nhiều nhóm người dùng.

| Lược đồ | Kích thước khóa giải mã (bí mật) | Kích thước bản mã | Thời gian mã hóa | Thời gian giải mã | Loại bỏ key escrow | Giải mã phân tán | Không dùng pairing | Cập nhật param khi có người mới | An toàn |
|---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **[21]** Kolonelos et al. | 3L (1) | 2 | 2·\|S\|·E | 2P + 1E | Không hoàn toàn | Không | Không | L | Selective + q-type |
| **[30]** Le et al. | O(L²) (k) | 2 | (\|S\| + k)·E | 2P + (\|S\| + 2t)·E | Không | Có | Không | Không | Selective + q-type |
| **Lược đồ đề xuất (Ours)** | 1 (1) | \|S\| | \|S\|·E | \|Sⱼ\|·E | **Hoàn toàn** | **Có** | **Có** | **1** | Selective + static |

**Ký hiệu:** `L` = số người dùng tối đa của hệ; `|S|` = số người dùng trong tập đích; `k` = số nhóm;
`|Sⱼ|` = số người dùng trong nhóm j; `t` = ngưỡng (t ≤ |Sⱼ|); `E` = phép lũy thừa (exponentiation);
`P` = phép pairing.

## Nhận xét
- Lược đồ đề xuất là lược đồ BE **đầu tiên** đồng thời có ba tính chất quan trọng: **loại bỏ hoàn toàn**
  vấn đề key escrow, **giải mã phân tán**, và xây dựng **hoàn toàn trên mật mã đường cong elliptic (ECC)**
  — tức không cần phép pairing.
- Hai lược đồ [21] và [30] đều dựa trên các **giả thiết q-type** tương đối phức tạp, trong khi lược đồ
  đề xuất được chứng minh an toàn dưới giả thiết **gần với DDH** (Decisional Diffie–Hellman).
- Về chi phí: lược đồ đề xuất không dùng pairing (`P`), còn [21] và [30] cần `2P` khi giải mã. Phần đo
  thời gian thực tế (BE so với Le et al. [30]) xem ở repo benchmark: BE (OpenSSL) tại đây và MTBE
  (RELIC) tại https://github.com/PhiThuongle/MBTE.

> Nguồn: Bảng 1, bài báo *"An Efficient Broadcast Encryption Scheme Supporting Decentralized Decryption"*.
