# Ngân hàng Thuật toán 9: Quy hoạch động (Dynamic Programming)

Quy hoạch động (DP) = **đệ quy + ghi nhớ** các bài toán con đã giải. Dùng được khi bài toán có hai tính chất:
1. **Bài toán con gối nhau**: cùng một bài toán con được hỏi lại nhiều lần.
2. **Cấu trúc con tối ưu**: lời giải tối ưu ghép từ lời giải tối ưu của các bài toán con.

Nhóm này gồm 50 bài DP kinh điển, chia theo dạng. Lý thuyết nền: **Bài 4.7 (`24_DSA_Algorithm_Design_Paradigms`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 06_knapsack_01.cpp -o knapsack && ./knapsack
```

Mỗi file đều đối chiếu với lời giải vét cạn (duyệt mọi tập con, hoán vị hoặc mọi đường đi) trên hàng trăm bộ dữ liệu ngẫu nhiên.

## Quy trình 4 bước giải một bài DP

1. **Trạng thái**: `dp[...]` lưu gì? (thường là "đáp án cho tiền tố i", "cho đoạn [i, j]", "cho tập con mask"...)
2. **Công thức chuyển**: `dp[hiện tại]` tính từ những trạng thái nhỏ hơn nào?
3. **Trường hợp cơ sở**: `dp[0]`, `dp[i][i]`, chuỗi rỗng...
4. **Thứ tự tính và vị trí đáp án**: điền bảng theo thứ tự nào để mọi phụ thuộc đã có sẵn? Đáp án nằm ở ô nào?

## Danh sách bài

### DP một chiều (dãy)

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 1 | `01_fibonacci_memo_tab.cpp` | Fibonacci: memo, tabulation, O(1) bộ nhớ | Dễ | O(n) |
| 2 | `02_climbing_stairs.cpp` | Leo cầu thang, Min Cost Climbing | Dễ | O(n) |
| 3 | `03_house_robber.cpp` | House Robber (dãy thẳng, vòng tròn) | Dễ | O(n) |
| 31 | `31_decode_ways.cpp` | Đếm số cách giải mã | Trung bình | O(n) |
| 32 | `32_jump_game.cpp` | Jump Game: DP so với tham lam | Trung bình | O(n) |
| 33 | `33_stock_state_machine.cpp` | Cổ phiếu có cooldown/phí (máy trạng thái) | Trung bình | O(n) |
| 34 | `34_stock_k_transactions.cpp` | Cổ phiếu tối đa K giao dịch | Khó | O(nK) |
| 44 | `44_paint_house.cpp` | Sơn nhà K màu (mẹo min/min nhì) | Khó | O(nK) |
| 48 | `48_weighted_job_scheduling.cpp` | Lập lịch có trọng số (DP + Binary Search) | Khó | O(n log n) |

### Cái túi & tổng tập con

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 4 | `04_coin_change_min.cpp` | Đổi tiền ít đồng nhất | Trung bình | O(S·K) |
| 5 | `05_coin_change_ways.cpp` | Đếm cách đổi tiền: tổ hợp và chỉnh hợp | Trung bình | O(S·K) |
| 6 | `06_knapsack_01.cpp` | **Túi 0/1**, truy vết, bản 1 chiều | Trung bình | O(N·W) |
| 7 | `07_knapsack_unbounded.cpp` | Túi không giới hạn | Trung bình | O(N·W) |
| 8 | `08_subset_sum.cpp` | Subset Sum, đếm tập con, `bitset` | Trung bình | O(N·S) |
| 9 | `09_partition_equal_subset.cpp` | Chia đôi bằng nhau, chênh lệch nhỏ nhất, Target Sum | Trung bình | O(N·S) |
| 10 | `10_bounded_knapsack.cpp` | Túi giới hạn số lượng (tách nhị phân) | Khó | O(W·Σlog cnt) |
| 25 | `25_rod_cutting.cpp` | Cắt thanh sắt | Dễ | O(n²) |

### DP trên dãy con & chuỗi

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 11 | `11_lis_quadratic.cpp` | LIS O(N²), đếm số LIS | Trung bình | O(N²) |
| 12 | `12_lis_nlogn.cpp` | **LIS O(N log N)**, Russian Doll | Khó | O(N log N) |
| 13 | `13_longest_common_subsequence.cpp` | **LCS**, lệnh diff | Trung bình | O(N·M) |
| 14 | `14_edit_distance.cpp` | **Edit Distance** (Levenshtein) | Trung bình | O(N·M) |
| 15 | `15_longest_palindromic_subsequence.cpp` | Dãy con đối xứng dài nhất | Trung bình | O(N²) |
| 16 | `16_longest_common_substring.cpp` | Chuỗi con chung liên tiếp dài nhất | Trung bình | O(N·M) |
| 17 | `17_word_break.cpp` | Word Break I & II | Trung bình | O(N·L) |
| 18 | `18_wildcard_matching.cpp` | So khớp `?` và `*` | Khó | O(N·M) |
| 19 | `19_regex_matching.cpp` | So khớp regex `.` và `*` | Khó | O(N·M) |
| 42 | `42_interleaving_strings.cpp` | Chuỗi đan xen | Trung bình | O(N·M) |
| 43 | `43_distinct_subsequences.cpp` | Đếm dãy con, đếm dãy con khác nhau | Khó | O(N·M) |
| 45 | `45_longest_bitonic_subsequence.cpp` | Dãy con lên rồi xuống | Trung bình | O(N²) |
| 49 | `49_shortest_common_supersequence.cpp` | Chuỗi cha chung ngắn nhất | Khó | O(N·M) |
| 50 | `50_count_palindromic_substrings.cpp` | Bảng palindrome, đếm chuỗi con đối xứng | Trung bình | O(N²) |

### DP trên lưới

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 20 | `20_unique_paths_grid.cpp` | Đếm đường đi có vật cản | Dễ | O(R·C) |
| 21 | `21_min_path_sum_grid.cpp` | Tổng nhỏ nhất, Dungeon Game (DP ngược) | Trung bình | O(R·C) |
| 22 | `22_max_square_submatrix.cpp` | Hình vuông toàn 1 lớn nhất, đếm hình vuông | Trung bình | O(R·C) |
| 23 | `23_max_rectangle_binary_matrix.cpp` | Hình chữ nhật toàn 1 lớn nhất | Khó | O(R·C) |
| 24 | `24_triangle_min_path.cpp` | Tam giác số | Dễ | O(N²) |
| 47 | `47_longest_increasing_path_matrix.cpp` | Đường tăng dài nhất trong ma trận | Khó | O(RC log RC) |

### DP khoảng (Interval DP)

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 26 | `26_matrix_chain_multiplication.cpp` | **Nhân chuỗi ma trận** | Khó | O(n³) |
| 27 | `27_burst_balloons.cpp` | Bắn bóng bay ("quả cuối cùng") | Khó | O(n³) |
| 28 | `28_palindrome_partitioning_min_cuts.cpp` | Cắt ít nhất thành các palindrome | Khó | O(N²) |
| 30 | `30_boolean_parenthesization.cpp` | Đếm cách đặt ngoặc cho True | Khó | O(n³) |

### DP bitmask, chữ số, cây, xác suất, đếm

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 29 | `29_egg_drop.cpp` | Thả trứng (đảo ngược câu hỏi) | Khó | O(K·M) |
| 35 | `35_tsp_bitmask.cpp` | **TSP Held-Karp** | Khó | O(2^N·N²) |
| 36 | `36_assignment_bitmask.cpp` | Phân công, chia K nhóm bằng nhau | Khó | O(2^N·N) |
| 37 | `37_digit_dp.cpp` | **Digit DP**: tổng chữ số, số không chứa 4 | Khó | O(digits·S·10) |
| 38 | `38_tree_dp_independent_set.cpp` | **DP trên cây**: tiệc công ty | Trung bình | O(N) |
| 39 | `39_tree_dp_rerooting.cpp` | **DP đổi gốc**: tổng khoảng cách | Khó | O(N) |
| 40 | `40_dice_probability.cpp` | DP xác suất: xúc xắc, quân Mã | Trung bình | O(K·N²) |
| 41 | `41_catalan_numbers.cpp` | Số Catalan | Trung bình | O(n²) |
| 46 | `46_sos_dp.cpp` | **SOS DP** (tổng trên tập con) | Rất khó | O(B·2^B) |

## Ghi nhớ

* **Top-down (memoization)** dễ viết từ công thức đệ quy và chỉ tính những trạng thái thật sự cần. **Bottom-up (tabulation)** không đệ quy (không lo tràn stack), dễ tối ưu bộ nhớ hơn.
* Chỉ cần hàng trước thì giữ 1–2 hàng (**rolling array**). Bộ nhớ giảm từ O(N·M) xuống O(M).
* Túi **0/1** bản 1 chiều duyệt sức chứa **giảm dần**. Túi **không giới hạn** duyệt **tăng dần**.
* Đếm **tổ hợp** thì vòng đồng xu ở ngoài. Đếm **chỉnh hợp** thì vòng tổng ở ngoài (bài 5).
* Kết quả đếm tăng rất nhanh, nên dùng `long long` và thường phải lấy `% 1'000'000'007`.
* DP khoảng: duyệt theo **độ dài khoảng tăng dần**. Khi chọn điểm chia, hãy nghĩ tới phần tử được xử lý **cuối cùng** (bài 27).
* Nếu "tương lai" quyết định "hiện tại" (Dungeon Game), hãy làm DP **ngược** từ đích.
