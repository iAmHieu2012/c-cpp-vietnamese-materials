/**
 * @file 05_dp_1d_memo_vs_tabulation.cpp
 * @brief Bài 4.7: Quy hoạch động 1 chiều (Top-Down vs Bottom-Up) qua House Robber, Coin Change và dãy con tăng dài nhất (LIS).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 05_dp_1d_memo_vs_tabulation.cpp -o 05_dp_1d_memo_vs_tabulation
 */

#include <algorithm>
#include <iostream>
#include <vector>

// ============================================================================
// 1. HOUSE ROBBER: SO SÁNH TOP-DOWN MEMOIZATION VS BOTTOM-UP O(1) SPACE
// Không được lấy 2 phần tử kề nhau, tìm tổng lớn nhất
// ============================================================================
int robMemoRec(int i, const std::vector<int> &nums, std::vector<int> &memo) {
    if (i < 0) return 0;
    if (memo[i] != -1) return memo[i];
    int skip = robMemoRec(i - 1, nums, memo);
    int take = nums[i] + robMemoRec(i - 2, nums, memo);
    return memo[i] = std::max(skip, take);
}

int robBottomUpO1(const std::vector<int> &nums) {
    int prev2 = 0; // dp[i - 2]
    int prev1 = 0; // dp[i - 1]
    for (int money : nums) {
        int curr = std::max(prev1, prev2 + money);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// ============================================================================
// 2. COIN CHANGE (UNBOUNDED 1D DP): TÌM SỐ ĐỒNG XU ÍT NHẤT TẠO RA AMOUNT
// ============================================================================
int coinChangeMin(const std::vector<int> &coins, int amount) {
    const int INF = amount + 1;
    std::vector<int> dp(amount + 1, INF);
    dp[0] = 0;

    for (int coin : coins) {
        // Duyệt xuôi từ coin -> amount vì mỗi mệnh giá dùng được nhiều lần
        for (int a = coin; a <= amount; ++a) {
            dp[a] = std::min(dp[a], dp[a - coin] + 1);
        }
    }
    return (dp[amount] > amount) ? -1 : dp[amount];
}

// ============================================================================
// 3. LONGEST INCREASING SUBSEQUENCE (LIS): DP O(N^2) VS BINARY SEARCH O(N log N)
// ============================================================================
int lisClassicN2(const std::vector<int> &nums) {
    int n = static_cast<int>(nums.size());
    std::vector<int> dp(n, 1); // dp[i]: độ dài LIS kết thúc tại i
    int best = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (nums[j] < nums[i]) {
                dp[i] = std::max(dp[i], dp[j] + 1);
            }
        }
        best = std::max(best, dp[i]);
    }
    return best;
}

int lisOptimalNLogN(const std::vector<int> &nums) {
    std::vector<int> tails; // tails[i]: phần tử cuối nhỏ nhất của LIS độ dài i + 1
    for (int x : nums) {
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return static_cast<int>(tails.size());
}

int main() {
    std::cout << "=== 1. HOUSE ROBBER (TOP-DOWN MEMO VS BOTTOM-UP O(1) SPACE) ===\n";
    std::vector<int> houses = {2, 7, 9, 3, 1, 8};
    std::vector<int> memo(houses.size(), -1);
    std::cout << "  Top-Down Memoization : "
              << robMemoRec(static_cast<int>(houses.size()) - 1, houses, memo) << "\n";
    std::cout << "  Bottom-Up O(1) Space : " << robBottomUpO1(houses) << "\n\n";

    std::cout << "=== 2. COIN CHANGE (1D UNBOUNDED DP) ===\n";
    std::cout << "  Menh gia {1, 3, 4}, amount = 6 -> So to it nhat = "
              << coinChangeMin({1, 3, 4}, 6) << " (3 + 3)\n";
    std::cout << "  Menh gia {1, 2, 5}, amount = 11 -> So to it nhat = "
              << coinChangeMin({1, 2, 5}, 11) << " (5 + 5 + 1)\n\n";

    std::cout << "=== 3. LONGEST INCREASING SUBSEQUENCE (O(N^2) VS O(N log N)) ===\n";
    std::vector<int> arr = {10, 9, 2, 5, 3, 7, 101, 18};
    std::cout << "  LIS Classic O(N^2)     = " << lisClassicN2(arr) << "\n";
    std::cout << "  LIS Optimal O(N log N) = " << lisOptimalNLogN(arr) << "\n";

    return 0;
}
