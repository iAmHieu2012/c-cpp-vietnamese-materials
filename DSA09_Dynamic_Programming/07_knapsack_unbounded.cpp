/**
 * @file 07_knapsack_unbounded.cpp
 * @brief Thuật toán 9.7 - Cái túi không giới hạn (Unbounded Knapsack): mỗi loại vật lấy bao nhiêu cũng được.
 *
 * Đề bài    : N LOẠI vật, mỗi loại có vô hạn bản. Túi sức chứa W. Tổng giá trị lớn nhất?
 * Ý tưởng   : Giống 0/1 Knapsack bản 1 chiều nhưng duyệt c TĂNG DẦN: khi tính dp[c], dp[c - w] đã có thể
 *             chứa chính loại vật này -> cho phép dùng lại nhiều lần.
 *             Một dòng khác biệt (thứ tự duyệt) phân biệt hai bài toán -> phải hiểu, không học thuộc.
 * Độ phức tạp: O(N * W)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_knapsack_unbounded.cpp -o knapsack_unbounded
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long unbounded_knapsack(const std::vector<int> &w, const std::vector<int> &v, int W) {
    std::vector<long long> dp(W + 1, 0);
    for (size_t i = 0; i < w.size(); ++i)
        for (int c = w[i]; c <= W; ++c) dp[c] = std::max(dp[c], dp[c - w[i]] + v[i]); // TĂNG dần
    return dp[W];
}

int main() {
    std::vector<int> w = {5, 10, 15}, v = {10, 30, 20};
    std::cout << "W = 100: " << unbounded_knapsack(w, v, 100) << " (10 vat loai 2)\n";
    assert(unbounded_knapsack(w, v, 100) == 300);
    assert(unbounded_knapsack({1, 50}, {1, 30}, 100) == 100);

    std::mt19937 rng(307);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 3), W = static_cast<int>(rng() % 30);
        std::vector<int> ww(n), vv(n);
        for (int i = 0; i < n; ++i) { ww[i] = 1 + static_cast<int>(rng() % 8); vv[i] = static_cast<int>(rng() % 20); }
        long long brute = 0;
        auto rec = [&](auto &&self, int i, int cap, long long val) -> void {
            if (i == n) { brute = std::max(brute, val); return; }
            for (int q = 0; q * ww[i] <= cap; ++q) self(self, i + 1, cap - q * ww[i], val + 1LL * q * vv[i]);
        };
        rec(rec, 0, W, 0);
        assert(unbounded_knapsack(ww, vv, W) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
