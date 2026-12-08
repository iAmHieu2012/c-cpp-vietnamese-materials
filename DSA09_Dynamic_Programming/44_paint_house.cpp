/**
 * @file 44_paint_house.cpp
 * @brief Thuật toán 9.44 - Sơn nhà (Paint House II): N nhà, K màu, hai nhà kề không cùng màu, chi phí nhỏ nhất trong O(N*K).
 *
 * Đề bài    : cost[i][c] = chi phí sơn nhà i màu c. Không có hai nhà liền kề cùng màu. Tổng chi phí nhỏ nhất?
 * Ý tưởng   : dp[i][c] = cost[i][c] + min_{c' != c} dp[i-1][c']. Tính min đó trực tiếp tốn O(K) -> tổng O(N K^2).
 *             Mẹo: chỉ cần nhớ GIÁ TRỊ NHỎ NHẤT và NHỎ NHÌ của hàng trước (cùng màu đạt giá trị nhỏ nhất).
 *             Với màu c: nếu c là màu đạt min thì dùng min nhì, ngược lại dùng min -> O(1) mỗi ô.
 *             Mẹo "min trừ chính nó" này xuất hiện rất nhiều trong tối ưu DP.
 * Độ phức tạp: O(N * K)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 44_paint_house.cpp -o paint_house
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

long long min_paint_cost(const std::vector<std::vector<int>> &cost) {
    long long min1 = 0, min2 = 0;
    int min1_color = -1;
    for (const auto &row : cost) {
        long long n1 = LLONG_MAX, n2 = LLONG_MAX;
        int n1c = -1;
        for (int c = 0; c < static_cast<int>(row.size()); ++c) {
            long long v = row[c] + (c == min1_color ? min2 : min1);
            if (v < n1) { n2 = n1; n1 = v; n1c = c; }
            else if (v < n2) n2 = v;
        }
        min1 = n1; min2 = n2; min1_color = n1c;
    }
    return min1;
}

int main() {
    std::vector<std::vector<int>> c = {{17, 2, 17}, {16, 16, 5}, {14, 3, 19}};
    std::cout << "3 nha, 3 mau: chi phi nho nhat = " << min_paint_cost(c) << '\n';
    assert(min_paint_cost(c) == 10 && min_paint_cost({{1, 5, 3}, {2, 9, 4}}) == 5);

    std::mt19937 rng(344);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 6), k = 2 + static_cast<int>(rng() % 3);
        std::vector<std::vector<int>> m(n, std::vector<int>(k));
        for (auto &row : m) for (int &x : row) x = static_cast<int>(rng() % 20);
        long long brute = LLONG_MAX;
        std::vector<int> col(n, 0);
        while (true) {
            bool ok = true;
            long long s = 0;
            for (int i = 0; i < n; ++i) { s += m[i][col[i]]; if (i && col[i] == col[i - 1]) ok = false; }
            if (ok) brute = std::min(brute, s);
            int i = 0;
            while (i < n && ++col[i] == k) col[i++] = 0;
            if (i == n) break;
        }
        assert(min_paint_cost(m) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
