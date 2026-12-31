# Báo cáo tuần 4 — Hoàn thiện, phản ánh & chuẩn bị vấn đáp

**Đề tài:** Trie and Patricia Trie for Dictionary Lookup  
**Môn:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`) — GVHD: Huỳnh Xuân Phụng  
**Nhóm thực hiện:** Trần Trọng Nghĩa (25110046), Trần Việt Tiến (25110064)

---

## 1. Tiến độ tuần 4

- Hoàn thiện **Báo cáo cuối kỳ** tại [reports/final_report.md](final_report.md) (tổng hợp toàn bộ thiết kế, độ phức tạp $O(L)$, bảng ánh xạ yêu cầu $\rightarrow$ code, kết quả test T1–T4, bảng benchmark có cột **bytes**, thí nghiệm tối ưu `CompactPatricia`, *Self-Explanation*, hạn chế, hướng phát triển nếu có thêm 2 tuần, và phản ánh cá nhân).
- Hoàn thiện nhật ký sử dụng AI đủ 4 tuần tại [docs/ai_log.md](../docs/ai_log.md).
- Chuẩn bị bộ **10 câu hỏi Q&A vấn đáp** (bên dưới) bám sát nhóm `TREE` (Appendix B) của Rubric.
- Rà soát repo sạch (không dính file `.exe`), đảm bảo cả hai thành viên đều có commit rõ ràng trên tài khoản riêng.

---

## 2. Bộ 10 câu hỏi & trả lời chuẩn bị vấn đáp (Defense Q&A)

1. **Tại sao thời gian tra cứu trên Trie là $O(L)$ mà không phải $O(\log n)$ hay $O(n)$?**  
   *Trả lời:* Tại mỗi node, ký tự tiếp theo của từ `word[i]` xác định duy nhất nhánh con qua chỉ số `word[i] - 'a'` ($O(1)$). Số bước tối đa chỉ phụ thuộc độ dài khóa $L$, không phụ thuộc tổng số từ $n$ trong từ điển.

2. **Trong `PatriciaTrie`, nén đường đi tiết kiệm bộ nhớ bằng cách nào? Nếu 2 từ khác nhau hoàn toàn ngay từ ký tự đầu thì có tiết kiệm không?**  
   *Trả lời:* Patricia gộp mọi chuỗi node bậc 1 (không phân nhánh, không phải cuối từ) thành 1 cạnh có nhãn chuỗi `label`. Nếu 2 từ khác nhau ngay ký tự đầu (vd `"cat"` và `"dog"`), Standard Trie cần `1 + 3 + 3 = 7` node, còn Patricia chỉ cần `1 + 2 = 3` node (vẫn tiết kiệm mạnh nhờ gộp phần đuôi của mỗi từ).

3. **Thứ tự chèn từ có làm thay đổi số node / số cạnh của `StandardTrie` và `PatriciaTrie` không?**  
   *Trả lời:* Không. Cả `Sorted` và `Shuffled` trên 25.322 từ đều cho đúng `63.573` node (Standard) và `31.206` node (Patricia), vì hình dạng cây chỉ phụ thuộc tập tiền tố chung của dữ liệu (khác với BST không cân bằng).

4. **Lần tay khi chèn `"car"`, `"card"`, `"cat"` vào `PatriciaTrie` có mấy lần tách cạnh?**  
   *Trả lời:* 1 lần khi chèn `"cat"`. `"car"` tạo node `"car"*`; `"card"` đi hết `"car"` tạo con `"d"*`; khi chèn `"cat"`, `lcp("cat", "car") = 2 < 3` nên tách `"car"` thành node trung gian `"ca"` (`isEndOfWord = 0`), node cũ rút nhãn còn `"r"*` (giữ con `"d"*`), và thêm nhánh mới `"t"*`.

5. **Khi chèn `"car"` vào `PatriciaTrie` đã có sẵn `"card"` thì xử lý ra sao?**  
   *Trả lời:* `lcp = 3 == word.size() < child->label.size()` (4). Ta tách `"card"` thành node trung gian `"car"` với `isEndOfWord = 1` và node con `"d"` với `isEndOfWord = 1`, **không** tạo thêm node lá mới cho `"car"`.

6. **Vì sao trong `autocompletePatriciaTrie`, tiền tố `"doo"` vẫn tìm được `"door"` dù không có node nào mang đúng chuỗi `"doo"`?**  
   *Trả lời:* Khi `idx + lcp == prefix.size()` và `lcp < child->label.size()` (khớp giữa cạnh `"or"`), hàm ghép `current = prefix.substr(0, idx) + child->label` (`"door"`) rồi gọi DFS từ `child`.

7. **Tại sao trên tập từ tiếng Anh xáo trộn (`Shuffled`), `Exact lookup` của `StandardTrie` (6,30 ms) lại gần ngang `PatriciaTrie` (6,23 ms), nhưng trên tập `Adversarial` (200 ký tự) Patricia nhanh hơn gấp 2,37 lần?**  
   *Trả lời:* Với từ tiếng Anh ngắn, `StandardTrie` truy cập mảng trực tiếp không tốn chi phí `std::string::compare`. Khi có tiền tố chung dài 200 ký tự, `StandardTrie` phải nhảy 200 con trỏ trên heap (nhiều *cache miss*), trong khi `PatriciaTrie` đi qua 1 cạnh nén duy nhất.

8. **Thí nghiệm tối ưu `CompactPatriciaTrie` thay `children[26]` bằng `std::vector` đánh đổi gì?**  
   *Trả lời:* Giảm 70,43% bộ nhớ node + con trỏ (`7.739.088` $\rightarrow$ `2.288.184` bytes), tra cứu/DFS nhanh hơn nhờ node nhỏ dễ nằm trong cache và không quét 26 ô `NULL`. Đổi lại thời gian `insert` tăng nhẹ (`4,65` $\rightarrow$ `5,18` ms) do phải tìm tuyến tính và dịch phần tử khi chèn giữ thứ tự bằng `insertChildSorted`.

9. **Làm sao kiểm chứng kết quả `autocomplete` của cả hai Trie là đúng trên 25.322 từ?**  
   *Trả lời:* Dùng `std::set<std::string>` làm *oracle* độc lập: gọi `lower_bound(prefix)` rồi lấy tối đa 10 phần tử liên tiếp còn bắt đầu bằng `prefix`, sau đó `assert` bằng đúng output của cả hai Trie trên 507 tiền tố (và 10.130 exact queries).

10. **Nếu thầy yêu cầu thêm hàm `deleteWord` trực tiếp trên `PatriciaTrie` (Live Modification), cần lưu ý gì?**  
    *Trả lời:* Tìm đến node cuối từ, tắt cờ `isEndOfWord = 0`. Nếu node đó không có con (là lá) thì xóa node và kiểm tra node cha: nếu node cha không phải gốc, `isEndOfWord == 0` và chỉ còn đúng **1 con**, ta phải **gộp (`merge`)** nhãn của node cha với node con đó để bảo toàn tính nén của cây Patricia.

---

## 3. Ánh xạ yêu cầu & Phản ánh

Xem chi tiết tại mục **3 (Code Mapping)**, mục **8 (Limitations & 2-week plan)** và mục **9 (Reflection)** trong [reports/final_report.md](final_report.md).
