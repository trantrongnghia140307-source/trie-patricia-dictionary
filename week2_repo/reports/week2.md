# Báo cáo tuần 2 — Cài đặt lõi hai cấu trúc & kiểm thử đơn vị

Đề tài: Trie and Patricia Trie for Dictionary Lookup
Môn: Cấu trúc dữ liệu & Giải thuật (DASA240179E_01FIE) — GVHD: Huỳnh Xuân Phụng
Nhóm thực hiện: Trần Trọng Nghĩa (25110046), Trần Việt Tiến (25110064)

## 1. Tiến độ tuần này

Theo kế hoạch tuần 1, tuần này nhóm em cài đặt xong hai cấu trúc bằng C++17, viết unit test T1–T3 và nháp phân tích độ phức tạp. Mã nguồn biên dịch sạch, không có cảnh báo với cờ -Wall -Wextra.

StandardTrie (include/StandardTrie.hpp, src/StandardTrie.cpp) gồm initStandardTrie, freeStandardTrie (giải phóng đệ quy toàn bộ cây), insertStandardTrie, searchStandardTrie và autocompleteStandardTrie (DFS theo thứ tự bảng chữ cái, dừng khi đủ số từ giới hạn).

PatriciaTrie (include/PatriciaTrie.hpp, src/PatriciaTrie.cpp) gồm initPatriciaTrie, freePatriciaTrie, insertPatriciaTrie, searchPatriciaTrie và autocompletePatriciaTrie. Hàm chèn xử lý đủ ba trường hợp: tạo nhánh mới, đi hết nhãn của cạnh, và tách node tại điểm khác nhau đầu tiên. Hàm gợi ý xử lý được cả trường hợp tiền tố kết thúc ở giữa một nhãn.

Cả hai cấu trúc đều cập nhật nodeCount, edgeCount, wordCount ngay trong hàm chèn, để các tuần sau dùng cho việc so sánh bộ nhớ.

Cách biên dịch và chạy test (trong thư mục gốc của repo tuần 2):

    g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/StandardTrie.cpp src/PatriciaTrie.cpp tests/test_tries.cpp -o test_tries
    ./test_tries

## 2. Kết quả kiểm thử

Bộ test trong tests/test_tries.cpp ứng với ba loại test T1, T2, T3 trong kế hoạch tuần 1.

T1a — ví dụ 7 từ của tuần 1 (car, card, care, cat, dog, door, dot). Chương trình kiểm tra wordCount bằng 7, trie chuẩn có 13 node và 12 cạnh, Patricia có 10 node và 9 cạnh. Ngoài ra search("card") trên Patricia trả về có, search("ca") trả về không (node trung gian không phải cuối từ), autocomplete("ca") ở cả hai trie cho car, card, care, cat, và autocomplete("doo") trên Patricia dừng giữa nhãn "or" vẫn trả về door.

T1b — ví dụ 10 từ trong data/small.txt (thêm app, apple, apply). Trie chuẩn có 19 node, 18 cạnh; Patricia có 14 node, 13 cạnh. Test cũng kiểm tra mọi từ đều tìm thấy, các chuỗi "ca", "cars", "do" không tìm thấy, và autocomplete cho "ca" và "app" đúng.

T2 — edge case. Nhóm em kiểm tra: trie rỗng (tra và gợi ý đều không trả về gì, bộ đếm chỉ có root); từ rỗng và trie chỉ có một phần tử "hello" (trie chuẩn 6 node, Patricia 2 node); chèn trùng 100 lần từ "duplicate" (wordCount vẫn bằng 1, trie chuẩn 10 node, Patricia 2 node); từ có ký tự ngoài a–z như "ab1", "Cat", "a-b", "hello world" (bị bỏ qua khi chèn, không tìm thấy khi tra).

T3 — adversarial. Hai từ chung tiền tố dài 500 ký tự: trie chuẩn tạo 503 node, Patricia chỉ 4 node, đúng như dự đoán ở tuần 1. Hai trie cũng cho cùng kết quả gợi ý với tiền tố dài này.

Kết quả chạy:

    === Test 1a: Week-1 Hand-Traceable Example (7 words) ===
    StandardTrie nodes=13, edges=12
    PatriciaTrie nodes=10, edges=9
    PASSED

    === Test 1b: Hand-Traceable Example (data/small.txt, 10 words) ===
    StandardTrie nodes=19, edges=18
    PatriciaTrie nodes=14, edges=13
    PASSED

    === Test 2: Edge Cases ===
    Adversarial 500-char prefix: StandardTrie nodes=503, PatriciaTrie nodes=4
    PASSED

    ALL WEEK-2 TESTS PASSED!

Các số liệu 13/12 và 10/9 (7 từ), 19/18 và 14/13 (small.txt) khớp với [bản lần tay ở tuần 1](../../week1_repo/docs/hand_trace.md).

