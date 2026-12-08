/**
 * @file 02_climbing_stairs.cpp
 * @brief Thuật toán 9.2 - Leo cầu thang: số cách leo và chi phí nhỏ nhất (Min Cost Climbing Stairs).
 *
 * Đề bài    : (a) Cầu thang n bậc, mỗi lần bước được một trong các độ dài trong tập steps (ví dụ {1, 2}).
 *                 Có bao nhiêu cách lên tới đỉnh? (lấy modulo 1e9+7)
 *             (b) Bậc i có phí cost[i] khi đặt chân lên. Bắt đầu ở bậc 0 hoặc 1, mỗi lần bước 1 hoặc 2.
 *                 Chi phí nhỏ nhất để vượt qua bậc cuối?
 * Ý tưởng   : (a) ways[i] = tổng ways[i - s] với mọi s trong steps. steps = {1, 2} chính là Fibonacci.
 *             (b) dp[i] = cost[i] + min(dp[i-1], dp[i-2]); đáp án = min(dp[n-1], dp[n-2]).
 *             Cách đặt bài toán DP: (1) TRẠNG THÁI là gì, (2) CÔNG THỨC CHUYỂN, (3) TRƯỜNG HỢP CƠ SỞ, (4) ĐÁP ÁN nằm ở đâu.
 * Độ phức tạp: (a) O(n * |steps|) | (b) O(n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_climbing_stairs.cpp -o climbing_stairs
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

constexpr long long MOD = 1000000007LL;

long long count_ways(int n, const std::vector<int> &steps) {
    std::vector<long long> ways(n + 1, 0);
    ways[0] = 1; // Đứng yên ở mặt đất là 1 cách
    for (int i = 1; i <= n; ++i)
        for (int s : steps)
            if (i >= s) ways[i] = (ways[i] + ways[i - s]) % MOD;
    return ways[n];
}

int min_cost_climbing(const std::vector<int> &cost) {
    const size_t n = cost.size();
    std::vector<int> dp(n);
    dp[0] = cost[0];
    dp[1] = cost[1];
    for (size_t i = 2; i < n; ++i) dp[i] = cost[i] + std::min(dp[i - 1], dp[i - 2]);
    return std::min(dp[n - 1], dp[n - 2]);
}

int main() {
    std::cout << "5 bac, buoc 1 hoac 2: " << count_ways(5, {1, 2}) << " cach\n";
    assert(count_ways(5, {1, 2}) == 8 && count_ways(1, {1, 2}) == 1 && count_ways(4, {1, 2, 3}) == 7);
    assert(count_ways(0, {1, 2}) == 1);
    std::cout << "Chi phi nho nhat: " << min_cost_climbing({1, 100, 1, 1, 1, 100, 1, 1, 100, 1}) << '\n';
    assert(min_cost_climbing({10, 15, 20}) == 15 && min_cost_climbing({1, 100, 1, 1, 1, 100, 1, 1, 100, 1}) == 6);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
