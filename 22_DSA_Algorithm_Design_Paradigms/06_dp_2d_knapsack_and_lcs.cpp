/**
 * @file 06_dp_2d_knapsack_and_lcs.cpp
 * @brief Bài 4.7: Quy hoạch động 2 chiều với bài toán cái túi 0/1 (truy vết và tối ưu O(W)) và chuỗi con chung dài nhất (LCS).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 06_dp_2d_knapsack_and_lcs.cpp -o 06_dp_2d_knapsack_and_lcs
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// 1. 0/1 KNAPSACK: BẢNG 2D KÈM TRUY VẾT ĐỒ VẬT ĐÃ CHỌN & BẢN TỐI ƯU 1D O(W)
// ============================================================================
void knapsack2DWithTrace(const std::vector<int> &w, const std::vector<int> &v, int W) {
    int n = static_cast<int>(w.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));

    for (int i = 1; i <= n; ++i) {
        for (int cap = 0; cap <= W; ++cap) {
            dp[i][cap] = dp[i - 1][cap]; // Không chọn vật thứ i
            if (w[i - 1] <= cap) {
                dp[i][cap] = std::max(dp[i][cap], dp[i - 1][cap - w[i - 1]] + v[i - 1]);
            }
        }
    }

    // Truy vết ngược từ dp[n][W] để biết những đồ vật nào đã được chọn
    std::vector<int> chosenItems;
    int cap = W;
    for (int i = n; i >= 1; --i) {
        if (dp[i][cap] != dp[i - 1][cap]) {
            chosenItems.push_back(i - 1);
            cap -= w[i - 1];
        }
    }
    std::reverse(chosenItems.begin(), chosenItems.end());

    std::cout << "  [2D Table] Gia tri toi da = " << dp[n][W] << " | Cac vat da chon: ";
    for (int idx : chosenItems) {
        std::cout << "(item#" << idx << ": w=" << w[idx] << ", v=" << v[idx] << ") ";
    }
    std::cout << "\n";
}

int knapsack1DSpaceOptimized(const std::vector<int> &w, const std::vector<int> &v, int W) {
    std::vector<int> dp(W + 1, 0);
    for (size_t i = 0; i < w.size(); ++i) {
        // BẮT BUỘC duyệt ngược từ W về w[i] để mỗi vật chỉ chọn tối đa 1 lần!
        for (int cap = W; cap >= w[i]; --cap) {
            dp[cap] = std::max(dp[cap], dp[cap - w[i]] + v[i]);
        }
    }
    return dp[W];
}

// ============================================================================
// 2. LONGEST COMMON SUBSEQUENCE (LCS - 2D DP + TRUY VẾT CHUỖI CON CHUNG)
// ============================================================================
std::string longestCommonSubsequence(const std::string &s1, const std::string &s2) {
    int n = static_cast<int>(s1.size());
    int m = static_cast<int>(s2.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (s1[i - 1] == s2[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    // Truy vết ngược từ dp[n][m] để tái tạo chuỗi LCS thực tế
    std::string lcs;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (s1[i - 1] == s2[j - 1]) {
            lcs.push_back(s1[i - 1]);
            --i;
            --j;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }
    std::reverse(lcs.begin(), lcs.end());
    return lcs;
}

int main() {
    std::cout << "=== 1. 0/1 KNAPSACK (2D TABLE + TRUY VET VS 1D O(W) SPACE) ===\n";
    std::vector<int> weights = {2, 3, 4, 5};
    std::vector<int> values = {3, 4, 5, 8};
    int W = 7;

    knapsack2DWithTrace(weights, values, W);
    std::cout << "  [1D O(W) ] Gia tri toi da = "
              << knapsack1DSpaceOptimized(weights, values, W) << "\n\n";

    std::cout << "=== 2. LONGEST COMMON SUBSEQUENCE (2D DP + TRUY VET CHUOI) ===\n";
    std::string a = "AGGTAB";
    std::string b = "GXTXAYB";
    std::string lcs = longestCommonSubsequence(a, b);
    std::cout << "  s1 = \"" << a << "\", s2 = \"" << b << "\"\n";
    std::cout << "  -> LCS = \"" << lcs << "\" (Do dai = " << lcs.size() << ")\n";

    return 0;
}
