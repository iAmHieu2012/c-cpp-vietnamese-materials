/**
 * @file 33_stock_state_machine.cpp
 * @brief Thuật toán 9.33 - Mua bán cổ phiếu có thời gian chờ (cooldown) và phí giao dịch: DP máy trạng thái.
 *
 * Đề bài    : Giao dịch bao nhiêu lần cũng được, nhưng:
 *             (a) Cooldown: sau khi BÁN phải nghỉ 1 ngày mới được mua lại.
 *             (b) Fee: mỗi giao dịch (mua + bán) mất phí fee.
 * Ý tưởng   : Mô hình hóa mỗi ngày bằng các TRẠNG THÁI và chuyển trạng thái:
 *             hold = đang cầm cổ phiếu, sold = vừa bán hôm nay, rest = không cầm và không vừa bán.
 *               hold' = max(hold, rest - p)       (giữ nguyên, hoặc mua từ trạng thái nghỉ)
 *               sold' = hold + p                  (bán)
 *               rest' = max(rest, sold)           (nghỉ)
 *             Khuôn mẫu "DP máy trạng thái" giải được cả họ bài cổ phiếu chỉ bằng cách đổi sơ đồ trạng thái.
 * Độ phức tạp: O(N) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 33_stock_state_machine.cpp -o stock_state_machine
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

long long profit_cooldown(const std::vector<int> &p) {
    long long hold = LLONG_MIN / 2, sold = LLONG_MIN / 2, rest = 0;
    for (int x : p) {
        long long h = std::max(hold, rest - x), s = hold + x, r = std::max(rest, sold);
        hold = h; sold = s; rest = r;
    }
    return std::max(sold, rest);
}

long long profit_fee(const std::vector<int> &p, int fee) {
    long long cash = 0, hold = LLONG_MIN / 2;
    for (int x : p) {
        long long c = std::max(cash, hold + x - fee);
        hold = std::max(hold, cash - x);
        cash = c;
    }
    return cash;
}

// Vét cạn: mỗi ngày chọn hành động
static long long brute(const std::vector<int> &p, size_t i, bool holding, bool cooldown, int fee, bool use_cd) {
    if (i == p.size()) return 0;
    long long best = brute(p, i + 1, holding, false, fee, use_cd); // Không làm gì
    if (holding) best = std::max(best, p[i] - fee + brute(p, i + 1, false, use_cd, fee, use_cd));
    else if (!cooldown) best = std::max(best, -p[i] + brute(p, i + 1, true, false, fee, use_cd));
    return best;
}

int main() {
    std::cout << "Cooldown {1,2,3,0,2}: " << profit_cooldown({1, 2, 3, 0, 2}) << ", phi 2 {1,3,2,8,4,9}: "
              << profit_fee({1, 3, 2, 8, 4, 9}, 2) << '\n';
    assert(profit_cooldown({1, 2, 3, 0, 2}) == 3 && profit_fee({1, 3, 2, 8, 4, 9}, 2) == 8);

    std::mt19937 rng(333);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> p(rng() % 10);
        for (int &x : p) x = static_cast<int>(rng() % 10);
        int fee = static_cast<int>(rng() % 4);
        assert(profit_cooldown(p) == brute(p, 0, false, false, 0, true));
        assert(profit_fee(p, fee) == brute(p, 0, false, false, fee, false));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