### Chỗ bộ test còn thiếu và cách khắc phục

Bộ test ban đầu chưa kiểm tra chuỗi có ký tự ngoài a–z, dù kế hoạch kiểm thử tuần 1 (T2) có mục "ký tự lạ". Nhóm em phát hiện khi đối chiếu bộ test với kế hoạch tuần 1 và nhờ Claude rà soát. Nhóm em bổ sung nhóm test 3b với các chuỗi "ab1", "Cat", "a-b", "hello world": các chuỗi này phải bị bỏ qua khi chèn (wordCount vẫn bằng 0, chỉ có node root) và không tìm thấy khi tra. Sau đó nhóm em chạy lại toàn bộ test để xác nhận vẫn pass.

## 3. Giải thích hàm lõi insertPatriciaTrie

Khi chèn một từ, nhóm em dùng biến idx là vị trí đang xét trong từ và curr là node hiện tại. Ở mỗi vòng lặp, nhóm em xem nhánh children[word[idx] - 'a'] của curr.

Nếu chưa có nhánh, nhóm em tạo node lá chứa phần còn lại word.substr(idx), bật cờ cuối từ rồi kết thúc.

Nếu đã có nhánh, nhóm em tính độ dài tiền tố chung lcp giữa phần còn lại của từ và nhãn của node con. Khi lcp bằng đúng độ dài nhãn, nhóm em đi xuống node con và tăng idx thêm lcp; nếu lúc đó vừa hết từ thì bật cờ cuối từ ở node này. Khi lcp nhỏ hơn độ dài nhãn, nhóm em tách node: tạo node trung gian giữ lcp ký tự đầu của nhãn, cắt nhãn của node con cũ chỉ còn phần đuôi rồi gắn node con cũ làm con của node trung gian (node cũ giữ nguyên cờ cuối từ và các con của nó). Sau đó, nếu từ mới kết thúc đúng tại điểm tách thì bật cờ cuối từ ngay trên node trung gian, còn không thì tạo thêm một node lá mới chứa phần còn lại của từ.

Ví dụ trong ví dụ 7 từ: khi chèn "cat" vào cây đã có nhãn "car", lcp bằng 2 nhỏ hơn 3 nên nhãn "car" được tách thành "ca" và "r", rồi thêm node lá "t". Đây đúng là bước tách mà nhóm em đã lần tay ở tuần 1.

## 4. Bất biến

Trong vòng lặp của insertPatriciaTrie và searchPatriciaTrie, ở đầu mỗi bước lặp với chỉ số idx, đường đi từ root đến curr ghi ra đúng tiền tố word[0..idx-1] (tổng độ dài các nhãn trên đường đi bằng idx). Đồng thời tại mỗi node, các node con khác nhau hoàn toàn ở ký tự đầu của nhãn, nên mỗi ký tự chỉ có tối đa một nhánh đi tiếp. Mỗi vòng lặp hoặc kết thúc hàm, hoặc đi xuống một node con và tăng idx đúng bằng độ dài nhãn vừa đi qua, nên bất biến vẫn giữ và idx tăng chặt cho tới khi bằng độ dài của từ.

Trong hàm đệ quy thu thập từ (collectStandardWords, collectPatriciaWords), chuỗi tạm current luôn bằng phần ghép các nhãn cạnh từ gốc đến node đang xét. Vì các con được duyệt theo thứ tự a đến z nên danh sách kết quả luôn theo thứ tự bảng chữ cái, và hàm dừng ngay khi đủ giới hạn số từ.

Với trie chuẩn, sau k bước thì curr là node ứng với k ký tự đầu của từ.

## 5. Nháp phân tích độ phức tạp

Gọi L là độ dài từ cần chèn hoặc tra, bảng chữ cái có kích thước cố định 26.

Tra trong trie chuẩn: mỗi ký tự truy cập đúng một phần tử children[ch - 'a'] mất O(1), đi qua tối đa L mức, nên thời gian là O(L). Số từ n trong từ điển không xuất hiện trong chi phí vì đường đi chỉ phụ thuộc vào các ký tự của từ đang tra. Chèn trong trie chuẩn cũng là O(L).

Tra trong Patricia: số node đi qua không vượt quá L, và tại mỗi node nhóm em so khớp nhãn bằng một lần compare. Tổng số ký tự được so sánh dọc đường đi không vượt quá L nên thời gian vẫn là O(L). Điểm khác là số lần truy cập con trỏ ít hơn khi nhiều ký tự được nén vào cùng một cạnh. Chèn trong Patricia cũng đi xuống như khi tra rồi tách node tối đa một lần; việc tách chỉ gồm tạo một node, cắt chuỗi nhãn và gán con trỏ, không vượt quá O(L), nên chèn cũng là O(L).

