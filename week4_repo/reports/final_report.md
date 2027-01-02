# Báo cáo cuối kỳ — Trie and Patricia Trie for Dictionary Lookup

**Môn học:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`)  
**GVHD:** Huỳnh Xuân Phụng  
**Tài liệu tham khảo:** Donald E. Knuth, *The Art of Computer Programming (TAOCP)*, Vol. 3, Section 6.3 (*Digital Searching / Tries*).  
**Nhóm thực hiện:**
- Trần Trọng Nghĩa — MSSV `25110046` (GitHub: `trantrongnghia140307-source`)
- Trần Việt Tiến — MSSV `25110064` (GitHub: `VietTienAI`)

---

## 1. Phát biểu lại bài toán (Problem Restatement)

Xây dựng hai cấu trúc cây tìm kiếm số (*digital search trees*) để lưu trữ và tra cứu một từ điển tiếng Anh gồm **ít nhất 20.000 từ** (nhóm sử dụng **25.322 từ** chữ thường `a–z` trong `data/words.txt`):
1. **Standard Trie (Trie chuẩn):** mỗi cạnh biểu diễn đúng một ký tự.
2. **Patricia-style / Radix Trie (Trie nén đường đi):** mỗi cạnh biểu diễn một chuỗi con liên tiếp các ký tự.

Cả hai cấu trúc hỗ trợ cùng bộ thao tác: **thêm từ (`insert`)**, **tìm kiếm chính xác (`search`)**, và **tìm theo tiền tố / gợi ý tự động (`autocomplete`, tối đa 10 từ theo thứ tự từ điển)**. Sau đó tiến hành kiểm thử (lần tay, edge case, adversarial, đối chiếu oracle `std::set`), đo đạc và so sánh bộ nhớ (node, edge, bytes), thời gian tra cứu chính xác và tìm kiếm theo tiền tố.

---

## 2. Thiết kế & Giải thích cơ chế nén đường đi (Path Compression)

### 2.1. Cấu trúc dữ liệu
Cả ba biến thể đều được cài đặt bằng C++17 theo phong cách hướng thủ tục (`typedef struct`, hàm khởi tạo/giải phóng tường minh `init...`/`free...`, kiểm tra `NULL`, biên dịch sạch với `-Wall -Wextra`):

| Cấu trúc | Trường trong Node | Cách tổ chức nhánh con | Mục đích |
|---|---|---|---|
| `StandardTrie` | `children[26]`, `isEndOfWord` | Mảng tĩnh 26 con trỏ | Truy cập nhánh con $O(1)$, dễ lần tay |
| `PatriciaTrie` | `label`, `children[26]`, `isEndOfWord` | Mảng tĩnh 26 con trỏ theo `label[0]` | Nén đường đi, so sánh công bằng với `StandardTrie` |
| `CompactPatriciaTrie` | `label`, `children`, `isEndOfWord` | `std::vector` sắp theo `label[0]` | Thí nghiệm tối ưu bộ nhớ Tuần 3 |

### 2.2. Vì sao nén đường đi thay đổi hình dạng cây và tiết kiệm bộ nhớ?
- Trong `StandardTrie`, mọi chuỗi ký tự không rẽ nhánh (node bậc 1) vẫn tốn riêng **1 node và 1 cạnh cho mỗi ký tự**. Ví dụ từ `"door"` sau nhánh `"do"` vẫn cần thêm 2 node `'o'` và `'r'`.
- Trong `PatriciaTrie`, mọi dãy node chỉ có một con (và không đánh dấu kết thúc từ) được **gộp thành một cạnh duy nhất** mang nhãn `label`. Khi chèn một từ mới chỉ khớp một phần (`lcp < label.size()`), thuật toán thực hiện **tách cạnh (`splitNode`)** tại vị trí khác nhau đầu tiên.
- Nhờ vậy:
  - **Chiều cao cây giảm mạnh** (tối đa bằng số điểm phân nhánh trên đường đi thay vì độ dài từ).
  - **Số node và số cạnh giảm đáng kể** (50,91% trên tập 25.322 từ tiếng Anh; lên tới 99,2% trên ví dụ đối kháng 2 từ chung tiền tố 500 ký tự: 503 node $\rightarrow$ 4 node).
  - **Tăng tính cục bộ bộ nhớ (*cache locality*):** Ít nhảy con trỏ rời rạc trên heap khi gặp các chuỗi tiền tố dài.

---

## 3. Ánh xạ yêu cầu đề bài $\rightarrow$ Mã nguồn (Code Mapping)

| Yêu cầu đề bài | File | Hàm / Thành phần chính |
|---|---|---|
| 1. Standard character trie (`insert`, `search`, `autocomplete`) | `include/StandardTrie.hpp`, `src/StandardTrie.cpp` | `initStandardTrie`, `freeStandardTrie`, `insertStandardTrie`, `searchStandardTrie`, `autocompleteStandardTrie` |
| 2. Compressed Patricia/radix trie | `include/PatriciaTrie.hpp`, `src/PatriciaTrie.cpp` | `initPatriciaTrie`, `freePatriciaTrie`, `insertPatriciaTrie` (có tách node `splitNode`), `searchPatriciaTrie`, `autocompletePatriciaTrie` |
| 3. Nạp từ điển $\ge 20.000$ từ | `data/words.txt`, `src/main.cpp` | `loadWords` (25.322 từ từ `aa` đến `zooming`) |
| 4. Đo node/edge, bytes, lookup & prefix-search time | `src/main.cpp` | `runComparison`, `printBenchTable`, `runOptimizationExperiment` |
| 5. Tối ưu thử nghiệm (Tuần 3) | `include/PatriciaCompact.hpp`, `src/PatriciaCompact.cpp` | `insertCompactPatriciaTrie`, `insertChildSorted`, `estimateCompactPatriciaBytes` |
| 6. Kiểm thử (lần tay, edge, adversarial, oracle `std::set`) | `tests/test_tries.cpp`, `data/small.txt` | `testWeek1SevenWords`, `testHandTraceableExample`, `testEdgeCases`, `testLargeScaleCorrectness`, `testOracleComparison` |
| 7. Demo Autocomplete (tối đa 10 từ) | `src/main.cpp`, `src/web_engine.cpp`, `web/` | Chế độ tương tác CLI trong `main.cpp` và Web Demo HTML tại `web/index.html` + `web/server.py` |

---

## 4. Phân tích độ phức tạp (Complexity Analysis) & Bất biến

### 4.1. Độ phức tạp thời gian theo độ dài khóa $L$ (không theo $n$)
Gọi $L = |word|$ là độ dài từ cần tra/chèn, $P = |prefix|$ là độ dài tiền tố, và $|\Sigma| = 26$ là kích thước bảng chữ cái cố định (hằng số).

- **Tra cứu (`search`) trên `StandardTrie`:** Ở mỗi ký tự `word[i]`, chương trình tính chỉ số `word[i] - 'a'` và nhảy con trỏ trong **$O(1)$**. Số bước tối đa bằng $L$ $\Rightarrow$ thời gian **$O(L)$**. **Số lượng từ $n$ không xuất hiện trong công thức** vì từ mỗi node chỉ có đúng một nhánh ứng với ký tự kế tiếp, không phải so sánh hay duyệt qua các từ khác trong từ điển.
- **Tra cứu (`search`) trên `PatriciaTrie`:** Đường đi gồm tối đa $L$ node; tại mỗi node, hàm `word.compare(...)` so khớp các ký tự thuộc `label`. Vì tổng độ dài các nhãn cạnh dọc đường đi không vượt quá $L$, tổng số ký tự được so sánh vẫn là **$O(L)$** (nhưng số lần nhảy con trỏ giảm đi khi có cạnh nén).
- **Chèn (`insert`):** Cũng đi xuống tối đa $O(L)$ ký tự; với `PatriciaTrie`, thao tác tách cạnh `splitNode` chỉ xảy ra tối đa **1 lần** cho mỗi từ chèn (tạo 1 node trung gian, cắt chuỗi nhãn và gán con trỏ) nên vẫn là **$O(L)$**.
- **Tìm theo tiền tố (`autocomplete` với `limit = 10`):** Mất **$O(P)$** để định vị vị trí bắt đầu (kể cả khi `prefix` dừng giữa một nhãn cạnh ở `PatriciaTrie`), cộng thêm chi phí DFS thu thập tối đa 10 từ.
- **Không gian (`Space`):** Trường hợp xấu nhất (các từ không chia sẻ tiền tố): $O(\sum |word|)$. Trong thực tế với từ điển ngôn ngữ tự nhiên, `PatriciaTrie` nén bớt các node bậc 1 nên tiết kiệm ~50,9% số node và `CompactPatriciaTrie` tiếp tục loại bỏ các con trỏ `NULL` thừa trong mỗi node.

### 4.2. Bất biến (Invariants)
- **Vòng lặp `insertPatriciaTrie` / `searchPatriciaTrie`:** Tại đầu mỗi vòng lặp với chỉ số `idx`, ghép nối các nhãn trên đường đi từ `root` tới `curr` luôn đúng bằng tiền tố `word[0..idx-1]`; tại mọi node, các node con phân biệt nhau hoàn toàn ở ký tự đầu của `label` (nên không tồn tại 2 nhánh trùng ký tự đầu).
- **Đệ quy `collect*Words` (DFS):** Chuỗi đệm `current` luôn khớp với đường đi từ `root` tới `node`; nhánh con luôn được duyệt theo thứ tự `'a'` $\rightarrow$ `'z'` nên `results` luôn giữ thứ tự từ điển tăng dần và dừng ngay khi `results.size() == limit`.

---

## 5. Tổng hợp bằng chứng kiểm thử & Thực nghiệm

### 5.1. Kết quả Unit Test (`.\test_tries.exe` — `ALL TESTS PASSED!`)
| Mã test | Kịch bản | Kết quả |
|---|---|---|
| T1a | Lần tay 7 từ (`car, card, care, cat, dog, door, dot`) | `StandardTrie`: 13 node / 12 edge; `PatriciaTrie`: 10 node / 9 edge — khớp lần tay Tuần 1 |
| T1b | `data/small.txt` (10 từ) | `StandardTrie`: 19 node / 18 edge; `PatriciaTrie`: 14 node / 13 edge |
| T2 | Edge cases (trie rỗng, từ rỗng `""`, 1 phần tử, chèn trùng 100 lần, ký tự ngoài `a–z`: `"ab1"`, `"Cat"`, `"a-b"`, `"hello world"`) | Không lỗi; `wordCount` chính xác; ký tự lạ bị bỏ qua |
| T3 | Adversarial 500 ký tự chung (`"aaa...ab"`, `"aaa...ac"`) | `StandardTrie`: 503 node vs `PatriciaTrie`: **4 node** |
| T4 | Đối chiếu Oracle độc lập (`std::set<std::string>`) | Khớp 100% trên **10.130 exact queries** và **507 prefix queries** |

### 5.2. Bảng Benchmark tổng hợp (đủ đơn vị bytes & MB)

| Kịch bản | Chỉ số | StandardTrie | PatriciaTrie (`[26]`) | Chênh lệch |
|---|---|---:|---:|---|
| **Sorted** (25.322 từ) | Node / Edge | 63.573 / 63.572 | 31.206 / 31.205 | Giảm **50,91%** |
| | Bộ nhớ struct | 13.731.768 bytes (13,10 MB) | 7.739.088 bytes (7,38 MB) | Giảm **43,64%** |
| | Insert / Lookup / Prefix | 6,74 / 6,42 / 4,73 ms | 4,55 / 4,73 / 2,94 ms | Patricia nhanh hơn 1,36–1,61x |
| **Shuffled** (25.322 từ, seed `42`) | Node / Edge | 63.573 / 63.572 | 31.206 / 31.205 | **Không đổi** theo thứ tự chèn |
| | Bộ nhớ struct | 13.731.768 bytes (13,10 MB) | 7.739.088 bytes (7,38 MB) | Giảm **43,64%** |
| | Insert / Lookup / Prefix | 8,10 / 6,30 / 11,23 ms | 6,25 / 6,23 / 4,67 ms | Lookup tương đương, Prefix 2,40x |
| **Adversarial** (2.000 từ, tiền tố 200 ký tự) | Node / Edge | 4.903 / 4.902 | 2.704 / 2.703 | Giảm **44,85%** |
| | Bộ nhớ struct | 1.059.048 bytes (1,01 MB) | 670.592 bytes (0,64 MB) | Giảm **36,68%** |
| | Insert / Lookup (20k q) / Prefix | 0,92 / 4,95 / 3,41 ms | 0,46 / 2,09 / 1,27 ms | Patricia nhanh hơn **2,00–2,69x** |

### 5.3. Thí nghiệm tối ưu Tuần 3 (`PatriciaTrie[26]` vs `CompactPatriciaTrie(vector)`)
- Bộ nhớ node + mảng con trỏ trên 25.322 từ giảm từ **7.739.088 bytes (7,38 MB)** xuống còn **2.288.184 bytes (2,18 MB)** (**-70,43%**).
- Thời gian chèn: `4,65 ms` $\rightarrow$ `5,18 ms` (chậm hơn nhẹ do `vector::insert`), nhưng **Exact lookup** (`6,17 ms` $\rightarrow$ `5,27 ms`) và **Prefix search** (`2,49 ms` $\rightarrow$ `2,06 ms`) nhanh hơn nhờ tăng tính cục bộ cache và DFS không quét 26 ô `NULL`.
- **Quyết định:** **GIỮ (`KEPT`)** trong phạm vi bài toán từ điển ưu tiên bộ nhớ và truy vấn đọc.

### 5.4. Thời gian tra cứu theo độ dài tiền tố chung (50 / 100 / 150 / 200 ký tự)
Thực nghiệm trên **2.000 từ** cùng chia sẻ tiền tố dài $P \in \{50, 100, 150, 200\}$ ký tự (`runPrefixLengthSweep` trong `src/main.cpp`, lặp 10 lần = **40.000 truy vấn** `exact lookup` cho mỗi mức độ dài):

| Độ dài tiền tố $P$ | `StdNodes` | `PatNodes` | `StdLookup` (ms) | `PatLookup` (ms) | Tăng tốc (`Patricia`) |
|---:|---:|---:|---:|---:|---:|
| 50 | 4.753 | 2.704 | 3,18 | 1,83 | **1,74x** |
| 100 | 4.803 | 2.704 | 6,60 | 2,94 | **2,24x** |
| 150 | 4.853 | 2.704 | 12,04 | 4,97 | **2,42x** |
| 200 | 4.903 | 2.704 | 16,94 | 5,53 | **3,06x** |

- **Nhận xét:** Khi $P$ tăng thêm 50 ký tự, `StandardTrie` luôn phải thêm đúng **50 node mới** (`4.753 → 4.903`) và thời gian tra cứu tăng gần tuyến tính theo $L$ (`3,18 → 16,94 ms`). Trong khi đó, `PatriciaTrie` giữ nguyên số node là **2.704** (toàn bộ tiền tố $P$ ký tự chỉ nằm trên 1 cạnh nén) nên mức tăng tốc mở rộng từ **1,74x** lên **3,06x**.

### 5.5. Ảnh chụp Web Demo trả về 10 gợi ý
- Ảnh chụp màn hình trang `http://127.0.0.1:8080` khi gõ truy vấn `"app"` trả về đủ 10 từ gợi ý (`appalled` $\rightarrow$ `appealing`, `StandardTrie: 20.10 µs` vs `PatriciaTrie: 8.90 µs`) được lưu tại `docs/web_demo_10_suggestions.jpg`.

