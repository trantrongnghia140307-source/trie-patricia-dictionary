# Báo cáo tuần 3 — Thực nghiệm, kiểm thử đa dạng & tối ưu hóa

**Đề tài:** Trie and Patricia Trie for Dictionary Lookup  
**Môn:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`) — GVHD: Huỳnh Xuân Phụng  
**Nhóm thực hiện:** Trần Trọng Nghĩa (25110046), Trần Việt Tiến (25110064)

---

## 1. Tiến độ tuần này

Trong tuần 3, nhóm em hoàn thiện toàn bộ tính năng, bộ kiểm thử đối chiếu và hệ thống đo đạc thực nghiệm:

- **Nạp từ điển quy mô lớn ($\ge 20.000$ từ):** Sử dụng tập `data/words.txt` gồm **25.322 từ** tiếng Anh thông dụng (`a–z`, từ `aa` đến `zooming`).
- **Kiểm thử đối chiếu Oracle (Test T4):** Bổ sung `testOracleComparison` trong `tests/test_tries.cpp`, dùng `std::set<std::string>` làm chuẩn đối chiếu độc lập cho **10.130 truy vấn tìm kiếm chính xác** (cả từ có và không có trong từ điển) và **507 truy vấn autocomplete** (`limit = 10`). Kết quả cả `StandardTrie` và `PatriciaTrie` trùng khớp 100% với `std::set`.
- **Benchmark đa dạng đầu vào (T5 & T6):** Mở rộng `src/main.cpp` để đo trên 3 kịch bản: từ điển đã sắp xếp (`sorted`), từ điển xáo trộn thứ tự (`shuffled`, seed cố định `42`), và tập đối kháng (`adversarial`) gồm 2.000 từ chung tiền tố 200 ký tự.
- **Thí nghiệm tối ưu bộ nhớ (`PatriciaCompact`):** Cài đặt biến thể `CompactPatriciaTrie` (`include/PatriciaCompact.hpp`, `src/PatriciaCompact.cpp`) thay mảng tĩnh `children[26]` bằng `std::vector<CompactPatriciaNode*>` sắp theo ký tự đầu, đo lại RAM và tốc độ để quyết định giữ hay bỏ.
- **Demo Autocomplete & Web:** Hoàn thiện demo tra cứu/gợi ý tối đa 10 từ trên CLI (`trie_benchmark.exe`) và giao diện web HTML (`web/index.html`, `web/server.py`, `src/web_engine.cpp`) gọi trực tiếp lõi C++.

---

## 2. Kết quả thực nghiệm trên các đầu vào khác nhau

Biên dịch và chạy với `g++ -std=c++17 -O2 -Wall -Wextra`:

### Bảng 1 — Từ điển 25.322 từ theo thứ tự sắp xếp (`Sorted`)

| Chỉ số | StandardTrie | PatriciaTrie | Ghi chú |
|---|---:|---:|---|
| Số từ | 25.322 | 25.322 | Khớp 100% |
| Số node (proxy) | 63.573 | 31.206 | Giảm **50,91%** |
| Số cạnh (proxy) | 63.572 | 31.205 | Giảm **50,91%** |
| Bộ nhớ struct (ước tính) | **13.731.768 bytes** (13,10 MB) | **7.739.088 bytes** (7,38 MB) | Giảm 43,64% (chưa tính heap `std::string`) |
| Thời gian chèn | 6,74 ms | 4,55 ms | Patricia nhanh hơn 1,48x |
| Exact lookup (50.644 truy vấn) | 6,42 ms | 4,73 ms | Patricia nhanh hơn 1,36x |
| Prefix search (5.000 truy vấn) | 4,73 ms | 2,94 ms | Patricia nhanh hơn 1,61x |

### Bảng 2 — Từ điển 25.322 từ xáo trộn ngẫu nhiên (`Shuffled`, `mt19937(42)`)

| Chỉ số | StandardTrie | PatriciaTrie | Ghi chú |
|---|---:|---:|---|
| Số node / cạnh | 63.573 / 63.572 | 31.206 / 31.205 | **Không đổi** khi đảo thứ tự |
| Bộ nhớ struct (ước tính) | **13.731.768 bytes** (13,10 MB) | **7.739.088 bytes** (7,38 MB) | Giảm 43,64% |
| Thời gian chèn | 8,10 ms | 6,25 ms | Chậm hơn `Sorted` do cache miss |
| Exact lookup (50.644 truy vấn) | 6,30 ms | 6,23 ms | Gần tương đương |
| Prefix search (5.000 truy vấn) | 11,23 ms | 4,67 ms | Patricia nhanh hơn 2,40x |

### Bảng 3 — Tập đối kháng (`Adversarial`: 2.000 từ chung tiền tố 200 ký tự)

| Chỉ số | StandardTrie | PatriciaTrie | Ghi chú |
|---|---:|---:|---|
| Số node / cạnh | 4.903 / 4.902 | 2.704 / 2.703 | Giảm **44,85%** |
| Bộ nhớ struct (ước tính) | **1.059.048 bytes** (1,01 MB) | **670.592 bytes** (0,64 MB) | Giảm 36,68% |
| Thời gian chèn | 0,92 ms | 0,46 ms | Patricia nhanh hơn 2,00x |
| Exact lookup (lặp 5x = 20.000 truy vấn) | 4,95 ms | 2,09 ms | Patricia nhanh hơn **2,37x** |
| Prefix search (2.000 truy vấn) | 3,41 ms | 1,27 ms | Patricia nhanh hơn **2,69x** |

---

## 3. So sánh Thực nghiệm vs Lý thuyết ($O(L)$) & Giải thích điểm bất ngờ

1. **Hình dạng cây bất biến theo thứ tự chèn:** Ở Bảng 1 và Bảng 2, dù thứ tự chèn bị xáo trộn hoàn toàn, số node và số cạnh của cả `StandardTrie` (63.573) và `PatriciaTrie` (31.206) đều giữ nguyên tuyệt đối. Điều này đúng với lý thuyết vì cấu trúc trie chỉ phụ thuộc vào *tập hợp các tiền tố chung* của khóa, không phụ thuộc thứ tự chèn (khác với BST thông thường).
2. **Vì sao trên từ điển thông thường (`Shuffled`), `Exact lookup` của `StandardTrie` (6,30 ms) có lúc gần bằng `PatriciaTrie` (6,23 ms)?**
   - Theo lý thuyết, cả hai đều có độ phức tạp **$O(L)$** theo độ dài khóa $L$.
   - Với các từ tiếng Anh thông thường (độ dài trung bình ngắn), `StandardTrie` chỉ cần 1 phép tính chỉ số mảng `children[ch - 'a']` ở mỗi ký tự, không tốn chi phí gọi `std::string::compare` hay quản lý chuỗi `label`.
   - Ngược lại, ở **tập đối kháng có tiền tố dài 200 ký tự** (Bảng 3), `StandardTrie` phải thực hiện 200 lần nhảy con trỏ rời rạc trên heap (gây nhiều *CPU cache miss*), trong khi `PatriciaTrie` gộp 200 ký tự đó thành 1 cạnh duy nhất nên tra cứu nhanh hơn **2,37 lần** và tìm tiền tố nhanh hơn **2,69 lần**.
3. **Vì sao `Prefix search` của Patricia nhanh hơn khi giới hạn 10 gợi ý?** Khi duyệt DFS thu thập từ, `StandardTrie` phải kiểm tra đủ 26 con ở mọi node trung gian không phân nhánh; `PatriciaTrie` bỏ qua toàn bộ các node bậc 1 đó.

---

## 4. Thí nghiệm tối ưu hóa: Mảng tĩnh `children[26]` vs `std::vector` (`CompactPatricia`)

- **Giả thuyết:** Trong `PatriciaTrie`, phần lớn các node (đặc biệt là node lá và node gần lá) chỉ có 0–2 con, nhưng mảng `children[26]` luôn chiếm cố định `26 * 8 = 208 bytes` trên mỗi node. Thay bằng `std::vector<CompactPatriciaNode*>` sắp thứ tự theo ký tự đầu sẽ giảm mạnh bộ nhớ.
- **Số liệu đo trên 25.322 từ (`data/words.txt`):**

| Chỉ số | `PatriciaTrie` (`children[26]`) | `CompactPatricia` (`std::vector`) | Thay đổi |
|---|---:|---:|---|
| Số node | 31.206 | 31.206 | Giữ nguyên |
| Bộ nhớ node + con trỏ | **7.739.088 bytes** (7,38 MB) | **2.288.184 bytes** (2,18 MB) | Giảm **70,43%** |
| Thời gian chèn | 4,65 ms | 5,18 ms | Chậm hơn ~11,4% |
| Exact lookup | 6,17 ms | 5,27 ms | Nhanh hơn ~14,6% |
| Prefix search (DFS) | 2,49 ms | 2,06 ms | Nhanh hơn ~17,3% |

- **Kết luận: GIỮ TỐI ƯU (`KEPT`).** Ngoài việc giảm hơn **5,45 MB** (70,43%) bộ nhớ con trỏ, `CompactPatricia` còn cho tốc độ tra cứu và DFS nhanh hơn nhẹ trên tập 25.322 từ vì kích thước node nhỏ giúp tăng tỷ lệ trúng CPU cache và hàm DFS chỉ cần duyệt đúng số con thực có thay vì quét 26 ô trống.

---

## 5. Điểm AI hỗ trợ chưa đạt & Cách khắc phục trong tuần 3

- **Vấn đề phát hiện:** Khi xây dựng hàm kiểm thử đối chiếu `std::set` cho `autocomplete`, phiên bản nháp ban đầu chỉ so sánh `search` từng từ đơn lẻ mà chưa đối chiếu danh sách 10 từ gợi ý theo thứ tự từ điển, và trong thí nghiệm bộ nhớ ban đầu chỉ nhân `nodeCount * sizeof(Node)` nên chưa tính dung lượng mảng động bên trong `std::vector`.
- **Khắc phục:** Nhóm em bổ sung vòng lặp kiểm tra `std::set::lower_bound` cho 507 tiền tố trong `testOracleComparison` và viết thêm hàm `estimateCompactPatriciaBytes` cộng cả `children.capacity() * sizeof(Node*)` để đo bộ nhớ công bằng hơn.

---

## 6. Phân công & Giải thích riêng của từng thành viên (Teach-back)

- **Trần Trọng Nghĩa (25110046):** Phụ trách `testOracleComparison` (`std::set`), chạy benchmark `Sorted` / `Shuffled` / `Adversarial`, tổng hợp bảng số liệu và phân tích *thực nghiệm vs lý thuyết*.
  - *Teach-back:* Em dùng `std::set::lower_bound(prefix)` làm oracle vì `std::set` lưu các từ theo thứ tự từ điển tăng dần; từ vị trí `lower_bound(prefix)`, ta chỉ cần duyệt tối đa 10 phần tử liên tiếp còn bắt đầu bằng `prefix` để đối chiếu với `autocomplete`. Điểm đáng chú ý khi đo là với từ tiếng Anh ngắn được xáo trộn, `StandardTrie` và `PatriciaTrie` cho tốc độ tra cứu gần tương đương (`6,30 ms` vs `6,23 ms`) nhờ `StandardTrie` truy cập mảng trực tiếp, nhưng khi gặp tiền tố dài 200 ký tự thì Patricia vượt trội hoàn toàn (`2,09 ms` vs `4,95 ms`) vì tránh được 200 lần nhảy con trỏ.
- **Trần Việt Tiến (25110064):** Phụ trách thiết kế và cài đặt `CompactPatriciaTrie`, viết hàm đo `estimateCompactPatriciaBytes` và đối chiếu trước/sau tối ưu.
  - *Teach-back:* Em giữ mảng `children` của mỗi node ở trạng thái **đã sắp xếp tăng dần theo `label[0]`** bằng `insertChildSorted`, nhờ vậy khi DFS `autocomplete` vẫn đảm bảo trả về kết quả đúng thứ tự từ điển mà không cần sắp xếp lại. Kết quả cho thấy bộ nhớ giảm từ `7.739.088 bytes` xuống `2.288.184 bytes` (~70,4%), đồng thời DFS không phải kiểm tra 26 ô `NULL` ở mỗi node nên nhanh hơn cả bản mảng tĩnh.

---

## 7. Nhật ký sử dụng AI

Xem chi tiết tại [docs/ai_log.md](../docs/ai_log.md).
