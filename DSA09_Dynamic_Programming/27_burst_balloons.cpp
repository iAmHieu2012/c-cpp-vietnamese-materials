/**
 * @file 27_burst_balloons.cpp
 * @brief Thuật toán 9.27 - Bắn bóng bay (Burst Balloons): DP khoảng với ý tưởng "quả bóng bị bắn CUỐI CÙNG".
 *
 * Đề bài    : Bóng i có số nums[i]. Bắn bóng i được nums[trái] * nums[i] * nums[phải] điểm (trái/phải là bóng CÒN LẠI
 *             kề nó; ngoài biên coi là 1). Bắn hết bóng theo thứ tự nào để tổng điểm lớn nhất?
 * Ý tưởng   : Chọn quả bắn ĐẦU TIÊN thì hai bên còn phụ thuộc nhau (hàng xóm thay đổi) -> khó.
 *             Chọn quả bắn CUỐI CÙNG k trong khoảng mở (i, j): khi bắn k, chỉ còn hai biên i và j
 *             -> điểm = a[i] * a[k] * a[j], và hai khoảng (i, k), (k, j) độc lập với nhau.
 *             dp[i][j] = max over k của dp[i][k] + dp[k][j] + a[i] * a[k] * a[j], với a có thêm 1 ở hai đầu.
 * Độ phức tạp: O(n^3)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 27_burst_balloons.cpp -o burst_balloons
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

long long max_coins(const std::vector<int> &nums) {
    std::vector<int> a = {1};
    a.insert(a.end(), nums.begin(), nums.end());
    a.push_back(1);
    const int n = static_cast<int>(a.size());
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(n, 0)); // khoảng MỞ (i, j)
    for (int len = 2; len < n; ++len)
        for (int i = 0; i + len < n; ++i) {
            int j = i + len;
            for (int k = i + 1; k < j; ++k)
                dp[i][j] = std::max(dp[i][j], dp[i][k] + dp[k][j] + 1LL * a[i] * a[k] * a[j]);
        }
    return dp[0][n - 1];
}

int main() {
    std::cout << "{3, 1, 5, 8} -> " << max_coins({3, 1, 5, 8}) << " diem\n";
    assert(max_coins({3, 1, 5, 8}) == 167 && max_coins({1, 5}) == 10 && max_coins({}) == 0);

    std::mt19937 rng(327);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> v(rng() % 7);
        for (int &x : v) x = static_cast<int>(rng() % 10);
        std::vector<int> order(v.size());
        std::iota(order.begin(), order.end(), 0);
        long long best = 0;
        do { // Thử mọi thứ tự bắn
            std::vector<bool> gone(v.size(), false);
            long long s = 0;
            for (int idx : order) {
                long long l = 1, r = 1;
                for (int k = idx - 1; k >= 0; --k) if (!gone[k]) { l = v[k]; break; }
                for (size_t k = idx + 1; k < v.size(); ++k) if (!gone[k]) { r = v[k]; break; }
                s += l * v[idx] * r;
                gone[idx] = true;
            }
            best = std::max(best, s);
        } while (std::next_permutation(order.begin(), order.end()));
        assert(max_coins(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