![Web Demo Autocomplete 10 suggestions](../docs/web_demo_10_suggestions.jpg)

---

## 6. Self-Explanation cho từng yêu cầu kỹ thuật

1. **Standard Character Trie:** Mỗi node giữ `children[26]` và `isEndOfWord`. Đã tự lần tay và kiểm chứng với `data/small.txt` (19 node / 18 cạnh) và bộ 7 từ Tuần 1 (13 node / 12 cạnh).
2. **Compressed Patricia Trie:** Thay vì lưu 1 ký tự/cạnh, mỗi node lưu chuỗi `label`. Điểm khó nhất là khi `lcp < child->label.size()` phải tách node trung gian `splitNode`, cập nhật lại `child->label` giữ nguyên toàn bộ con của `child`, và xử lý đúng trường hợp từ mới kết thúc ngay tại `splitNode`.
3. **Tập từ điển $\ge 20.000$ từ:** Dùng `data/words.txt` gồm 25.322 từ thông dụng (`a–z`, phủ đều `aa` đến `zooming`) để thay thế tập lấy mẫu bước nhảy cố định ban đầu bị khuyết một số từ phổ thông.
4. **Đo đạc & So sánh:** Đo cả số node/edge (proxy), **bytes** & MB (ước tính từ `sizeof` và `vector::capacity()`), thời gian chèn, tra cứu chính xác và tìm theo tiền tố bằng `std::chrono::high_resolution_clock`.
5. **Giải thích nén & Độ phức tạp $O(L)$:** Số node bất biến với thứ tự chèn; cùng độ phức tạp $O(L)$ theo độ dài khóa nhưng Patricia giảm số lần nhảy con trỏ khi có tiền tố chung dài (rõ rệt nhất trên tập `Adversarial` 200 ký tự).