Gợi ý theo tiền tố: O(độ dài tiền tố) để định vị node bắt đầu, cộng với chi phí DFS lấy tối đa số từ giới hạn. DFS có thể phải thăm cả các node không phải cuối từ và mỗi node xét 26 ô con; nhóm em sẽ đo phần này bằng số liệu thực tế ở tuần 3.

## 6. Liên hệ kiến thức

Tuần này nhóm em vận dụng: cây nhiều nhánh với bảng chữ cái cố định 26 và duyệt cây theo chiều sâu (DFS); cấu trúc chuỗi với nén đường đi, tách cạnh và tìm tiền tố chung dài nhất; phân tích độ phức tạp theo độ dài khóa, độc lập với số phần tử n, kèm bất biến vòng lặp để lập luận tính đúng; con trỏ, cấp phát động bằng new/delete và hàm hủy đệ quy.

## 7. Dự kiến tuần 3

Theo kế hoạch ban đầu, tuần 3 nhóm em sẽ nạp từ điển từ 20.000 từ trở lên vào hai trie, đo số node, số cạnh, ước lượng số byte và thời gian chèn, tra, tìm theo tiền tố; thí nghiệm với đầu vào đa dạng và adversarial; đối chiếu kết quả với std::set; thử một tối ưu và ghi lại số liệu trước và sau.

## 8. Phân công công việc

Nhóm em gồm hai thành viên:

1. Trần Trọng Nghĩa — MSSV 25110046
2. Trần Việt Tiến — MSSV 25110064

Công việc tuần 2 được chia như sau:

Trần Trọng Nghĩa phụ trách:
- Cài đặt StandardTrie: initStandardTrie, freeStandardTrie, insertStandardTrie, searchStandardTrie, autocompleteStandardTrie.
- Viết và chạy test T1 (ví dụ 7 từ của tuần 1 và data/small.txt), đối chiếu số node, số cạnh với bản lần tay.
- Viết mục 1, mục 2 (tiến độ, kết quả kiểm thử) và mục 5 (nháp độ phức tạp) của báo cáo.

Trần Việt Tiến phụ trách:
- Cài đặt PatriciaTrie: initPatriciaTrie, freePatriciaTrie, insertPatriciaTrie (đủ ba trường hợp, kể cả tách node), searchPatriciaTrie, autocompletePatriciaTrie (xử lý tiền tố dừng giữa nhãn).
- Viết và chạy test T2 (edge case, ký tự ngoài a–z) và T3 (adversarial tiền tố 500 ký tự).
- Viết mục 3 (giải thích hàm insertPatriciaTrie) và mục 4 (bất biến) của báo cáo.

Cả hai cùng làm: thống nhất giao diện hai file header, đọc và rà soát chéo mã nguồn của nhau, biên dịch và chạy toàn bộ test, viết mục 6, 7 của báo cáo và cập nhật nhật ký sử dụng AI. Mỗi thành viên đều nắm được cả hai cấu trúc để giải thích khi được hỏi.

### Giải thích riêng của từng thành viên

Trần Trọng Nghĩa (StandardTrie và test T1): Em phụ trách StandardTrie. Mỗi node có mảng children[26] và cờ isEndOfWord. Khi chèn, em đi từng ký tự, lấy chỉ số ch - 'a'; nếu ô con còn NULL thì tạo node mới rồi đi xuống, hết từ thì bật isEndOfWord. Với ví dụ car, card, care, cat, dog, door, dot, em lần tay: car tạo c, a, r nên có 4 node kể cả root; card thêm d (5), care thêm e (6), cat thêm t (7), dog thêm d, o, g (10), door chỉ thêm o, r vì đi chung d-o (12), dot thêm t (13). Kết quả chương trình in ra là 13 node và 12 cạnh, trùng với bản lần tay; với small.txt là 19 node và 18 cạnh, cũng khớp.

Trần Việt Tiến (tách node trong PatriciaTrie và test T2, T3): Em phụ trách PatriciaTrie. Khi chèn mà nhãn của node con chỉ khớp một phần với phần còn lại của từ (lcp nhỏ hơn độ dài nhãn), em phải tách node: tạo node trung gian giữ lcp ký tự đầu, cắt nhãn cũ còn phần đuôi, rồi treo node cũ làm con của node trung gian (giữ nguyên cờ cuối từ và các con của nó). Ví dụ chèn cat khi đã có nhãn "car": lcp bằng 2 nên tách thành "ca" và "r", rồi thêm lá "t". Test T2 kiểm tra trie rỗng, từ rỗng, chèn trùng 100 lần và ký tự ngoài a–z. Test T3 chèn hai từ chung tiền tố 500 ký tự: trie chuẩn tốn 503 node còn Patricia chỉ 4 node, vì dãy 500 ký tự không rẽ nhánh được gộp thành một cạnh.

## 9. Nhật ký sử dụng AI

Nhóm em ghi lại việc sử dụng AI tại docs/ai_log.md.
