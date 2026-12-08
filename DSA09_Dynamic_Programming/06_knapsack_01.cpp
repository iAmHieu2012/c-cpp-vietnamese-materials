/**
 * @file 06_knapsack_01.cpp
 * @brief Thuật toán 9.6 - Cái túi 0/1 (0/1 Knapsack): bảng 2 chiều có truy vết và bản tối ưu 1 chiều.
 *
 * Đề bài    : N đồ vật, vật i nặng w[i], giá trị v[i]. Túi chịu tối đa W. Mỗi vật lấy hoặc không (0/1).
 *             Tổng giá trị lớn nhất? Những vật nào được chọn?
 * Ý tưởng   : dp[i][c] = giá trị lớn nhất dùng i vật đầu với sức chứa c.
 *             dp[i][c] = max(dp[i-1][c] (không lấy vật i), dp[i-1][c - w[i]] + v[i] (lấy vật i)).
 *             Truy vết: đi ngược từ dp[N][W]; nếu dp[i][c] != dp[i-1][c] thì vật i được lấy.
 *             Bản 1 chiều: duyệt c GIẢM DẦN để dp[c - w] vẫn là giá trị của hàng TRƯỚC (mỗi vật dùng một lần).
 *             Duyệt TĂNG dần sẽ biến thành bài túi không giới hạn (bài 9.7).
 * Độ phức tạp: O(N * W) thời gian | O(N * W) hoặc O(W) bộ nhớ (giả đa thức: W lớn tới 10^9 thì không dùng được)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_knapsack_01.cpp -o knapsack_01
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long knapsack_2d(const std::vector<int> &w, const std::vector<int> &v, int W, std::vector<int> &chosen) {
    const int n = static_cast<int>(w.size());
    std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(W + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int c = 0; c <= W; ++c) {
            dp[i][c] = dp[i - 1][c];
            if (c >= w[i - 1]) dp[i][c] = std::max(dp[i][c], dp[i - 1][c - w[i - 1]] + v[i - 1]);
        }
    chosen.clear();
    for (int i = n, c = W; i > 0; --i)
        if (dp[i][c] != dp[i - 1][c]) { chosen.push_back(i - 1); c -= w[i - 1]; }
    std::reverse(chosen.begin(), chosen.end());
    return dp[n][W];
}

long long knapsack_1d(const std::vector<int> &w, const std::vector<int> &v, int W) {
    std::vector<long long> dp(W + 1, 0);
    for (size_t i = 0; i < w.size(); ++i)
        for (int c = W; c >= w[i]; --c) dp[c] = std::max(dp[c], dp[c - w[i]] + v[i]); // GIẢM dần
    return dp[W];
}

int main() {
    std::vector<int> w = {1, 3, 4, 5}, v = {1, 4, 5, 7};
    std::vector<int> chosen;
    long long best = knapsack_2d(w, v, 7, chosen);
    std::cout << "Gia tri lon nhat = " << best << ", chon vat:";
    for (int i : chosen) std::cout << ' ' << i;
    std::cout << '\n';
    assert(best == 9 && knapsack_1d(w, v, 7) == 9 && chosen == std::vector<int>({1, 2}));

    std::mt19937 rng(306);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 12), W = static_cast<int>(rng() % 30);
        std::vector<int> ww(n), vv(n);
        for (int i = 0; i < n; ++i) { ww[i] = 1 + static_cast<int>(rng() % 10); vv[i] = static_cast<int>(rng() % 20); }
        long long brute = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            long long sw = 0, sv = 0;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) { sw += ww[i]; sv += vv[i]; }
            if (sw <= W) brute = std::max(brute, sv);
        }
        std::vector<int> ch;
        assert(knapsack_2d(ww, vv, W, ch) == brute && knapsack_1d(ww, vv, W) == brute);
        long long sw = 0, sv = 0;
        for (int i : ch) { sw += ww[i]; sv += vv[i]; }
        assert(sw <= W && sv == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
