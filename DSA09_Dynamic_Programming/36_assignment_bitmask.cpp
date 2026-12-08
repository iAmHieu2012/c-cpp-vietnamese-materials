/**
 * @file 36_assignment_bitmask.cpp
 * @brief Thuật toán 9.36 - DP bitmask trên tập con: phân công N người N việc và chia đồ vào K túi bằng nhau.
 *
 * Đề bài    : (a) Phân công: cost[i][j] là chi phí người i làm việc j, mỗi người đúng 1 việc. Chi phí nhỏ nhất?
 *             (b) Partition to K Equal Sum Subsets: chia mảng thành K nhóm có tổng bằng nhau được không?
 * Ý tưởng   : (a) dp[mask] = chi phí nhỏ nhất khi các việc trong mask đã được giao cho popcount(mask) người ĐẦU TIÊN.
 *                 Người tiếp theo là i = popcount(mask), thử giao mọi việc j chưa có trong mask. O(2^N * N).
 *                 (So với N! hoán vị: N = 20 thì 2*10^7 so với 2.4*10^18.)
 *             (b) dp[mask] = phần dư (tổng các phần tử trong mask) % target nếu mask "xếp được" theo thứ tự lấp đầy
 *                 từng túi, -1 nếu không. Thêm phần tử x chỉ khi dp[mask] + x <= target.
 * Độ phức tạp: O(2^N * N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 36_assignment_bitmask.cpp -o assignment_bitmask
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

int assignment(const std::vector<std::vector<int>> &cost) {
    const int n = static_cast<int>(cost.size());
    std::vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (dp[mask] == INT_MAX) continue;
        int i = __builtin_popcount(mask);
        if (i == n) continue;
        for (int j = 0; j < n; ++j)
            if (!(mask >> j & 1)) dp[mask | 1 << j] = std::min(dp[mask | 1 << j], dp[mask] + cost[i][j]);
    }
    return dp[(1 << n) - 1];
}

bool can_partition_k(const std::vector<int> &a, int k) {
    int total = std::accumulate(a.begin(), a.end(), 0);
    if (k <= 0 || total % k) return false;
    int target = total / k, n = static_cast<int>(a.size());
    std::vector<int> dp(1 << n, -1);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (dp[mask] < 0) continue;
        for (int i = 0; i < n; ++i)
            if (!(mask >> i & 1) && dp[mask] + a[i] <= target) dp[mask | 1 << i] = (dp[mask] + a[i]) % target;
    }
    return dp[(1 << n) - 1] == 0;
}

int main() {
    std::vector<std::vector<int>> c = {{9, 2, 7, 8}, {6, 4, 3, 7}, {5, 8, 1, 8}, {7, 6, 9, 4}};
    std::cout << "Phan cong toi uu = " << assignment(c) << ", {4,3,2,3,5,2,1} chia 4 nhom bang nhau? "
              << can_partition_k({4, 3, 2, 3, 5, 2, 1}, 4) << '\n';
    assert(assignment(c) == 13 && can_partition_k({4, 3, 2, 3, 5, 2, 1}, 4) && !can_partition_k({1, 2, 3, 4}, 3));

    std::mt19937 rng(336);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 7);
        std::vector<std::vector<int>> m(n, std::vector<int>(n));
        for (auto &row : m) for (int &x : row) x = static_cast<int>(rng() % 20);
        std::vector<int> perm(n);
        std::iota(perm.begin(), perm.end(), 0);
        int brute = INT_MAX;
        do {
            int s = 0;
            for (int i = 0; i < n; ++i) s += m[i][perm[i]];
            brute = std::min(brute, s);
        } while (std::next_permutation(perm.begin(), perm.end()));
        assert(assignment(m) == brute);

        std::vector<int> a(1 + rng() % 8);
        for (int &x : a) x = 1 + static_cast<int>(rng() % 6);
        int k = 1 + static_cast<int>(rng() % 4);
        // Vét cạn: gán mỗi phần tử vào một trong k nhóm
        int total = std::accumulate(a.begin(), a.end(), 0);
        bool ok = false;
        std::vector<int> grp(a.size(), 0);
        while (!ok) {
            std::vector<int> sums(k, 0);
            for (size_t i = 0; i < a.size(); ++i) sums[grp[i]] += a[i];
            ok = total % k == 0 && std::all_of(sums.begin(), sums.end(), [&](int s) { return s == total / k; });
            size_t i = 0;
            while (i < a.size() && ++grp[i] == k) grp[i++] = 0;
            if (i == a.size()) break;
        }
        assert(can_partition_k(a, k) == ok);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
