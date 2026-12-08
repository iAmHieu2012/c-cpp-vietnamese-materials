/**
 * @file 01_monotonic_queue_dp.cpp
 * @brief Thuật toán 14.1 - Tối ưu DP bằng hàng đợi đơn điệu: dp[i] = a[i] + max(dp[j]) với j trong cửa sổ trượt.
 *
 * Đề bài    : (Constrained Subsequence Sum / Jump Game VI) Bắt đầu ở ô 0, mỗi bước nhảy về phía trước 1..k ô, cộng giá trị
 *             các ô đã đứng. Tổng lớn nhất khi tới ô cuối?
 * Ý tưởng   : dp[i] = a[i] + max(dp[i-k], ..., dp[i-1]). Tính max mỗi lần tốn O(k) -> O(n*k).
 *             Các j hợp lệ tạo thành CỬA SỔ TRƯỢT -> dùng Monotonic Deque (nhóm 3, bài 12) giữ chỉ số có dp giảm dần:
 *             đầu deque là max, bỏ đầu khi ra khỏi cửa sổ, bỏ cuối khi dp mới lớn hơn.
 *             Dấu hiệu nhận biết: công thức chuyển là min/max trên một đoạn j trượt theo i.
 * Độ phức tạp: O(n) thay vì O(n * k)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_monotonic_queue_dp.cpp -o monotonic_queue_dp
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <iostream>
#include <random>
#include <vector>

long long max_jump_score(const std::vector<int> &a, int k) {
    const int n = static_cast<int>(a.size());
    std::vector<long long> dp(n);
    std::deque<int> dq; // chỉ số, dp giảm dần
    dp[0] = a[0];
    dq.push_back(0);
    for (int i = 1; i < n; ++i) {
        while (dq.front() < i - k) dq.pop_front();
        dp[i] = a[i] + dp[dq.front()];
        while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back();
        dq.push_back(i);
    }
    return dp[n - 1];
}

static long long brute(const std::vector<int> &a, int k) {
    const int n = static_cast<int>(a.size());
    std::vector<long long> dp(n, LLONG_MIN);
    dp[0] = a[0];
    for (int i = 1; i < n; ++i)
        for (int j = std::max(0, i - k); j < i; ++j) dp[i] = std::max(dp[i], dp[j] + a[i]);
    return dp[n - 1];
}

int main() {
    std::cout << "{1,-1,-2,4,-7,3}, k = 2: " << max_jump_score({1, -1, -2, 4, -7, 3}, 2) << '\n';
    assert(max_jump_score({1, -1, -2, 4, -7, 3}, 2) == 7 && max_jump_score({10, -5, -2, 4, 0, 3}, 3) == 17);
    std::mt19937 rng(1401);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(1 + rng() % 50);
        for (int &x : v) x = static_cast<int>(rng() % 41) - 20;
        int k = 1 + static_cast<int>(rng() % 10);
        assert(max_jump_score(v, k) == brute(v, k));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
