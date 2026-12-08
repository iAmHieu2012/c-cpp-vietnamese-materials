/**
 * @file 20_best_time_buy_sell_stock.cpp
 * @brief Thuật toán 3.20 - Mua bán cổ phiếu: một lần giao dịch và không giới hạn số lần giao dịch.
 *
 * Đề bài    : prices[i] là giá ngày i.
 *             (a) Được mua 1 lần và bán 1 lần (bán sau khi mua). Lợi nhuận lớn nhất?
 *             (b) Được giao dịch nhiều lần (nhưng chỉ giữ tối đa 1 cổ phiếu cùng lúc).
 * Ý tưởng   : (a) Duyệt từ trái, giữ giá thấp nhất đã thấy; lợi nhuận nếu bán hôm nay = giá - min.
 *             (b) Tham lam: cộng mọi đoạn tăng giá prices[i] - prices[i-1] > 0
 *                 (một đợt tăng dài = tổng các bước tăng nhỏ).
 *             Các biến thể có phí, có thời gian chờ, tối đa K lần: xem nhóm Quy hoạch động.
 * Độ phức tạp: O(N) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_best_time_buy_sell_stock.cpp -o stock
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

int max_profit_one(const std::vector<int> &p) {
    int min_price = INT_MAX, best = 0;
    for (int x : p) {
        min_price = std::min(min_price, x);
        best = std::max(best, x - min_price);
    }
    return best;
}

long long max_profit_unlimited(const std::vector<int> &p) {
    long long total = 0;
    for (size_t i = 1; i < p.size(); ++i) total += std::max(0, p[i] - p[i - 1]);
    return total;
}

// Đối chiếu (b) bằng DP hai trạng thái: đang cầm / không cầm cổ phiếu
static long long dp_unlimited(const std::vector<int> &p) {
    long long cash = 0, hold = LLONG_MIN / 2;
    for (int x : p) {
        long long new_cash = std::max(cash, hold + x);
        hold = std::max(hold, cash - x);
        cash = new_cash;
    }
    return cash;
}

int main() {
    std::vector<int> p = {7, 1, 5, 3, 6, 4};
    std::cout << "Mot giao dich: " << max_profit_one(p) << ", khong gioi han: " << max_profit_unlimited(p) << '\n';
    assert(max_profit_one(p) == 5 && max_profit_unlimited(p) == 7);
    assert(max_profit_one({7, 6, 4, 3, 1}) == 0);

    std::mt19937 rng(60);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 20);
        for (int &x : v) x = static_cast<int>(rng() % 50);
        int best = 0;
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j) best = std::max(best, v[j] - v[i]);
        assert(max_profit_one(v) == best);
        assert(max_profit_unlimited(v) == dp_unlimited(v));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
