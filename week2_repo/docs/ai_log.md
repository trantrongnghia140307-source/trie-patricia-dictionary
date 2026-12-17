# Nhật ký sử dụng AI

| Tuần | Ngày | Công cụ | Mục đích / Prompt | Kết quả | Kiểm chứng | Chỉnh sửa |
|---|---|---|---|---|---|---|
| 1 | 07/12/2026 | Claude | Nhờ hỗ trợ phân tích đề bài trie và Patricia trie: diễn đạt lại bài toán, so sánh thiết kế hai cấu trúc, lập ví dụ lần tay và kế hoạch kiểm thử | Bản phát biểu bài toán, bảng thiết kế node/cạnh của hai trie, ví dụ lần tay 7 từ (car, card, care, cat, dog, door, dot), danh sách test T1–T6, dự đoán độ phức tạp O(L) và các rủi ro | Biên dịch và chạy chương trình, so số node/cạnh với bản lần tay | Đối chiếu từng bước chèn với code, chỉnh lại nội dung cho đúng với đồ án |
| 2 | 16/12/2026 | Claude | Nhờ tách mã nguồn và báo cáo theo đúng tiến độ kế hoạch tuần 1; rà soát bộ test tuần 2 (T1–T3) và soạn báo cáo tuần 2 | Bộ test tuần 2 (ví dụ 7 từ, small.txt, edge case, adversarial), phần giải thích hàm chèn Patricia, bất biến, nháp độ phức tạp | Biên dịch với -Wall -Wextra, chạy test, đối chiếu 13/12, 10/9, 19/18, 14/13, 503 và 4 với bản lần tay tuần 1 | Đọc lại từng nhánh của hàm chèn và đối chiếu với báo cáo; bổ sung test 3b (ký tự ngoài a–z) vào test_tries.cpp cho khớp kế hoạch T2 tuần 1 |
