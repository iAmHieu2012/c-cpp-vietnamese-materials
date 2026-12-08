/**
 * @file 07_n_queens.cpp
 * @brief Thuật toán 11.7 - Bài toán N quân Hậu: đếm lời giải bằng quay lui + bitmask, in một bàn cờ.
 *
 * Đề bài    : Đặt N quân Hậu lên bàn N x N sao cho không hai quân nào ăn nhau (cùng hàng, cột, đường chéo).
 * Ý tưởng   : Đặt từng hàng một (mỗi hàng đúng một quân). Ba tập đánh dấu: cột đã dùng, đường chéo chính
 *             (r - c không đổi) và chéo phụ (r + c không đổi) -> kiểm tra O(1).
 *             Bản bitmask: cols, d1, d2 là các số nguyên; ô trống của hàng = ~(cols | d1 | d2);
 *             sang hàng sau thì d1 dịch trái 1, d2 dịch phải 1. Lấy từng ô trống bằng p & -p (bit thấp nhất).
 *             Số lời giải: N = 8 có 92, N = 12 có 14200.
 * Độ phức tạp: O(N!) trong trường hợp xấu, thực tế nhỏ hơn nhiều nhờ cắt nhánh
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 07_n_queens.cpp -o n_queens
 */

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

long long count_queens(int n, int row = 0, unsigned cols = 0, unsigned d1 = 0, unsigned d2 = 0) {
    if (row == n) return 1;
    long long total = 0;
    unsigned full = (1u << n) - 1;
    for (unsigned free_cells = ~(cols | d1 | d2) & full; free_cells; free_cells &= free_cells - 1) {
        unsigned p = free_cells & -free_cells; // Ô trống thấp nhất
        total += count_queens(n, row + 1, cols | p, (d1 | p) << 1, (d2 | p) >> 1);
    }
    return total;
}

bool first_solution(int n, int row, std::vector<int> &pos, std::vector<bool> &col, std::vector<bool> &diag1, std::vector<bool> &diag2) {
    if (row == n) return true;
    for (int c = 0; c < n; ++c) {
        if (col[c] || diag1[row - c + n - 1] || diag2[row + c]) continue;
        col[c] = diag1[row - c + n - 1] = diag2[row + c] = true;
        pos[row] = c;
        if (first_solution(n, row + 1, pos, col, diag1, diag2)) return true;
        col[c] = diag1[row - c + n - 1] = diag2[row + c] = false;
    }
    return false;
}

int main() {
    const int n = 8;
    std::vector<int> pos(n);
    std::vector<bool> col(n, false), d1(2 * n - 1, false), d2(2 * n - 1, false);
    assert(first_solution(n, 0, pos, col, d1, d2));
    std::cout << "Mot loi giai 8 quan Hau:\n";
    for (int r = 0; r < n; ++r) {
        std::string line(n, '.');
        line[pos[r]] = 'Q';
        std::cout << "  " << line << '\n';
    }
    for (int r = 0; r < n; ++r) // Kiểm tra lời giải
        for (int s = r + 1; s < n; ++s) assert(pos[r] != pos[s] && std::abs(pos[r] - pos[s]) != s - r);

    const long long known[] = {1, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200};
    for (int k = 1; k <= 12; ++k) assert(count_queens(k) == known[k]);
    std::cout << "So loi giai N = 1..12 khop voi OEIS A000170 (N = 8: 92, N = 12: 14200)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
