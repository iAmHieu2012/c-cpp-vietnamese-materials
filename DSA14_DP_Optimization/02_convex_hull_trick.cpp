/**
 * @file 02_convex_hull_trick.cpp
 * @brief Thuật toán 14.2 - Convex Hull Trick: dp[i] = min_j (dp[j] + (h[i] - h[j])^2) + C trong O(n) thay vì O(n^2).
 *
 * Đề bài    : (Frog 3, AtCoder DP Z) N hòn đá độ cao TĂNG DẦN h[i]. Ếch nhảy từ đá j sang đá i (j < i) tốn (h_i - h_j)^2 + C.
 *             Chi phí nhỏ nhất để đi từ đá 0 tới đá N-1?
 * Ý tưởng   : Khai triển: dp[j] + h_j^2 - 2 h_j h_i + h_i^2 + C. Với i cố định, mỗi j là một ĐƯỜNG THẲNG
 *             y = m_j * x + b_j với m_j = -2 h_j, b_j = dp[j] + h_j^2, tại x = h_i. Cần min các đường thẳng tại x.
 *             Hệ số góc thêm vào GIẢM dần, truy vấn x TĂNG dần -> giữ bao lồi dưới trong deque:
 *             - Thêm đường: bỏ đường cuối nếu nó không còn là min ở đâu cả (bị kẹp giữa hai đường kia).
 *             - Truy vấn: bỏ đường đầu khi đường thứ hai tốt hơn tại x (x chỉ tăng nên bỏ vĩnh viễn được).
 *             Không có tính đơn điệu thì dùng Li Chao Tree (bài 14.3).
 * Độ phức tạp: O(n) (khấu hao)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_convex_hull_trick.cpp -o convex_hull_trick
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <iostream>
#include <random>
#include <vector>

struct Line {
    long long m, b;
    long long at(long long x) const { return m * x + b; }
};

// l2 bị "kẹp" (không bao giờ là min) giữa l1 và l3, với m1 > m2 > m3
static bool useless(const Line &l1, const Line &l2, const Line &l3) {
    // giao(l1, l3) nằm bên trái hoặc trùng giao(l1, l2)  <=>  (b3 - b1)(m1 - m2) <= (b2 - b1)(m1 - m3)
    return static_cast<__int128>(l3.b - l1.b) * (l1.m - l2.m) <= static_cast<__int128>(l2.b - l1.b) * (l1.m - l3.m);
}

long long frog3(const std::vector<long long> &h, long long C) {
    const int n = static_cast<int>(h.size());
    std::vector<long long> dp(n, 0);
    std::deque<Line> hull;
    hull.push_back({-2 * h[0], dp[0] + h[0] * h[0]});
    for (int i = 1; i < n; ++i) {
        long long x = h[i];
        while (hull.size() >= 2 && hull[1].at(x) <= hull[0].at(x)) hull.pop_front();
        dp[i] = hull[0].at(x) + x * x + C;
        Line nl{-2 * h[i], dp[i] + h[i] * h[i]};
        while (hull.size() >= 2 && useless(hull[hull.size() - 2], hull.back(), nl)) hull.pop_back();
        hull.push_back(nl);
    }
    return dp[n - 1];
}

static long long brute(const std::vector<long long> &h, long long C) {
    const int n = static_cast<int>(h.size());
    std::vector<long long> dp(n, LLONG_MAX);
    dp[0] = 0;
    for (int i = 1; i < n; ++i)
        for (int j = 0; j < i; ++j) dp[i] = std::min(dp[i], dp[j] + (h[i] - h[j]) * (h[i] - h[j]) + C);
    return dp[n - 1];
}

int main() {
    std::cout << "Frog 3, h = {1,2,3,4,5}, C = 6: " << frog3({1, 2, 3, 4, 5}, 6) << '\n';
    assert(frog3({1, 2, 3, 4, 5}, 6) == 20 && frog3({1, 3, 4, 5, 10, 11, 12, 13}, 5) == 62); // Ví dụ mẫu của đề
    assert(frog3({500000, 1000000}, 1000000000000LL) == 1250000000000LL);
    std::mt19937 rng(1402);
    for (int t = 0; t < 500; ++t) {
        std::vector<long long> h(1 + rng() % 60);
        long long cur = 0;
        for (auto &x : h) x = (cur += 1 + rng() % 20); // tăng ngặt
        long long C = static_cast<long long>(rng() % 200);
        assert(frog3(h, C) == brute(h, C));
    }
    std::vector<long long> big(200000);
    for (int i = 0; i < 200000; ++i) big[i] = 1LL * i * 5000 + 1;
    std::cout << "N = 200000: chi phi = " << frog3(big, 1000000000000LL) << " (O(N), tuc thi)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
