/**
 * @file 27_rotate_matrix_90.cpp
 * @brief Thuật toán 3.27 - Xoay ma trận vuông 90 độ theo chiều kim đồng hồ TẠI CHỖ.
 *
 * Đề bài    : Xoay ma trận N x N (ví dụ ảnh) 90 độ theo chiều kim đồng hồ, không dùng ma trận phụ.
 * Ý tưởng   : Xoay 90 độ = Chuyển vị (Transpose, đổi m[i][j] với m[j][i]) + Đảo ngược từng hàng.
 *             Kiểm chứng: phần tử (i, j) -> chuyển vị (j, i) -> đảo hàng (j, N-1-i), đúng công thức xoay.
 *             Ngược chiều kim đồng hồ: chuyển vị + đảo ngược THỨ TỰ CÁC HÀNG: (i, j) -> (j, i) -> (N-1-j, i).
 * Bẫy       : Thứ tự hai bước quan trọng! "Đảo thứ tự hàng rồi mới chuyển vị" lại cho ra phép xoay THUẬN chiều.
 * Độ phức tạp: O(N^2) thời gian | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 27_rotate_matrix_90.cpp -o rotate_matrix_90
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

using Matrix = std::vector<std::vector<int>>;

void rotate_clockwise(Matrix &m) {
    const size_t n = m.size();
    for (size_t i = 0; i < n; ++i)
        for (size_t j = i + 1; j < n; ++j) std::swap(m[i][j], m[j][i]);
    for (auto &row : m) std::reverse(row.begin(), row.end());
}

void rotate_counter_clockwise(Matrix &m) {
    const size_t n = m.size();
    for (size_t i = 0; i < n; ++i)
        for (size_t j = i + 1; j < n; ++j) std::swap(m[i][j], m[j][i]);
    std::reverse(m.begin(), m.end()); // Đảo thứ tự các hàng
}

int main() {
    Matrix m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    rotate_clockwise(m);
    std::cout << "Sau khi xoay 90 do:\n";
    for (auto &row : m) {
        for (int x : row) std::cout << x << ' ';
        std::cout << '\n';
    }
    assert(m == Matrix({{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));

    std::mt19937 rng(67);
    for (int t = 0; t < 100; ++t) {
        size_t n = 1 + rng() % 7;
        Matrix a(n, std::vector<int>(n));
        for (auto &row : a) for (int &x : row) x = static_cast<int>(rng() % 100);
        Matrix expected(n, std::vector<int>(n));
        for (size_t i = 0; i < n; ++i)
            for (size_t j = 0; j < n; ++j) expected[j][n - 1 - i] = a[i][j];
        Matrix b = a;
        rotate_clockwise(b);
        assert(b == expected);
        rotate_counter_clockwise(b);
        assert(b == a);
        Matrix c = a; // Xoay 4 lần về như cũ
        for (int k = 0; k < 4; ++k) rotate_clockwise(c);
        assert(c == a);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
