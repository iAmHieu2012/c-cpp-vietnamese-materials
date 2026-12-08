/**
 * @file 04_coin_change_min.cpp
 * @brief Thuật toán 9.4 - Đổi tiền: số đồng xu ÍT NHẤT để được tổng S (mỗi loại dùng không giới hạn), có truy vết.
 *
 * Đề bài    : Mệnh giá {1, 3, 4}, cần 6 đồng -> ít nhất 2 đồng (3 + 3). Không đổi được thì -1.
 * Ý tưởng   : dp[s] = số đồng ít nhất để được tổng s. dp[0] = 0.
 *             dp[s] = 1 + min(dp[s - c]) với mọi mệnh giá c <= s.
 *             Tham lam (luôn lấy đồng lớn nhất) SAI với hệ mệnh giá này: 6 = 4 + 1 + 1 (3 đồng).
 *             Lưu last[s] = đồng xu cuối cùng được chọn để truy vết.
 * Độ phức tạp: O(S * K) với K mệnh giá
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_coin_change_min.cpp -o coin_change_min
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

int min_coins(const std::vector<int> &coins, int S, std::vector<int> *used = nullptr) {
    const int INF = INT_MAX / 2;
    std::vector<int> dp(S + 1, INF), last(S + 1, -1);
    dp[0] = 0;
    for (int s = 1; s <= S; ++s)
        for (int c : coins)
            if (c <= s && dp[s - c] + 1 < dp[s]) { dp[s] = dp[s - c] + 1; last[s] = c; }
    if (dp[S] >= INF) return -1;
    if (used) {
        used->clear();
        for (int s = S; s > 0; s -= last[s]) used->push_back(last[s]);
    }
    return dp[S];
}

int main() {
    std::vector<int> used;
    int k = min_coins({1, 3, 4}, 6, &used);
    std::cout << "Tong 6 voi {1, 3, 4}: " << k << " dong:";
    for (int c : used) std::cout << ' ' << c;
    std::cout << '\n';
    assert(k == 2 && used == std::vector<int>({3, 3}));
    assert(min_coins({2}, 3) == -1 && min_coins({1, 2, 5}, 11) == 3 && min_coins({7}, 0) == 0);

    std::mt19937 rng(304);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> coins(1 + rng() % 3);
        for (int &c : coins) c = 1 + static_cast<int>(rng() % 9);
        int S = static_cast<int>(rng() % 40);
        int best = INT_MAX; // BFS/vét cạn số lượng mỗi loại
        auto rec = [&](auto &&self, size_t i, int rem, int cnt) -> void {
            if (i == coins.size()) { if (rem == 0) best = std::min(best, cnt); return; }
            for (int q = 0; q * coins[i] <= rem; ++q) self(self, i + 1, rem - q * coins[i], cnt + q);
        };
        rec(rec, 0, S, 0);
        std::vector<int> u;
        int got = min_coins(coins, S, &u);
        assert(got == (best == INT_MAX ? -1 : best));
        if (got > 0) { int sum = 0; for (int c : u) sum += c; assert(sum == S && static_cast<int>(u.size()) == got); }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
