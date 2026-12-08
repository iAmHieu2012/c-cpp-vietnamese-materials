/**
 * @file 45_longest_bitonic_subsequence.cpp
 * @brief Thuật toán 9.45 - Dãy con "lên rồi xuống" dài nhất (Bitonic) và số người ít nhất phải rời hàng để thành hình núi.
 *
 * Đề bài    : Dãy con tăng ngặt rồi giảm ngặt dài nhất (một trong hai phần có thể rỗng).
 *             Biến thể "Mountain Array": xóa ít nhất bao nhiêu phần tử để dãy còn lại tăng rồi giảm (cả hai phần khác rỗng)?
 * Ý tưởng   : inc[i] = LIS kết thúc tại i (từ trái), dec[i] = LIS kết thúc tại i khi duyệt từ PHẢI (tức dãy giảm bắt đầu tại i).
 *             Đỉnh tại i: độ dài = inc[i] + dec[i] - 1 (i được đếm hai lần).
 *             Mountain: chỉ xét đỉnh có inc[i] > 1 và dec[i] > 1.
 * Độ phức tạp: O(N^2) (O(N log N) nếu tính inc/dec bằng patience sorting)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 45_longest_bitonic_subsequence.cpp -o bitonic
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

void inc_dec(const std::vector<int> &a, std::vector<int> &inc, std::vector<int> &dec) {
    const int n = static_cast<int>(a.size());
    inc.assign(n, 1);
    dec.assign(n, 1);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < i; ++j) if (a[j] < a[i]) inc[i] = std::max(inc[i], inc[j] + 1);
    for (int i = n - 1; i >= 0; --i)
        for (int j = n - 1; j > i; --j) if (a[j] < a[i]) dec[i] = std::max(dec[i], dec[j] + 1);
}

int longest_bitonic(const std::vector<int> &a) {
    std::vector<int> inc, dec;
    inc_dec(a, inc, dec);
    int best = 0;
    for (size_t i = 0; i < a.size(); ++i) best = std::max(best, inc[i] + dec[i] - 1);
    return best;
}

int min_removals_to_mountain(const std::vector<int> &a) { // -1 nếu không thể
    std::vector<int> inc, dec;
    inc_dec(a, inc, dec);
    int best = 0;
    for (size_t i = 0; i < a.size(); ++i)
        if (inc[i] > 1 && dec[i] > 1) best = std::max(best, inc[i] + dec[i] - 1);
    return best == 0 ? -1 : static_cast<int>(a.size()) - best;
}

int main() {
    std::vector<int> a = {1, 11, 2, 10, 4, 5, 2, 1};
    std::cout << "Bitonic dai nhat = " << longest_bitonic(a) << " (1 2 10 4 2 1), xoa it nhat de thanh nui: "
              << min_removals_to_mountain({2, 1, 1, 5, 6, 2, 3, 1}) << '\n';
    assert(longest_bitonic(a) == 6 && min_removals_to_mountain({2, 1, 1, 5, 6, 2, 3, 1}) == 3);
    assert(min_removals_to_mountain({1, 2, 3}) == -1);

    std::mt19937 rng(345);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 12);
        std::vector<int> v(n);
        for (int &x : v) x = static_cast<int>(rng() % 8);
        int best = 0;
        for (int mask = 1; mask < (1 << n); ++mask) {
            std::vector<int> s;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) s.push_back(v[i]);
            size_t k = 0;
            while (k + 1 < s.size() && s[k] < s[k + 1]) ++k;
            while (k + 1 < s.size() && s[k] > s[k + 1]) ++k;
            if (k + 1 == s.size()) best = std::max(best, static_cast<int>(s.size()));
        }
        assert(longest_bitonic(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
