/**
 * @file 16_submask_enumeration.cpp
 * @brief Thuật toán 12.16 - Duyệt mọi tập con bằng bitmask, duyệt mọi tập con CỦA một mask, và tổng O(3^n).
 *
 * Đề bài    : (a) Duyệt 2^n tập con của n phần tử. (b) Duyệt mọi tập con s của một mask cho trước.
 *             (c) Duyệt mọi cặp (mask, s ⊆ mask) - dùng trong DP chia tập thành các nhóm.
 *             (d) Gosper's Hack: duyệt mọi mask có ĐÚNG k bit 1 theo thứ tự tăng dần.
 * Ý tưởng   : (b) for (s = mask; s; s = (s - 1) & mask): trừ 1 rồi AND giữ lại đúng các bit trong mask
 *                 -> đi qua mọi tập con theo thứ tự giảm dần (nhớ xử lý riêng s = 0).
 *             (c) Mỗi phần tử có 3 trạng thái (không thuộc mask / thuộc mask nhưng không thuộc s / thuộc s)
 *                 -> tổng số cặp là 3^n, không phải 4^n.
 *             (d) c = x & -x, r = x + c, x_next = (((r ^ x) >> 2) / c) | r.
 * Độ phức tạp: (a) O(2^n) | (b) O(2^popcount) | (c) O(3^n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_submask_enumeration.cpp -o submask_enumeration
 */

#include <cassert>
#include <iostream>
#include <vector>

std::vector<unsigned> submasks(unsigned mask) {
    std::vector<unsigned> out;
    for (unsigned s = mask;; s = (s - 1) & mask) {
        out.push_back(s);
        if (s == 0) break;
    }
    return out;
}

std::vector<unsigned> masks_with_k_bits(int n, int k) { // Gosper's Hack
    std::vector<unsigned> out;
    if (k == 0) return {0};
    for (unsigned x = (1u << k) - 1; x < (1u << n);) {
        out.push_back(x);
        unsigned c = x & (~x + 1), r = x + c;
        x = (((r ^ x) >> 2) / c) | r;
    }
    return out;
}

int main() {
    auto s = submasks(0b1011);
    std::cout << "Tap con cua 1011:";
    for (unsigned x : s) std::cout << ' ' << ((x >> 3) & 1) << ((x >> 2) & 1) << ((x >> 1) & 1) << (x & 1);
    std::cout << '\n';
    assert(s.size() == 8);

    for (int n = 0; n <= 12; ++n) {
        long long pairs = 0, pow3 = 1;
        for (int i = 0; i < n; ++i) pow3 *= 3;
        for (unsigned mask = 0; mask < (1u << n); ++mask) {
            auto sub = submasks(mask);
            assert(sub.size() == (1u << __builtin_popcount(mask)));
            for (unsigned x : sub) assert((x & ~mask) == 0);
            pairs += static_cast<long long>(sub.size());
        }
        assert(pairs == pow3);
        for (int k = 0; k <= n; ++k) {
            auto m = masks_with_k_bits(n, k);
            std::vector<unsigned> brute;
            for (unsigned x = 0; x < (1u << n); ++x) if (__builtin_popcount(x) == k) brute.push_back(x);
            assert(m == brute);
        }
    }
    std::cout << "Tong so cap (mask, tap con) = 3^n da kiem chung\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
