/**
 * @file 05_knuth_optimization.cpp
 * @brief Thuật toán 14.5 - Tối ưu Knuth cho DP khoảng: gộp các đống sỏi kề nhau với chi phí nhỏ nhất, O(n^2) thay vì O(n^3).
 *
 * Đề bài    : N đống sỏi xếp hàng. Mỗi lần gộp HAI đống KỀ NHAU thành một, chi phí = tổng số sỏi của hai đống.
 *             Gộp hết thành một đống với tổng chi phí nhỏ nhất. (Cùng dạng: cây BST tối ưu của Knuth, 1971.)
 * Ý tưởng   : dp[i][j] = min_{i <= k < j} dp[i][k] + dp[k+1][j] + sum(i, j). Trực tiếp O(n^3) (giống Matrix Chain).
 *             Knuth: gọi opt[i][j] là k tốt nhất. Nếu chi phí thỏa điều kiện tứ giác và đơn điệu (đúng với sum(i, j)) thì
 *                 opt[i][j-1] <= opt[i][j] <= opt[i+1][j].
 *             Chỉ thử k trong khoảng đó. Tổng số lần thử trên mỗi đường chéo (cùng độ dài) là O(n) -> tổng O(n^2).
 * Độ phức tạp: O(n^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 05_knuth_optimization.cpp -o knuth_optimization
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

long long merge_stones_knuth(const std::vector<long long> &a) {
    const int n = static_cast<int>(a.size());
    std::vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0));
    std::vector<std::vector<int>> opt(n, std::vector<int>(n, 0));
    for (int i = 0; i < n; ++i) opt[i][i] = i;
    for (int len = 2; len <= n; ++len)
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;
            int lo = opt[i][j - 1], hi = std::min(opt[i + 1][j], j - 1);
            for (int k = lo; k <= hi; ++k) {
                long long v = dp[i][k] + dp[k + 1][j];
                if (v < dp[i][j]) { dp[i][j] = v; opt[i][j] = k; }
            }
            dp[i][j] += pre[j + 1] - pre[i];
        }
    return dp[0][n - 1];
}

static long long merge_stones_cubic(const std::vector<long long> &a) {
    const int n = static_cast<int>(a.size());
    std::vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0));
    for (int len = 2; len <= n; ++len)
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;
            for (int k = i; k < j; ++k) dp[i][j] = std::min(dp[i][j], dp[i][k] + dp[k + 1][j]);
            dp[i][j] += pre[j + 1] - pre[i];
        }
    return dp[0][n - 1];
}

int main() {
    std::vector<long long> a = {3, 4, 3};
    std::cout << "Gop {3, 4, 3}: chi phi " << merge_stones_knuth(a) << '\n';
    assert(merge_stones_knuth(a) == 17); // (3+4) + (7+3) = 17
    std::mt19937 rng(1405);
    for (int t = 0; t < 300; ++t) {
        std::vector<long long> v(1 + rng() % 40);
        for (auto &x : v) x = static_cast<long long>(rng() % 100);
        assert(merge_stones_knuth(v) == merge_stones_cubic(v));
    }
    std::vector<long long> big(2000);
    for (auto &x : big) x = static_cast<long long>(rng() % 1000);
    std::cout << "N = 2000: chi phi = " << merge_stones_knuth(big) << " (O(N^2) ~ 4 trieu phep, O(N^3) ~ 1.3 ty)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
