/**
 * @file 06_aliens_trick.cpp
 * @brief Thuật toán 14.6 - Aliens Trick (WQS Binary Search / tối ưu Lagrange): bỏ chiều "đúng K lần" khỏi trạng thái DP.
 *
 * Đề bài    : Mua bán cổ phiếu tối đa K giao dịch (nhóm 9, bài 34) - DP thường O(N * K). Khi N, K tới 10^5 thì quá chậm.
 * Ý tưởng   : Gọi f(k) = lợi nhuận tốt nhất với đúng k giao dịch. f LÕM theo k (mỗi giao dịch thêm vào lời ít dần).
 *             Thay ràng buộc "tối đa K" bằng PHẠT lambda cho mỗi giao dịch: g(lambda) = max_k (f(k) - lambda * k),
 *             tính bằng DP KHÔNG có chiều k trong O(N), ghi lại số giao dịch cnt(lambda) (khi hòa, chọn ít giao dịch nhất).
 *             lambda càng lớn thì cnt càng nhỏ -> Binary Search lambda nhỏ nhất có cnt <= K; đáp án f(K) = g + lambda * K.
 *             (Nếu không cần đủ K giao dịch thì lambda = 0 đã cho cnt <= K và kết quả đúng.)
 *             Tên "Aliens" từ bài IOI 2016 Aliens dùng kỹ thuật này.
 * Độ phức tạp: O(N log(maxP)) thay vì O(N * K)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 06_aliens_trick.cpp -o aliens_trick
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

using State = std::pair<long long, int>; // (lợi nhuận, số giao dịch)

// Tốt hơn = lợi nhuận lớn hơn; bằng nhau thì ít giao dịch hơn
static State better(const State &a, const State &b) {
    if (a.first != b.first) return a.first > b.first ? a : b;
    return a.second <= b.second ? a : b;
}

static State penalized(const std::vector<int> &p, long long lambda) {
    State cash{0, 0}, hold{LLONG_MIN / 4, 0};
    for (int x : p) {
        State sell{hold.first + x - lambda, hold.second + 1}; // Mỗi giao dịch hoàn tất bị phạt lambda
        State buy{cash.first - x, cash.second};
        cash = better(cash, sell);
        hold = better(hold, buy);
    }
    return cash;
}

long long max_profit_k_aliens(const std::vector<int> &p, int K) {
    long long lo = 0, hi = 1;
    for (int x : p) hi = std::max<long long>(hi, x + 1);
    while (lo < hi) { // lambda nhỏ nhất có cnt <= K
        long long mid = (lo + hi) / 2;
        if (penalized(p, mid).second <= K) hi = mid;
        else lo = mid + 1;
    }
    State s = penalized(p, lo);
    return s.first + lo * K;
}

static long long dp_k(const std::vector<int> &p, int K) {
    std::vector<long long> buy(K + 1, LLONG_MIN / 4), sell(K + 1, 0);
    for (int x : p)
        for (int j = 1; j <= K; ++j) {
            buy[j] = std::max(buy[j], sell[j - 1] - x);
            sell[j] = std::max(sell[j], buy[j] + x);
        }
    return sell[K];
}

int main() {
    std::vector<int> p = {3, 2, 6, 5, 0, 3};
    std::cout << "K = 2: " << max_profit_k_aliens(p, 2) << " (DP thuong: " << dp_k(p, 2) << ")\n";
    assert(max_profit_k_aliens(p, 2) == 7);
    std::mt19937 rng(1406);
    for (int t = 0; t < 1000; ++t) {
        std::vector<int> v(rng() % 30);
        for (int &x : v) x = static_cast<int>(rng() % 50);
        int K = static_cast<int>(rng() % 10);
        assert(max_profit_k_aliens(v, K) == dp_k(v, K));
    }
    std::vector<int> big(200000);
    for (int &x : big) x = static_cast<int>(rng() % 1000000);
    std::cout << "N = 200000, K = 50000: loi nhuan = " << max_profit_k_aliens(big, 50000) << " (O(N log P))\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
