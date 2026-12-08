# Ngân hàng Thuật toán 3: Kỹ thuật trên Mảng (Array Techniques)

Phần lớn bài toán mảng trong phỏng vấn đều giải được bằng một số ít khuôn mẫu: **Prefix Sum, Two Pointers, Sliding Window, Monotonic Stack/Deque, Hash Map**. Nắm vững các khuôn mẫu này giúp hạ độ phức tạp từ O(N²) hoặc O(N³) xuống O(N). Lý thuyết nền: **Bài 1.6 (`06_Arrays_1D_2D`)** và **Bài 4.1 (`18_DSA_Algorithm_Complexity`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 12_sliding_window_maximum.cpp -o swm && ./swm
```

Mỗi file đều tự đối chiếu với lời giải vét cạn (brute force) trên hàng trăm bộ dữ liệu ngẫu nhiên.

## Danh sách bài

| # | File | Bài toán | Kỹ thuật | Độ khó | Độ phức tạp |
|---|------|----------|----------|--------|-------------|
| 1 | `01_prefix_sum_1d.cpp` | Tổng đoạn [l, r] | Prefix Sum | Dễ | O(1)/truy vấn |
| 2 | `02_prefix_sum_2d.cpp` | Tổng hình chữ nhật con | Prefix Sum 2D | Dễ | O(1)/truy vấn |
| 3 | `03_difference_array.cpp` | Cộng giá trị vào cả đoạn | Difference Array | Dễ | O(N + Q) |
| 4 | `04_two_sum.cpp` | Two Sum | Hash Map, Two Pointers | Dễ | O(N) |
| 5 | `05_three_sum.cpp` | Three Sum không trùng lặp | Sort + Two Pointers | Trung bình | O(N²) |
| 6 | `06_container_with_most_water.cpp` | Bể chứa nhiều nước nhất | Two Pointers | Trung bình | O(N) |
| 7 | `07_remove_duplicates_in_place.cpp` | Xóa trùng tại chỗ, Move Zeroes | Fast & Slow Pointers | Dễ | O(N) |
| 8 | `08_dutch_national_flag.cpp` | Sắp xếp mảng 0/1/2 một lượt | 3 con trỏ | Trung bình | O(N) |
| 9 | `09_sliding_window_fixed.cpp` | Tổng lớn nhất K phần tử, đếm anagram | Cửa sổ cố định | Dễ | O(N) |
| 10 | `10_longest_substring_no_repeat.cpp` | Chuỗi con dài nhất không lặp ký tự | Cửa sổ thay đổi | Trung bình | O(N) |
| 11 | `11_min_window_substring.cpp` | Cửa sổ nhỏ nhất chứa mọi ký tự của t | Cửa sổ thay đổi | Khó | O(N) |
| 12 | `12_sliding_window_maximum.cpp` | Max của mọi cửa sổ độ dài K | Monotonic Deque | Khó | O(N) |
| 13 | `13_kadane_max_subarray.cpp` | Tổng đoạn con lớn nhất | Kadane | Dễ | O(N) |
| 14 | `14_max_product_subarray.cpp` | Tích đoạn con lớn nhất | Kadane (min và max) | Trung bình | O(N) |
| 15 | `15_subarray_sum_equals_k.cpp` | Đếm đoạn con tổng bằng K (có số âm) | Prefix Sum + Hash Map | Trung bình | O(N) |
| 16 | `16_boyer_moore_majority.cpp` | Phần tử quá bán, phần tử > N/3 | Boyer-Moore Voting | Trung bình | O(N), O(1) bộ nhớ |
| 17 | `17_next_greater_element.cpp` | Phần tử lớn hơn kế tiếp, Daily Temperatures | Monotonic Stack | Trung bình | O(N) |
| 18 | `18_largest_rectangle_histogram.cpp` | Hình chữ nhật lớn nhất trong biểu đồ cột | Monotonic Stack | Khó | O(N) |
| 19 | `19_trapping_rain_water.cpp` | Hứng nước mưa | Prefix Max, Two Pointers | Khó | O(N) |
| 20 | `20_best_time_buy_sell_stock.cpp` | Mua bán cổ phiếu | Tham lam | Dễ | O(N) |
| 21 | `21_merge_intervals.cpp` | Gộp khoảng, chèn khoảng | Sort + quét | Trung bình | O(N log N) |
| 22 | `22_rotate_array.cpp` | Xoay mảng K bước tại chỗ | 3 lần đảo ngược | Dễ | O(N), O(1) bộ nhớ |
| 23 | `23_product_except_self.cpp` | Tích mọi phần tử trừ chính nó | Prefix/Suffix Product | Trung bình | O(N) |
| 24 | `24_first_missing_positive.cpp` | Số dương nhỏ nhất bị thiếu | Cyclic Sort | Khó | O(N), O(1) bộ nhớ |
| 25 | `25_find_duplicate_floyd.cpp` | Tìm số trùng không sửa mảng | Floyd Cycle Detection | Trung bình | O(N), O(1) bộ nhớ |
| 26 | `26_spiral_matrix.cpp` | Duyệt và sinh ma trận xoắn ốc | Mô phỏng 4 biên | Trung bình | O(R·C) |
| 27 | `27_rotate_matrix_90.cpp` | Xoay ma trận 90° tại chỗ | Chuyển vị + đảo | Trung bình | O(N²) |
| 28 | `28_longest_consecutive_sequence.cpp` | Dãy giá trị liên tiếp dài nhất | Hash Set | Trung bình | O(N) |
| 29 | `29_subarrays_k_distinct.cpp` | Đếm đoạn con có đúng K giá trị khác nhau | atMost(K) − atMost(K−1) | Khó | O(N) |
| 30 | `30_minimum_size_subarray_sum.cpp` | Đoạn ngắn nhất có tổng ≥ S | Sliding Window, Binary Search | Trung bình | O(N) |

## Nhận diện khuôn mẫu

| Dấu hiệu trong đề | Nghĩ tới |
|-------------------|----------|
| Nhiều truy vấn tổng đoạn, mảng không đổi | Prefix Sum |
| Nhiều lần cộng vào cả đoạn, hỏi kết quả cuối | Difference Array |
| Mảng **đã sắp xếp**, tìm cặp/bộ ba | Two Pointers từ hai đầu |
| Xóa/lọc phần tử tại chỗ | Fast & Slow Pointers |
| "Đoạn con liên tiếp dài nhất/ngắn nhất thỏa điều kiện", phần tử **không âm** | Sliding Window |
| Đoạn con có tổng bằng K, mảng **có số âm** | Prefix Sum + Hash Map |
| "Phần tử lớn hơn/nhỏ hơn gần nhất bên trái/phải" | Monotonic Stack |
| Max/min của cửa sổ trượt | Monotonic Deque |
| Giá trị trong [1, N], yêu cầu O(1) bộ nhớ | Dùng chính mảng làm bảng đánh dấu (Cyclic Sort) |
| "Đúng K" khó đếm trực tiếp | exactly(K) = atMost(K) − atMost(K − 1) |

## Ghi nhớ

* Tổng và tích có thể vượt `INT_MAX`. Dùng `long long` cho mảng cộng dồn và biến tích lũy.
* Sliding Window chỉ đúng khi điều kiện **đơn điệu** theo độ dài cửa sổ. Mảng có số âm thường làm mất tính chất này (bài 15, bài 30).
* Monotonic Stack/Deque chạy O(N) vì mỗi phần tử **vào và ra đúng một lần**, dù có vòng `while` lồng trong `for`.
* Khi duyệt ngược bằng `size_t`, viết `for (size_t i = n; i-- > 0;)`. Viết `i >= 0` sẽ lặp vô hạn vì `size_t` không bao giờ âm.
