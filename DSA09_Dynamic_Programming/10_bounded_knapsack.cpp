/**
 * @file 10_bounded_knapsack.cpp
 * @brief Thuật toán 9.10 - Cái túi giới hạn số lượng (Bounded Knapsack) bằng tách nhị phân (Binary Splitting).
 *
 * Đề bài    : Loại vật i có cnt[i] bản. Tổng giá trị lớn nhất với sức chứa W.
 * Ý tưởng   : Coi cnt[i] bản là cnt[i] vật 0/1 riêng -> O(W * Σcnt) có thể quá chậm.
 *             Tách cnt thành các gói 1, 2, 4, ..., 2^k, phần dư r (1 + 2 + ... + 2^k + r = cnt).
 *             Mọi số lượng từ 0 đến cnt đều biểu diễn được bằng tổ hợp các gói (như biểu diễn nhị phân)
 *             -> chỉ cần O(log cnt) vật 0/1 cho mỗi loại.
 * Độ phức tạp: O(W * Σ log(cnt[i]))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_bounded_knapsack.cpp -o bounded_knapsack
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long bounded_knapsack(const std::vector<int> &w, const std::vector<int> &v, const std::vector<int> &cnt, int W) {
    std::vector<long long> dp(W + 1, 0);
    for (size_t i = 0; i < w.size(); ++i) {
        int left = cnt[i];
        for (int k = 1; left > 0; k *= 2) {
            int take = std::min(k, left); // Gói gồm 'take' bản vật i
            left -= take;
            long long gw = 1LL * take * w[i], gv = 1LL * take * v[i];
            for (long long c = W; c >= gw; --c) dp[c] = std::max(dp[c], dp[c - gw] + gv);
        }
    }
    return dp[W];
}

int main() {
    std::vector<int> w = {2, 3, 4}, v = {3, 4, 5}, cnt = {3, 2, 1};
    std::cout << "W = 10: " << bounded_knapsack(w, v, cnt, 10) << '\n';
    assert(bounded_knapsack(w, v, cnt, 10) == 14); // 2+2+3+3 -> 3+3+4+4

    std::mt19937 rng(310);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 3), W = static_cast<int>(rng() % 40);
        std::vector<int> ww(n), vv(n), cc(n);
        for (int i = 0; i < n; ++i) {
            ww[i] = 1 + static_cast<int>(rng() % 6);
            vv[i] = static_cast<int>(rng() % 20);
            cc[i] = static_cast<int>(rng() % 10);
        }
        long long brute = 0;
        auto rec = [&](auto &&self, int i, int cap, long long val) -> void {
            if (i == n) { brute = std::max(brute, val); return; }
            for (int q = 0; q <= cc[i] && q * ww[i] <= cap; ++q) self(self, i + 1, cap - q * ww[i], val + 1LL * q * vv[i]);
        };
        rec(rec, 0, W, 0);
        assert(bounded_knapsack(ww, vv, cc, W) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