---

## 7. Ghi chú về phần Web Demo (Ngoài syllabus — Tiêu chí C3)

Giao diện web (`web/index.html` + `web/server.py`) **chỉ là công cụ trực quan hóa phụ trợ** để demo autocomplete và xem hình dạng cây song song khi thuyết trình. Toàn bộ logic thuật toán (`insert`, `search`, `autocomplete`, đếm node/edge, đo thời gian) vẫn chạy 100% trong lõi C++ (`src/web_engine.cpp`), được biên dịch thành `web_engine.exe` và giao tiếp JSON với `server.py`. Việc sử dụng AI hỗ trợ phần giao diện HTML/CSS/JS được khai báo minh bạch trong `docs/ai_log.md`.

---

## 8. Hạn chế (Limitations) & Hướng cải tiến nếu có thêm 2 tuần

### Hạn chế hiện tại
- Chỉ hỗ trợ chữ thường ASCII `a–z` (chưa hỗ trợ chữ hoa, dấu tiếng Việt hay ký tự đặc biệt).
- Chưa cài đặt thao tác xóa từ (`deleteWord`) kèm gộp lại cạnh (*edge merging*) cho `PatriciaTrie`.
- Phép đo bộ nhớ `sizeof(Node)` chưa tính phần cấp phát động (heap buffer) của chuỗi `std::string` dài hơn ngưỡng SSO và overhead của trình cấp phát `malloc`/`new`.
- `CompactPatriciaTrie` đang tìm nhánh con theo kiểu tuyến tính (`findChildIndex`) — ổn khi bậc node nhỏ ($\le 26$), nhưng không tối ưu nếu mở rộng sang Unicode.

