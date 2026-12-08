/**
 * @file 11_bs_answer_split_array.cpp
 * @brief Thuật toán 2.11 - Binary Search on Answer: chia sách cho K học sinh (Book Allocation / Split Array).
 *
 * Đề bài    : N quyển sách xếp theo thứ tự, quyển i có pages[i] trang. Chia thành K đoạn LIÊN TIẾP
 *             (mỗi học sinh một đoạn) sao cho số trang của đoạn NHIỀU NHẤT là NHỎ NHẤT.
 *             Bài tương tự: K máy in, K ngày giao hàng (Capacity to Ship Packages within D Days).
 * Ý tưởng   : Hỏi "có chia được thành <= K đoạn mà mỗi đoạn <= M trang không?" -> tham lam O(N):
 *             cộng dồn, vượt M thì mở đoạn mới. M càng lớn càng dễ -> đơn điệu -> Binary Search trên M,
 *             trong khoảng [max(pages), sum(pages)].
 * Độ phức tạp: O(N log(sum))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_bs_answer_split_array.cpp -o split_array
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

static bool feasible(const std::vector<int> &pages, int k, long long limit) {
    int parts = 1;
    long long cur = 0;
    for (int p : pages) {
        if (cur + p > limit) { ++parts; cur = 0; }
        cur += p;
    }
    return parts <= k;
}

long long min_max_pages(const std::vector<int> &pages, int k) {
    long long lo = *std::max_element(pages.begin(), pages.end());
    long long hi = std::accumulate(pages.begin(), pages.end(), 0LL);
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2; // Tìm giá trị NHỎ NHẤT thỏa mãn -> làm tròn xuống
        if (feasible(pages, k, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// Đối chiếu bằng quy hoạch động O(N^2 K)
static long long dp_check(const std::vector<int> &a, int k) {
    int n = static_cast<int>(a.size());
    const long long INF = 1LL << 60;
    std::vector<std::vector<long long>> dp(k + 1, std::vector<long long>(n + 1, INF));
    dp[0][0] = 0;
    for (int j = 1; j <= k; ++j)
        for (int i = 1; i <= n; ++i) {
            long long s = 0;
            for (int p = i; p >= 1; --p) {
                s += a[p - 1];
                if (dp[j - 1][p - 1] < INF) dp[j][i] = std::min(dp[j][i], std::max(dp[j - 1][p - 1], s));
            }
        }
    long long best = INF;
    for (int j = 1; j <= k; ++j) best = std::min(best, dp[j][n]);
    return best;
}

int main() {
    std::vector<int> pages = {12, 34, 67, 90};
    std::cout << "Chia 4 quyen cho 2 hoc sinh, doan nhieu nhat it nhat la " << min_max_pages(pages, 2) << " trang\n";
    assert(min_max_pages(pages, 2) == 113); // [12, 34, 67] | [90]

    std::mt19937 rng(31);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(1 + rng() % 10);
        for (int &x : a) x = 1 + static_cast<int>(rng() % 50);
        int k = 1 + static_cast<int>(rng() % a.size());
        assert(min_max_pages(a, k) == dp_check(a, k));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
