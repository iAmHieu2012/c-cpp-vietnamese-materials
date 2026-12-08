# Ngân hàng Thuật toán 1: Sắp xếp (Sorting)

Nhóm này cài đặt lại đầy đủ các thuật toán sắp xếp kinh điển, mỗi thuật toán là một file độc lập có `main()` tự kiểm thử bằng `assert` (so khớp với `std::sort` trên hàng trăm mảng ngẫu nhiên). Lý thuyết nền nằm ở **Bài 4.2 (`19_DSA_Sorting_and_Searching`)**; ở đây tập trung vào code chuẩn, các biến thể và bẫy thường gặp.

```bash
g++ -std=c++17 -Wall -Wextra -O2 06_quick_sort.cpp -o quick_sort && ./quick_sort
# Kiểm tra lỗi bộ nhớ / UB (xem Bài 7.6):
g++ -std=c++17 -g -fsanitize=address,undefined 06_quick_sort.cpp -o quick_sort && ./quick_sort
```

## Danh sách bài

| # | File | Thuật toán | Độ khó | Thời gian | Bộ nhớ | Ổn định |
|---|------|-----------|--------|-----------|--------|---------|
| 1 | `01_bubble_sort.cpp` | Bubble Sort + dừng sớm | Dễ | O(N²), tốt nhất O(N) | O(1) | Có |
| 2 | `02_selection_sort.cpp` | Selection Sort | Dễ | O(N²) | O(1) | Không |
| 3 | `03_insertion_sort.cpp` | Insertion Sort, Binary Insertion Sort | Dễ | O(N²), tốt nhất O(N) | O(1) | Có |
| 4 | `04_shell_sort.cpp` | Shell Sort (dãy gap Knuth) | Trung bình | O(N^1.5) | O(1) | Không |
| 5 | `05_merge_sort.cpp` | Merge Sort Top-down & Bottom-up | Trung bình | O(N log N) | O(N) | Có |
| 6 | `06_quick_sort.cpp` | Quick Sort: Lomuto & Hoare, pivot ngẫu nhiên | Trung bình | TB O(N log N), xấu O(N²) | O(log N) | Không |
| 7 | `07_three_way_quick_sort.cpp` | 3-way Quick Sort (Dijkstra) | Trung bình | O(N log N), ~O(N) khi ít giá trị khác nhau | O(log N) | Không |
| 8 | `08_heap_sort.cpp` | Heap Sort | Trung bình | O(N log N) | O(1) | Không |
| 9 | `09_counting_sort.cpp` | Counting Sort ổn định, có số âm | Dễ | O(N + K) | O(N + K) | Có |
| 10 | `10_radix_sort.cpp` | Radix Sort LSD cơ số 256, có số âm | Trung bình | O(4·(N + 256)) | O(N) | Có |
| 11 | `11_bucket_sort.cpp` | Bucket Sort cho số thực [0, 1) | Dễ | TB O(N), xấu O(N²) | O(N) | Có |
| 12 | `12_tim_sort_simplified.cpp` | TimSort giản lược (Insertion + Merge) | Trung bình | O(N log N) | O(N) | Có |
| 13 | `13_count_inversions.cpp` | Đếm cặp nghịch thế bằng Merge Sort | Trung bình | O(N log N) | O(N) | — |
| 14 | `14_sort_custom_objects.cpp` | Sắp đối tượng nhiều tiêu chí, `stable_sort`, `partial_sort` | Dễ | O(N log N) | — | — |
| 15 | `15_merge_k_sorted_arrays.cpp` | Trộn K mảng đã sắp xếp bằng Min-Heap | Trung bình | O(N log K) | O(K) | — |

## Chọn thuật toán nào?

| Tình huống | Lựa chọn |
|------------|----------|
| Dùng hằng ngày trong C++ | `std::sort` (Introsort = Quick + Heap + Insertion) |
| Cần giữ thứ tự các phần tử bằng nhau | `std::stable_sort` (Merge Sort) |
| Mảng rất nhỏ hoặc gần như đã sắp xếp | Insertion Sort |
| Số nguyên trong khoảng giá trị nhỏ | Counting Sort |
| Số nguyên 32/64-bit, N rất lớn | Radix Sort |
| Không được dùng thêm bộ nhớ, cần bảo đảm O(N log N) | Heap Sort |
| Nhiều giá trị trùng lặp | 3-way Quick Sort |
| Chỉ cần K phần tử nhỏ nhất | `std::partial_sort` hoặc `std::nth_element` (Quickselect, xem nhóm 2) |

## Ghi nhớ

* **Giới hạn dưới của sắp xếp dựa trên so sánh là Ω(N log N)**: có N! hoán vị, mỗi phép so sánh chỉ loại được tối đa một nửa. Counting/Radix/Bucket Sort vượt được giới hạn này vì **không so sánh** mà dùng chính giá trị làm chỉ số.
* **Ổn định (Stable)** nghĩa là các phần tử có khóa bằng nhau giữ nguyên thứ tự ban đầu. Nhờ đó có thể sắp nhiều lượt theo nhiều tiêu chí (bài 14), và Radix Sort mới chạy đúng (bài 10).
* **Comparator phải là Strict Weak Ordering**: viết `a < b`, **không bao giờ** viết `a <= b`. `comp(x, x)` trả về `true` là Undefined Behavior với `std::sort`.
* Quick Sort chọn pivot cố định (phần tử đầu/cuối) sẽ suy biến **O(N²)** trên mảng đã sắp xếp. Luôn chọn pivot ngẫu nhiên hoặc median-of-3.
* Khi đếm kết quả có thể lớn (như số cặp nghịch thế, tới N(N−1)/2), dùng `long long`.
