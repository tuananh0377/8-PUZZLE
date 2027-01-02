# Giải bài toán 8-puzzle (Đề tài 04)

Bài tập lớn môn Cấu trúc dữ liệu và Giải thuật. Ngôn ngữ: C++.

Bàn cờ 3 × 3 gồm các số 1–8 và ô trống (0). Chương trình tìm lời giải ít bước nhất
để đưa bàn cờ về đích `1 2 3 / 4 5 6 / 7 8 0`.

## Thành viên
| Thành viên | Phụ trách |
|---|---|
| Lê Trí Hải Đăng | BFS, kiểm tra dữ liệu |
| Nguyễn Trung Mạnh Hùng | A*, đo lường |
| Hoàng Thị Thảo | Thuật toán cải tiến |
| Đinh Tuấn Anh (nhóm trưởng) | GitHub, báo cáo, thuyết trình |

## Cấu trúc thư mục
| Đường dẫn | Nội dung |
|---|---|
| `src/bfs.cpp` | BFS |
| `src/astar.cpp` | A* với khoảng cách Manhattan |
| `src/astar_lc.cpp` | A* + Linear Conflict (cải tiến) |
| `tests/` | Kiểm thử |
| `benchmark/` | Kết quả thực nghiệm |
| `docs/` | Báo cáo, slide |

## Chạy bằng Code::Blocks
Mở một file trong `src/` (File > Open), nhấn **F9**, rồi nhập 9 số.
Mỗi file có hàm `main` riêng, nên không đưa cả ba vào cùng một project.

## Chạy bằng dòng lệnh
```
g++ -O2 -std=c++17 src/bfs.cpp -o bfs
g++ -O2 -std=c++17 src/astar.cpp -o astar
g++ -O2 -std=c++17 src/astar_lc.cpp -o astar_lc

./astar              # nhập từ bàn phím
./astar tests/sample.txt   # đọc từ tệp
```
Trên Windows PowerShell dùng `.\astar.exe`.

## Ví dụ
Đầu vào (`sample.txt`):
```
1 2 3
4 5 6
0 7 8
```

Kết quả: ô trống đi `rr` (sang phải 2 lần), tổng 2 bước.
