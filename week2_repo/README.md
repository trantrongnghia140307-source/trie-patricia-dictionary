# Trie and Patricia Trie for Dictionary Lookup — Tuần 2

Đồ án cuối kỳ môn Cấu trúc dữ liệu & Giải thuật (DASA240179E_01FIE) — GVHD: Huỳnh Xuân Phụng.

Tuần 2: cài đặt trie chuẩn và trie Patricia, kiểm thử đơn vị (ví dụ lần tay, edge case, adversarial).

## Cấu trúc thư mục

- `include/`: header của StandardTrie và PatriciaTrie
- `src/`: StandardTrie.cpp, PatriciaTrie.cpp
- `tests/`: test_tries.cpp
- `data/`: small.txt (10 từ mẫu cho test lần tay)
- `docs/`: ai_log.md
- `reports/`: week2.md

## Biên dịch và chạy test

Chạy trong thư mục gốc của repo tuần 2:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/StandardTrie.cpp src/PatriciaTrie.cpp tests/test_tries.cpp -o test_tries
./test_tries
```

Trên Windows PowerShell chạy `.\test_tries.exe`.
