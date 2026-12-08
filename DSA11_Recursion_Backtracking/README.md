# Ngân hàng Thuật toán 11: Đệ quy & Quay lui (Recursion & Backtracking)

**Quay lui** là cách vét cạn có hệ thống: xây lời giải từng bước, mỗi bước thử mọi lựa chọn, đi sâu vào lựa chọn đó, và **hủy** lựa chọn khi quay ra để thử cái khác. Sức mạnh thật sự nằm ở **cắt nhánh (pruning)**: phát hiện sớm một hướng chắc chắn không dẫn tới lời giải. Lý thuyết nền: **Bài 2.6 (`12_Recursion_and_Backtracking`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 08_sudoku_solver.cpp -o sudoku && ./sudoku
```

Các file đều kiểm chứng số lời giải với công thức toán học (số Catalan, C(n, k), n!, OEIS) hoặc với một cách giải độc lập (`std::next_permutation`, DP bitmask...).

## Khuôn mẫu quay lui

```cpp
void backtrack(State &s) {
    if (is_solution(s)) { record(s); return; }
    for (Choice c : choices(s)) {
        if (!promising(s, c)) continue;  // Cắt nhánh
        apply(s, c);                     // Chọn
        backtrack(s);                    // Đi sâu
        undo(s, c);                      // Hủy chọn (quay lui)
    }
}
```

## Danh sách bài

| # | File | Bài toán | Kỹ thuật đáng chú ý | Độ khó | Số lời giải / Độ phức tạp |
|---|------|----------|----------------------|--------|---------------------------|
| 1 | `01_tower_of_hanoi.cpp` | Tháp Hà Nội | Tư duy đệ quy thuần túy | Dễ | 2ⁿ − 1 bước |
| 2 | `02_power_set.cpp` | Mọi tập con, Subsets II | Bỏ trùng trong cùng tầng | Dễ | 2ⁿ |
| 3 | `03_permutations.cpp` | Mọi hoán vị | Đánh dấu và hoán đổi tại chỗ | Dễ | n! |
| 4 | `04_permutations_with_duplicates.cpp` | Hoán vị không lặp | `!used[i-1]` để bỏ trùng | Trung bình | n!/(c₁!c₂!…) |
| 5 | `05_combinations.cpp` | Tổ hợp chập k | Cắt nhánh theo số phần tử còn lại | Dễ | C(n, k) |
| 6 | `06_combination_sum.cpp` | Combination Sum I & II | Sắp xếp rồi `break` | Trung bình | Hàm mũ |
| 7 | `07_n_queens.cpp` | **N quân Hậu** | Bitmask cột/chéo | Khó | N = 8: 92 |
| 8 | `08_sudoku_solver.cpp` | **Giải Sudoku** | Bitmask + MRV (ô ít lựa chọn nhất) | Khó | Hàm mũ, thực tế rất nhanh |
| 9 | `09_knights_tour.cpp` | **Hành trình quân Mã** | Heuristic Warnsdorff | Khó | Gần O(N²) |
| 10 | `10_rat_in_maze.cpp` | Mọi đường đi trong mê cung | Đánh dấu/bỏ đánh dấu ô | Trung bình | Hàm mũ |
| 11 | `11_word_search.cpp` | Word Search I & II | Cắt nhánh bằng **Trie** | Khó | O(RC·3^L) |
| 12 | `12_generate_parentheses.cpp` | Sinh dãy ngoặc hợp lệ | Chỉ đi nhánh hợp lệ | Trung bình | Catalan |
| 13 | `13_letter_combinations_phone.cpp` | Chữ cái bàn phím T9 | Tích Descartes | Dễ | ≤ 4ⁿ |
| 14 | `14_palindrome_partitioning_all.cpp` | Mọi cách chia thành palindrome | Bảng DP hỗ trợ quay lui | Trung bình | ≤ 2^(n−1) |
| 15 | `15_m_coloring.cpp` | Tô đồ thị M màu, đếm số cách | Kiểm tra đỉnh kề | Trung bình | O(Mᴺ) |
| 16 | `16_hamiltonian_cycle.cpp` | Chu trình Hamilton | Quay lui và DP bitmask | Khó | NP-đầy đủ |
| 17 | `17_gray_code.cpp` | Mã Gray | Phản chiếu, `i ^ (i >> 1)` | Trung bình | 2ⁿ |
| 18 | `18_restore_ip_addresses.cpp` | Khôi phục địa chỉ IP | Cắt nhánh theo độ dài còn lại | Trung bình | O(1) |
| 19 | `19_next_permutation.cpp` | Tự cài `next_permutation` | Tìm đuôi giảm, swap, đảo | Trung bình | O(N) |
| 20 | `20_kth_permutation.cpp` | Hoán vị thứ K và thứ hạng | Hệ cơ số giai thừa | Khó | O(n²) |

## Cắt nhánh: từ "không chạy nổi" thành "tức thì"

| Kỹ thuật | Ví dụ |
|----------|-------|
| Ràng buộc kiểm tra O(1) bằng mảng/bitmask đánh dấu | N-Queens, Sudoku (bài 7, 8) |
| Sắp xếp để `break` sớm khi vượt giới hạn | Combination Sum (bài 6) |
| Đếm phần còn lại không đủ thì dừng | Tổ hợp, IP (bài 5, 18) |
| Ưu tiên lựa chọn "khó" trước (MRV, Warnsdorff) | Sudoku, quân Mã (bài 8, 9) |
| Cấu trúc tiền tố (Trie) để bỏ nhánh không thành từ | Word Search II (bài 11) |
| Bỏ phần tử trùng trong cùng một tầng | Subsets II, Permutations II (bài 2, 4) |

## Ghi nhớ

* **Luôn hủy chọn** (`pop_back`, bỏ đánh dấu, trả lại ô) sau khi đệ quy trả về. Quên bước này là lỗi phổ biến nhất của quay lui.
* Truyền trạng thái **theo tham chiếu** và tự hủy thay đổi, thay vì sao chép vector ở mỗi tầng (chậm hơn nhiều).
* Cần **số lượng** hay **giá trị tốt nhất** thì nghĩ tới DP trước. Chỉ khi cần **liệt kê mọi lời giải** mới bắt buộc phải quay lui.
* Đệ quy quá sâu sẽ tràn stack. Quay lui thường chỉ sâu bằng kích thước lời giải (≤ vài chục tầng) nên an toàn.
