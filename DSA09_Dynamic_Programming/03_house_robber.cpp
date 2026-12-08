/**
 * @file 03_house_robber.cpp
 * @brief Thuật toán 9.3 - House Robber: chọn các phần tử KHÔNG KỀ NHAU có tổng lớn nhất (dãy thẳng và dãy vòng).
 *
 * Đề bài    : (I) Dãy nhà có tiền a[i], không được lấy hai nhà liền kề. Tổng lớn nhất?
 *             (II) Các nhà xếp thành VÒNG TRÒN (nhà đầu và nhà cuối kề nhau).
 * Ý tưởng   : (I) dp[i] = max(dp[i-1] (bỏ nhà i), dp[i-2] + a[i] (lấy nhà i)). Chỉ cần 2 biến.
 *             (II) Không thể lấy cả nhà đầu và nhà cuối -> đáp án = max(giải (I) trên a[0..n-2], trên a[1..n-1]).
 *             Kỹ thuật "phá vòng thành dãy" dùng cho rất nhiều bài toán trên vòng tròn.
 * Độ phức tạp: O(n) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_house_robber.cpp -o house_robber
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long rob_line(const std::vector<int> &a, size_t lo, size_t hi) { // [lo, hi)
    long long take = 0, skip = 0; // take: lấy nhà trước, skip: không lấy nhà trước
    for (size_t i = lo; i < hi; ++i) {
        long long new_take = skip + a[i];
        skip = std::max(skip, take);
        take = new_take;
    }
    return std::max(take, skip);
}

long long rob_circle(const std::vector<int> &a) {
    if (a.size() == 1) return a[0];
    return std::max(rob_line(a, 0, a.size() - 1), rob_line(a, 1, a.size()));
}

int main() {
    std::vector<int> a = {2, 7, 9, 3, 1};
    std::cout << "Day thang: " << rob_line(a, 0, a.size()) << ", vong tron: " << rob_circle(a) << '\n';
    assert(rob_line(a, 0, a.size()) == 12 && rob_circle(a) == 11);
    assert(rob_circle({2, 3, 2}) == 3 && rob_circle({1, 2, 3, 1}) == 4);

    std::mt19937 rng(303);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 12);
        std::vector<int> v(n);
        for (int &x : v) x = static_cast<int>(rng() % 50);
        long long b1 = 0, b2 = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (mask & (mask << 1)) continue; // Có hai nhà kề nhau
            long long s = 0;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) s += v[i];
            b1 = std::max(b1, s);
            if (!(n > 1 && (mask & 1) && (mask >> (n - 1) & 1))) b2 = std::max(b2, s);
        }
        assert(rob_line(v, 0, n) == b1 && rob_circle(v) == b2);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
