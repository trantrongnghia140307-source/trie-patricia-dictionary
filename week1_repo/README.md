# Trie and Patricia Trie for Dictionary Lookup

Đồ án cuối kỳ môn Cấu trúc dữ liệu & Giải thuật — GVHD: Huỳnh Xuân Phụng.
Tham khảo: TAOCP Vol. 3, mục 6.3 (digital searching / tries).

Xây dựng và so sánh hai cấu trúc dùng để tra từ điển và gợi ý từ theo tiền tố (autocomplete):
**trie chuẩn** (mỗi cạnh một ký tự) và **trie nén Patricia** (mỗi cạnh một chuỗi con).

## Tiến độ

| Tuần | Nội dung | Trạng thái |
|---|---|---|
| 1 | Phân tích bài toán, thiết kế, ví dụ lần tay, kế hoạch kiểm thử | ✅ |
| 2 | Cài đặt hai trie + unit test | |
| 3 | Từ điển ≥ 20.000 từ, benchmark, thí nghiệm | |
| 4 | Hoàn thiện báo cáo, demo | |

## Cấu trúc thư mục

```
include/   header thiết kế của StandardTrie và PatriciaTrie
data/      small.txt — 10 từ mẫu cho ví dụ lần tay
docs/      hand_trace.md (ví dụ lần tay), ai_log.md
reports/   week1.md — báo cáo tuần 1
```
