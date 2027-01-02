# Giải bài toán 8-puzzle (Đề tài 04)

Ba chương trình C++: `src/thuat toan bfs.cpp` (BFS), `src/ThuatToanA.cpp` (A* Manhattan), `src/improved.cpp` (A* + Linear Conflict).

## Chạy bằng Code::Blocks
1. Mở một file, ví dụ `ThuatToanA.cpp` (File > Open), rồi nhấn F9 (Build and run).
2. Nhập 9 số, ví dụ `1 2 3 4 5 6 0 7 8`, rồi nhấn Enter.

Mỗi file có hàm `main` riêng, nên không đưa cả ba vào cùng một project.

Đọc từ tệp: tạo project chỉ chứa một file `.cpp`, đặt `sample.txt` trong thư mục project,
vào Project > Set programs' arguments, ghi `sample.txt`, rồi nhấn F9.

## Biên dịch bằng dòng lệnh
```
g++ -O2 -std=c++17 "src/thuat toan bfs.cpp" -o bfs
g++ -O2 -std=c++17 src/ThuatToanA.cpp -o astar
g++ -O2 -std=c++17 src/improved.cpp -o astar_lc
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
