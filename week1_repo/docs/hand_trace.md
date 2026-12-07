# Ví dụ lần tay: trie chuẩn và trie Patricia

Thứ tự chèn: `car, card, care, cat, dog, door, dot` (7 từ). Dấu `*` = kết thúc một từ.

## A. Trie chuẩn (mỗi cạnh một ký tự)

| Bước | Chèn | Node mới tạo | Tổng node (gồm root) | Tổng cạnh |
|---|---|---|---|---|
| 1 | car | c, a, r | 4 | 3 |
| 2 | card | d | 5 | 4 |
| 3 | care | e | 6 | 5 |
| 4 | cat | t (nhánh từ `ca`) | 7 | 6 |
| 5 | dog | d, o, g | 10 | 9 |
| 6 | door | o, r (đi chung `d-o`) | 12 | 11 |
| 7 | dot | t (đi chung `d-o`) | 13 | 12 |

```
(root)
├─ c ─ a ─ r* ─ d*
│       │     └─ e*
│       └─ t*
└─ d ─ o ─ g*
        ├─ o ─ r*
        └─ t*
```

## B. Trie Patricia (mỗi cạnh một chuỗi)

| Bước | Chèn | Diễn biến | Tổng node | Tổng cạnh |
|---|---|---|---|---|
| 1 | car | root chưa có nhánh `c` → tạo node `"car"*` | 2 | 1 |
| 2 | card | nhánh `c` có nhãn `"car"`, khớp hết nhãn → đi xuống, còn dư `"d"` → tạo con `"d"*` | 3 | 2 |
| 3 | care | tương tự → tạo con `"e"*` dưới `"car"` | 4 | 3 |
| 4 | cat | `"car"` và `"cat"` chung 2 ký tự (`ca`) < 3 → **tách node**: tạo `"ca"`, nhãn cũ rút còn `"r"*` (giữ hai con `d`, `e`), thêm con `"t"*` | 6 | 5 |
| 5 | dog | root chưa có nhánh `d` → tạo `"dog"*` | 7 | 6 |
| 6 | door | `"dog"` và `"door"` chung 2 ký tự (`do`) < 3 → **tách node**: `"do"`, nhãn cũ còn `"g"*`, thêm con `"or"*` | 9 | 8 |
| 7 | dot | nhánh `d` nhãn `"do"` khớp hết → đi xuống, còn dư `"t"` → tạo con `"t"*` | 10 | 9 |

```
(root)
├─ "ca"
│   ├─ "r"* ─ "d"*
│   │        └─ "e"*
│   └─ "t"*
└─ "do"
    ├─ "g"*
    ├─ "or"*
    └─ "t"*
```

## C. Tìm kiếm và autocomplete

- `search("card")` trên Patricia: root → `"ca"` → `"r"` → `"d"`, node cuối có `*` ⇒ **có** (3 bước, trie chuẩn cần 4).
- `search("ca")`: đi hết nhãn `"ca"` nhưng node này không có `*` ⇒ **không có**.
- `autocomplete("ca")` ⇒ `car, card, care, cat`.
- `autocomplete("do")` ⇒ `dog, door, dot`.
- `autocomplete("doo")`: tiền tố kết thúc **giữa** cạnh `"or"` (mới khớp `o`) ⇒ `door`.

## D. So sánh

| | Trie chuẩn | Patricia | Giảm |
|---|---|---|---|
| Node | 13 | 10 | ~23% |
| Cạnh | 12 | 9 | 25% |

Với `data/small.txt` (10 từ, thêm `app, apple, apply`): trie chuẩn 19 node / 18 cạnh, Patricia 14 node / 13 cạnh.
