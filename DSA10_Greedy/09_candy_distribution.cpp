/**
 * @file 09_candy_distribution.cpp
 * @brief Thuật toán 10.9 - Chia kẹo (Candy): mỗi bé >= 1 kẹo, bé điểm cao hơn bạn KỀ BÊN phải nhiều kẹo hơn. Ít kẹo nhất?
 *
 * Đề bài    : ratings = [1, 0, 2] -> chia [2, 1, 2] = 5 kẹo.
 * Ý tưởng   : Hai lượt tham lam, mỗi lượt xử lý một phía:
 *             - Trái -> phải: nếu rating[i] > rating[i-1] thì candy[i] = candy[i-1] + 1 (thỏa ràng buộc với bên trái).
 *             - Phải -> trái: nếu rating[i] > rating[i+1] thì candy[i] = max(candy[i], candy[i+1] + 1).
 *             Lấy max giữ được ràng buộc đã thỏa ở lượt 1. Mỗi ô nhận giá trị nhỏ nhất thỏa cả hai phía -> tối ưu.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_candy_distribution.cpp -o candy_distribution
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

long long min_candies(const std::vector<int> &r) {
    const int n = static_cast<int>(r.size());
    std::vector<int> c(n, 1);
    for (int i = 1; i < n; ++i) if (r[i] > r[i - 1]) c[i] = c[i - 1] + 1;
    for (int i = n - 2; i >= 0; --i) if (r[i] > r[i + 1]) c[i] = std::max(c[i], c[i + 1] + 1);
    return std::accumulate(c.begin(), c.end(), 0LL);
}

// Vét cạn: thử mọi cách chia với mỗi bé 1..n kẹo
static long long brute(const std::vector<int> &r) {
    const int n = static_cast<int>(r.size());
    std::vector<int> c(n, 1);
    long long best = -1;
    while (true) {
        bool ok = true;
        for (int i = 0; i + 1 < n && ok; ++i) {
            if (r[i] > r[i + 1] && c[i] <= c[i + 1]) ok = false;
            if (r[i] < r[i + 1] && c[i] >= c[i + 1]) ok = false;
        }
        if (ok) { long long s = std::accumulate(c.begin(), c.end(), 0LL); if (best < 0 || s < best) best = s; }
        int i = 0;
        while (i < n && ++c[i] > n) c[i++] = 1;
        if (i == n) break;
    }
    return best;
}

int main() {
    std::cout << "[1, 0, 2] -> " << min_candies({1, 0, 2}) << " keo, [1, 2, 2] -> " << min_candies({1, 2, 2}) << " keo\n";
    assert(min_candies({1, 0, 2}) == 5 && min_candies({1, 2, 2}) == 4 && min_candies({1, 3, 4, 5, 2}) == 11);
    for (const std::vector<int> &r : std::vector<std::vector<int>>{{3, 1, 2}, {1, 2, 3, 2, 1}, {2, 2, 1, 3}, {5, 4, 3, 2}, {1}})
        assert(min_candies(r) == brute(r));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
