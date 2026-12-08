/**
 * @file 24_triangle_min_path.cpp
 * @brief Thuật toán 9.24 - Tam giác số: đường đi từ đỉnh xuống đáy có tổng nhỏ nhất (DP từ dưới lên, O(N) bộ nhớ).
 *
 * Đề bài    : Tam giác số, từ ô (i, j) được xuống (i+1, j) hoặc (i+1, j+1). Tổng nhỏ nhất từ đỉnh tới đáy?
 * Ý tưởng   : Làm TỪ DƯỚI LÊN: best[j] (hàng i) = tri[i][j] + min(best[j], best[j+1]) (hàng i+1).
 *             Không cần xử lý biên (mỗi ô luôn có đúng 2 ô con) và đáp án nằm gọn ở best[0].
 *             Từ trên xuống cũng được nhưng phải xét biên trái/phải và lấy min cả hàng cuối.
 *             (Project Euler 18 & 67: bản tam giác 100 hàng có 2^99 đường -> vét cạn bất khả thi.)
 * Độ phức tạp: O(N^2) thời gian | O(N) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 24_triangle_min_path.cpp -o triangle
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

int minimum_total(const std::vector<std::vector<int>> &tri) {
    std::vector<int> best = tri.back();
    for (int i = static_cast<int>(tri.size()) - 2; i >= 0; --i)
        for (int j = 0; j <= i; ++j) best[j] = tri[i][j] + std::min(best[j], best[j + 1]);
    return best[0];
}

int main() {
    std::vector<std::vector<int>> tri = {{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}};
    std::cout << "Tong nho nhat = " << minimum_total(tri) << " (2 + 3 + 5 + 1)\n";
    assert(minimum_total(tri) == 11);

    std::mt19937 rng(324);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 10);
        std::vector<std::vector<int>> g(n);
        for (int i = 0; i < n; ++i) { g[i].resize(i + 1); for (int &x : g[i]) x = static_cast<int>(rng() % 21) - 10; }
        int best = INT_MAX;
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) { // Mỗi bit = rẽ trái/phải
            int j = 0, s = g[0][0];
            for (int i = 1; i < n; ++i) { j += (mask >> (i - 1)) & 1; s += g[i][j]; }
            best = std::min(best, s);
        }
        assert(minimum_total(g) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
