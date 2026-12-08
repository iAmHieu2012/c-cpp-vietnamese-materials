/**
 * @file 34_stock_k_transactions.cpp
 * @brief Thuật toán 9.34 - Mua bán cổ phiếu tối đa K giao dịch (Best Time to Buy and Sell Stock IV).
 *
 * Đề bài    : Giá N ngày, được thực hiện tối đa K cặp mua - bán (không giữ hai cổ phiếu cùng lúc). Lợi nhuận lớn nhất?
 * Ý tưởng   : buy[j] = tiền mặt tốt nhất khi đang cầm cổ phiếu của giao dịch thứ j;
 *             sell[j] = tiền tốt nhất sau khi hoàn tất j giao dịch.
 *               buy[j]  = max(buy[j], sell[j-1] - p)
 *               sell[j] = max(sell[j], buy[j] + p)
 *             Nếu K >= N/2 thì giới hạn không còn tác dụng -> dùng tham lam cộng mọi đoạn tăng (tránh O(N*K) lớn).
 *             K = 2 là bài "Stock III".
 * Độ phức tạp: O(N * K)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 34_stock_k_transactions.cpp -o stock_k_transactions
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

long long max_profit_k(int K, const std::vector<int> &p) {
    const int n = static_cast<int>(p.size());
    if (2 * K >= n) {
        long long s = 0;
        for (int i = 1; i < n; ++i) s += std::max(0, p[i] - p[i - 1]);
        return s;
    }
    std::vector<long long> buy(K + 1, LLONG_MIN / 2), sell(K + 1, 0);
    for (int x : p)
        for (int j = 1; j <= K; ++j) {
            buy[j] = std::max(buy[j], sell[j - 1] - x);
            sell[j] = std::max(sell[j], buy[j] + x);
        }
    return sell[K];
}

// Vét cạn: chọn tối đa K đoạn [mua, bán] rời nhau
static long long brute(const std::vector<int> &p, size_t start, int k) {
    if (k == 0) return 0;
    long long best = 0;
    for (size_t b = start; b < p.size(); ++b)
        for (size_t s = b + 1; s < p.size(); ++s)
            best = std::max(best, p[s] - p[b] + brute(p, s + 1, k - 1));
    return best;
}

int main() {
    std::cout << "K = 2, {3,3,5,0,0,3,1,4}: " << max_profit_k(2, {3, 3, 5, 0, 0, 3, 1, 4}) << '\n';
    assert(max_profit_k(2, {3, 3, 5, 0, 0, 3, 1, 4}) == 6 && max_profit_k(2, {2, 4, 1}) == 2);
    assert(max_profit_k(2, {3, 2, 6, 5, 0, 3}) == 7);

    std::mt19937 rng(334);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> p(rng() % 9);
        for (int &x : p) x = static_cast<int>(rng() % 10);
        int k = static_cast<int>(rng() % 4);
        assert(max_profit_k(k, p) == brute(p, 0, k));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
