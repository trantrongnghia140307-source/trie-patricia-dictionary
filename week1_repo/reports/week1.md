# Báo cáo tuần 1 — Phân tích bài toán & thiết kế

Đề tài: Trie and Patricia Trie for Dictionary Lookup
Môn: Cấu trúc dữ liệu & Giải thuật (DASA240179E_01FIE) — GVHD: Huỳnh Xuân Phụng

## 1. Phát biểu bài toán

Nhóm em cần xây dựng một hệ thống tra cứu từ điển tiếng Anh gồm ít nhất 20.000 từ, hỗ trợ ba thao tác: chèn một từ, tra xem một từ có trong từ điển hay không, và gợi ý theo tiền tố (liệt kê tối đa 10 từ bắt đầu bằng một tiền tố cho trước).

Nhóm em sẽ cài đặt hai cấu trúc cho cùng bộ thao tác này: trie chuẩn (mỗi cạnh là một ký tự) và trie nén kiểu Patricia/radix (mỗi cạnh là một chuỗi con). Sau đó nhóm em so sánh bộ nhớ (dùng số node và số cạnh làm thước đo), thời gian tra và thời gian tìm theo tiền tố, đồng thời giải thích việc nén làm thay đổi hình dạng cây như thế nào và vì sao tiết kiệm được bộ nhớ.

Nhóm em đã quy ước từ chỉ gồm chữ thường a–z. Thời gian tra cứu sẽ được phân tích theo độ dài khóa L, không theo số từ n trong từ điển.

## 2. Thiết kế

Trie chuẩn: mỗi node có mảng children[26] và cờ isEndOfWord. Mỗi cạnh là một ký tự. Khi chèn, nhóm em đi từng ký tự của từ, thiếu node nào thì tạo node đó. Khi tra, nhóm em duyệt từng ký tự rồi kiểm tra cờ cuối từ. Khi gợi ý theo tiền tố, nhóm em đi hết tiền tố rồi dùng DFS lấy tối đa 10 từ.

Trie Patricia: mỗi node có thêm một chuỗi label, cùng với children[26] và cờ isEndOfWord. Mỗi cạnh là một chuỗi con, chính là nhãn của node con. Khi chèn, nhóm em đi theo nhãn, nếu nhãn chỉ khớp một phần thì tách node. Khi tra, nhóm em so khớp cả nhãn một lần rồi kiểm tra cờ cuối từ. Khi gợi ý theo tiền tố, nhóm em đi theo tiền tố (có thể dừng giữa một nhãn) rồi dùng DFS lấy tối đa 10 từ.

Lý do chọn mảng children[26]: bảng chữ cái cố định nên nhóm em truy cập node con theo chỉ số ch - 'a' trong O(1), cách này đơn giản và dễ lần tay. Đổi lại, mỗi node tốn 26 con trỏ dù phần lớn là NULL.

Một số quy ước của nhóm em: từ có ký tự ngoài a–z bị bỏ qua khi chèn và được coi là không tìm thấy khi tra; từ rỗng được lưu bằng cờ isEndOfWord ở root; gợi ý theo tiền tố trả về theo thứ tự bảng chữ cái.

Vì sao Patricia tiết kiệm node: trong trie chuẩn, một dãy ký tự không rẽ nhánh vẫn tốn một node cho mỗi ký tự, còn Patricia gộp cả dãy đó thành một node. Ví dụ cực đoan mà nhóm chúng em dự định kiểm tra: hai từ gồm 500 chữ a cùng hậu tố b hoặc c cần 503 node ở trie chuẩn nhưng chỉ 4 node ở Patricia.

## 3. Ví dụ lần tay

Nhóm em lần tay việc chèn lần lượt car, card, care, cat, dog, door, dot (từng bước xem ở docs/hand_trace.md).

Kết quả: trie chuẩn có 13 node và 12 cạnh (tính cả root), trie Patricia có 10 node và 9 cạnh.

Patricia phải tách node hai lần: khi chèn cat ("car" thành "ca" và "r") và khi chèn door ("dog" thành "do" và "g"). Đây cũng là hai chỗ nhóm em thấy dễ sai nhất khi cài đặt.

## 4. Kế hoạch kiểm thử

- T1, lần tay: dùng small.txt và ví dụ 7 từ. Mong đợi số node/cạnh khớp bản lần tay, và gợi ý cho tiền tố "ca" là car, card, care, cat.
- T2, edge case: trie rỗng, từ rỗng, một phần tử, chèn trùng, ký tự lạ. Mong đợi không lỗi, wordCount đúng, chèn trùng không thêm node.
- T3, adversarial: hai từ chung tiền tố 500 ký tự. Mong đợi trie chuẩn 503 node, Patricia 4 node.
- T4, đối chiếu: so với std::set<std::string> trên từ điển thật. Mong đợi kết quả trùng khớp.
- T5, quy mô lớn: từ điển từ 20.000 từ trở lên. Ghi lại số node, số cạnh và thời gian.
- T6, đầu vào đa dạng: từ xáo trộn, đã sắp xếp, tiền tố dài, từ ngắn. So sánh hình dạng cây và thời gian.

## 5. Kiến thức liên quan

Đồ án của nhóm em vận dụng các kiến thức sau trong môn học:

- Cây và duyệt cây (DFS): cấu trúc trie, thu thập từ cho autocomplete.
- Cấu trúc chuỗi: trie, Patricia, tìm theo tiền tố, nén đường đi.
- Độ phức tạp thuật toán: O(L) theo độ dài khóa, so sánh số node, phân tích trường hợp tốt/xấu.
- Con trỏ, cấp phát động, đệ quy: children[26], new/delete, hàm hủy đệ quy.

## 6. Dự đoán độ phức tạp

Nhóm em dự đoán như sau và sẽ chứng minh, đối chiếu với số đo thực tế ở các tuần sau:

- Tra một từ dài L: O(L). Mỗi bước đi xuống đúng một node con theo ký tự tiếp theo nên tối đa L bước; số từ n không xuất hiện trong chi phí.
- Patricia: số node đi qua không vượt quá L nhưng mỗi bước so nhiều ký tự cùng lúc, nên tổng số ký tự phải so sánh vẫn là O(L).
- Autocomplete: O(độ dài tiền tố) để đi tới điểm bắt đầu, cộng chi phí DFS lấy tối đa 10 từ.

## 7. Kế hoạch 4 tuần

- Tuần 1: phân tích, thiết kế, ví dụ lần tay, kế hoạch kiểm thử.
- Tuần 2: cài đặt hai trie, unit test T1–T3, nháp phân tích độ phức tạp.
- Tuần 3: nạp từ điển từ 20.000 từ trở lên, benchmark, thí nghiệm đa dạng và adversarial, thử một tối ưu.
- Tuần 4: hoàn thiện báo cáo, phân tích độ phức tạp, giới hạn, demo autocomplete.

## 8. Rủi ro nhóm em nhận thấy

1. Số node chưa phản ánh đúng bộ nhớ: node Patricia có thêm chuỗi label nên lớn hơn node trie chuẩn. Nhóm em sẽ ước lượng thêm số byte, không chỉ đếm node.
2. Hàm tách node dễ sai: dễ mất node hoặc quên cờ cuối từ. Nhóm em sẽ viết test riêng cho trường hợp một từ là tiền tố của từ khác.
3. Autocomplete dừng giữa nhãn: khi tiền tố kết thúc ở giữa một cạnh Patricia, nhóm em cần test riêng để chắc kết quả đúng.

## 9. Nhật ký sử dụng AI

Nhóm em ghi lại việc sử dụng AI tại docs/ai_log.md.
