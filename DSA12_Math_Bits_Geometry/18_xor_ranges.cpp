/**
 * @file 18_xor_ranges.cpp
 * @brief Thuật toán 12.18 - XOR từ 1 tới n trong O(1) (chu kỳ 4), XOR đoạn [L, R], và truy vấn XOR đoạn trên mảng.
 *
 * Đề bài    : (a) 1 ^ 2 ^ ... ^ n với n tới 10^18. (b) L ^ (L+1) ^ ... ^ R.
 *             (c) Mảng a, nhiều truy vấn a[l] ^ ... ^ a[r].
 * Ý tưởng   : (a) f(n) = 1 ^ ... ^ n có chu kỳ 4 theo n % 4: n, 1, n + 1, 0 (với n % 4 = 0, 1, 2, 3).
 *                 Lý do: 4k ^ (4k+1) ^ (4k+2) ^ (4k+3) = 0 với mọi k.
 *             (b) f(R) ^ f(L - 1) (phần chung triệt tiêu vì x ^ x = 0).
 *             (c) Prefix XOR: px[i] = a[0] ^ ... ^ a[i-1]; truy vấn = px[r+1] ^ px[l]. Giống prefix sum nhưng
 *                 "phép trừ" chính là XOR.
 * Độ phức tạp: O(1) mỗi truy vấn
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_xor_ranges.cpp -o xor_ranges
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

unsigned long long xor_upto(unsigned long long n) {
    switch (n % 4) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}

unsigned long long xor_range(unsigned long long L, unsigned long long R) { return xor_upto(R) ^ (L ? xor_upto(L - 1) : 0); }

class PrefixXor {
public:
    explicit PrefixXor(const std::vector<int> &a) : px_(a.size() + 1, 0) {
        for (size_t i = 0; i < a.size(); ++i) px_[i + 1] = px_[i] ^ a[i];
    }
    int query(size_t l, size_t r) const { return px_[r + 1] ^ px_[l]; }

private:
    std::vector<int> px_;
};

int main() {
    std::cout << "XOR 1..10^18 = " << xor_upto(1000000000000000000ULL) << ", XOR [3, 9] = " << xor_range(3, 9) << '\n';
    unsigned long long acc = 0;
    for (unsigned long long n = 1; n <= 100000; ++n) {
        acc ^= n;
        assert(xor_upto(n) == acc);
    }
    for (unsigned long long L = 0; L <= 200; ++L)
        for (unsigned long long R = L; R <= 200; ++R) {
            unsigned long long x = 0;
            for (unsigned long long k = L; k <= R; ++k) x ^= k;
            assert(xor_range(L, R) == x);
        }
    std::mt19937 rng(618);
    std::vector<int> a(300);
    for (int &v : a) v = static_cast<int>(rng() % 1000000);
    PrefixXor px(a);
    for (int q = 0; q < 2000; ++q) {
        size_t l = rng() % 300, r = rng() % 300;
        if (l > r) std::swap(l, r);
        int x = 0;
        for (size_t i = l; i <= r; ++i) x ^= a[i];
        assert(px.query(l, r) == x);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
