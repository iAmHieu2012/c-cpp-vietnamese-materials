/**
 * @file 06_coin_greedy_vs_dp.cpp
 * @brief Thuật toán 10.6 - Đổi tiền tham lam: khi nào ĐÚNG (hệ tiền chuẩn) và khi nào SAI, kiểm tra tự động.
 *
 * Đề bài    : Trả lại S đồng bằng ít tờ tiền nhất. Tham lam = luôn lấy mệnh giá lớn nhất còn lấy được.
 * Ý tưởng   : Với hệ tiền "chuẩn" (canonical) như tiền Việt Nam 1, 2, 5, 10, 20, 50, ... hay đồng xu Mỹ 1, 5, 10, 25,
 *             tham lam luôn tối ưu. Với hệ {1, 3, 4}, tham lam trả 6 = 4 + 1 + 1 (3 tờ) trong khi tối ưu là 3 + 3.
 *             Kiểm tra một hệ có chuẩn không: theo định lý Kozen-Zaks, nếu tham lam sai thì phản ví dụ nhỏ nhất
 *             nhỏ hơn tổng hai mệnh giá lớn nhất -> so tham lam với DP trên khoảng đó là đủ.
 *             Bài học: tham lam CẦN CHỨNG MINH; không chứng minh được thì dùng DP (nhóm 9, bài 4).
 * Độ phức tạp: Tham lam O(K) mỗi lần | kiểm tra hệ O(K * (c_max + c_max2))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_coin_greedy_vs_dp.cpp -o coin_greedy_vs_dp
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

int greedy_coins(std::vector<int> coins, int S) { // coins chứa 1 nên luôn trả được
    std::sort(coins.rbegin(), coins.rend());
    int count = 0;
    for (int c : coins) { count += S / c; S %= c; }
    return count;
}

std::vector<int> dp_coins(const std::vector<int> &coins, int limit) {
    std::vector<int> dp(limit + 1, INT_MAX / 2);
    dp[0] = 0;
    for (int s = 1; s <= limit; ++s)
        for (int c : coins) if (c <= s) dp[s] = std::min(dp[s], dp[s - c] + 1);
    return dp;
}

// Trả về số tiền nhỏ nhất mà tham lam sai, hoặc -1 nếu hệ tiền chuẩn
int smallest_counterexample(std::vector<int> coins) {
    std::sort(coins.begin(), coins.end());
    int n = static_cast<int>(coins.size());
    int limit = n >= 2 ? coins[n - 1] + coins[n - 2] : coins[0];
    auto dp = dp_coins(coins, limit);
    for (int s = 1; s <= limit; ++s)
        if (greedy_coins(coins, s) != dp[s]) return s;
    return -1;
}

int main() {
    std::vector<int> vnd = {1, 2, 5, 10, 20, 50, 100, 200, 500};
    std::vector<int> usd = {1, 5, 10, 25}, weird = {1, 3, 4};
    std::cout << "Tien Viet Nam: " << (smallest_counterexample(vnd) == -1 ? "tham lam luon dung" : "co the sai") << '\n';
    std::cout << "He {1, 3, 4}: tham lam sai lan dau o so tien " << smallest_counterexample(weird) << '\n';
    assert(smallest_counterexample(vnd) == -1 && smallest_counterexample(usd) == -1);
    assert(smallest_counterexample(weird) == 6 && greedy_coins(weird, 6) == 3 && dp_coins(weird, 6)[6] == 2);
    assert(smallest_counterexample({1, 7, 10}) == 14); // Tham lam: 10+1+1+1+1 (5 đồng), tối ưu 7+7

    // Kiểm chứng định lý: nếu hệ chuẩn trên khoảng nhỏ thì chuẩn trên khoảng lớn
    for (int a = 2; a <= 8; ++a)
        for (int b = a + 1; b <= 15; ++b) {
            std::vector<int> c = {1, a, b};
            auto dp = dp_coins(c, 200);
            bool all_ok = true;
            for (int s = 1; s <= 200; ++s) all_ok &= greedy_coins(c, s) == dp[s];
            assert(all_ok == (smallest_counterexample(c) == -1));
        }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
