# 8-PUZZLE
Bài Tập lớn môn CTDL&amp;GT
BÀI TẬP LỚN: GIẢI BÀI TOÁN 8-PUZZLE
1. Thông tin đề tài

Môn học: Cấu trúc dữ liệu và Giải thuật

Ngôn ngữ lập trình: C++

Đề tài: Giải bài toán 8-Puzzle
2. Mục tiêu

Xây dựng chương trình giải bài toán 8-Puzzle bằng các thuật toán:

BFS

A*

Thuật toán cải tiến
3. Thành viên nhóm

Thành viên 1: Xây dựng BFS và kiểm tra dữ liệu.

Thành viên 2: Xây dựng A* và đo lường.

Thành viên 3: Xây dựng thuật toán cải tiến.

Thành viên 4: Quản lý GitHub, báo cáo và thuyết trình.
4. Cấu trúc thư mục

src/: Mã nguồn C++.

tests/: Dữ liệu kiểm thử.

benchmarks/: Kết quả thực nghiệm.

docs/: Báo cáo và slide.
5. Công cụ sử dụng

C++

GitHub

Code::Blocks hoặc trình biên dịch C++ tương thích.
 
# Giải bài toán 8-puzzle (Đề tài 04)

Ba chương trình C++: `bfs.cpp` (BFS), `astar.cpp` (A* Manhattan), `astar_lc.cpp` (A* + Linear Conflict).

## Chạy bằng Code::Blocks
1. Mở một file, ví dụ `astar.cpp` (File > Open), rồi nhấn F9 (Build and run).
2. Nhập 9 số, ví dụ `1 2 3 4 5 6 0 7 8`, rồi nhấn Enter.

Mỗi file có hàm `main` riêng, nên không đưa cả ba vào cùng một project.

Đọc từ tệp: tạo project chỉ chứa một file `.cpp`, đặt `sample.txt` trong thư mục project,
vào Project > Set programs' arguments, ghi `sample.txt`, rồi nhấn F9.

## Biên dịch bằng dòng lệnh
```
g++ -O2 -std=c++17 bfs.cpp -o bfs
g++ -O2 -std=c++17 astar.cpp -o astar
g++ -O2 -std=c++17 astar_lc.cpp -o astar_lc
```

## Cách chạy
```
./astar sample.txt   # đọc từ tệp
./astar              # nhập 9 số từ bàn phím
```
Trên Windows: `astar.exe sample.txt`.

## Ví dụ
`sample.txt`:
```
1 2 3
4 5 6
0 7 8
```
Kết quả: chuỗi hướng đi của ô trống `rr`, 2 bước.