### Nếu có thêm 2 tuần, nhóm sẽ cải tiến:
1. Cài đặt **`deleteWord`** cho cả hai cây (đặc biệt là gộp lại node bậc 1 sau khi xóa trong `PatriciaTrie`) và thêm bộ kiểm thử xóa + kiểm tra bất biến tự động sau mỗi thao tác.
2. Thay `std::string label` bằng cặp `(wordId, startOffset, length)` trỏ vào một bộ đệm chuỗi chung (giảm cấp phát động và đo được cả dung lượng chuỗi thật).
3. Chuyển sang bảng chữ cái tổng quát (UTF-8 / ASCII đầy đủ) và thêm tìm kiếm gần đúng (*fuzzy search* theo khoảng cách chỉnh sửa) cho autocomplete.
4. Viết hàm vẽ biểu đồ tự động (Python `matplotlib`) xuất thẳng từ file CSV benchmark thay vì chỉ hiển thị bảng markdown.

---

## 9. Phản ánh cá nhân (Reflection — Tiêu chí E2)

- **Trần Trọng Nghĩa (`25110046`):** Khó nhất với em là đảm bảo số liệu đo đạc phản ánh đúng lý thuyết và không bỏ sót edge case (ban đầu bộ dữ liệu lấy mẫu bước nhảy cố định làm thiếu nhiều từ quen thuộc, sau đó bộ test thiếu kiểm tra ký tự ngoài `a–z` và chưa đối chiếu autocomplete với `std::set`). AI hỗ trợ tốt phần dựng khung benchmark, web demo và gợi ý cách tổ chức test oracle, nhưng nhóm phải tự kiểm chứng lại từng con số và bổ sung cột **bytes** theo góp ý của thầy. Nếu làm lại, em sẽ tách commit theo 2 tài khoản ngay từ Tuần 1–2 và thiết kế bộ test oracle song song với lúc viết code.
- **Trần Việt Tiến (`25110064`):** Khó nhất với em là xử lý đúng mọi nhánh khi tách node (`splitNode`) trong `insertPatriciaTrie` và trường hợp tiền tố `autocomplete` kết thúc ở giữa một nhãn cạnh — rất dễ làm mất nhánh con cũ hoặc bật sai cờ `isEndOfWord`. Khi làm thí nghiệm `CompactPatriciaTrie`, em học được rằng kích thước node nhỏ (giảm 70,43% bytes) không chỉ tiết kiệm RAM mà còn giúp DFS và tra cứu nhanh hơn nhờ tận dụng CPU cache. Nếu làm lại, em sẽ tự cài thêm `deleteWord` + hàm gộp cạnh sớm hơn để luyện chắc thao tác con trỏ cho buổi bảo vệ.
