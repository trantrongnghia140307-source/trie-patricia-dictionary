# Trie and Patricia Trie for Dictionary Lookup

Đồ án cuối kỳ môn Cấu trúc dữ liệu (**DASA240179E_01FIE**)  
GVHD: Huỳnh Xuân Phụng

## Cấu trúc thư mục

- `include/`: Header C++17 (`StandardTrie.hpp`, `PatriciaTrie.hpp`, `PatriciaCompact.hpp`)
- `src/`: Mã nguồn C++17 (`StandardTrie.cpp`, `PatriciaTrie.cpp`, `PatriciaCompact.cpp`, `main.cpp`, `web_engine.cpp`)
- `tests/`: Bộ kiểm thử tự động (`test_tries.cpp`, gồm cả đối chiếu oracle `std::set`)
- `web/`: Giao diện web demo (`index.html`) và cầu nối gọi C++ (`server.py`)
- `reports/`: Báo cáo tuần 4 (`week4.md`) và báo cáo cuối kỳ (`final_report.md`)
- `docs/`: Nhật ký sử dụng AI (`ai_log.md`)
- `data/`:
  - `words.txt`: Bộ từ điển 25.322 từ tiếng Anh thông dụng (chữ thường `a-z`)
  - `small.txt`: Tập 10 từ mẫu cho test lần tay (*hand-traceable*)

## Hướng dẫn biên dịch & chạy (Build & Run)

Yêu cầu: `g++` hỗ trợ C++17 (đã kiểm thử với `g++ 15.2.0`), và `Python 3` (nếu chạy Web Demo).

### 1. Chạy Unit Tests (Hand-traceable, Edge cases, 25k words, Oracle `std::set`)
```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/StandardTrie.cpp src/PatriciaTrie.cpp tests/test_tries.cpp -o test_tries.exe
.\test_tries.exe
```

### 2. Chạy Benchmark đa dạng & Thí nghiệm tối ưu
```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/StandardTrie.cpp src/PatriciaTrie.cpp src/PatriciaCompact.cpp src/main.cpp -o trie_benchmark.exe
.\trie_benchmark.exe
```
*(Thêm cờ `--no-interactive` nếu chỉ muốn in các bảng benchmark mà không vào chế độ nhập tiền tố).*

### 3. Chạy Web Demo (Lõi C++ + Giao diện HTML)
```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/StandardTrie.cpp src/PatriciaTrie.cpp src/web_engine.cpp -o web_engine.exe
python web/server.py
```
Sau đó mở trình duyệt tại địa chỉ: `http://127.0.0.1:8080`
