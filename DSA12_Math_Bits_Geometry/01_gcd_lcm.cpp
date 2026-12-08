/**
 * @file 01_gcd_lcm.cpp
 * @brief Thuật toán 12.1 - Ước chung lớn nhất (Euclid đệ quy, lặp, nhị phân Stein) và bội chung nhỏ nhất.
 *
 * Đề bài    : gcd(a, b), lcm(a, b), gcd/lcm của cả một mảng.
 * Ý tưởng   : Euclid: gcd(a, b) = gcd(b, a mod b), gcd(a, 0) = a. Số bước O(log min(a, b)) (xấu nhất với hai số
 *             Fibonacci liên tiếp - định lý Lamé).
 *             Stein (binary GCD): chỉ dùng dịch bit và trừ, hữu ích khi phép chia đắt (vi điều khiển).
 *             lcm(a, b) = a / gcd(a, b) * b - CHIA TRƯỚC rồi nhân để không tràn số.
 *             C++17 có sẵn std::gcd, std::lcm trong <numeric>.
 * Độ phức tạp: O(log min(a, b))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_gcd_lcm.cpp -o gcd_lcm
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

long long gcd_rec(long long a, long long b) { return b == 0 ? a : gcd_rec(b, a % b); }

long long gcd_iter(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

unsigned long long gcd_binary(unsigned long long a, unsigned long long b) {
    if (a == 0 || b == 0) return a | b;
    int shift = __builtin_ctzll(a | b); // Số mũ của 2 chung
    a >>= __builtin_ctzll(a);
    while (b) {
        b >>= __builtin_ctzll(b);
        if (a > b) std::swap(a, b);
        b -= a; // Hiệu của hai số lẻ là số chẵn
    }
    return a << shift;
}

long long lcm(long long a, long long b) { return a / gcd_iter(a, b) * b; }

long long lcm_of(const std::vector<long long> &v) {
    long long r = 1;
    for (long long x : v) r = lcm(r, x);
    return r;
}

int main() {
    std::cout << "gcd(48, 18) = " << gcd_iter(48, 18) << ", lcm(4, 6) = " << lcm(4, 6)
              << ", lcm(1..20) = " << lcm_of({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20}) << '\n';
    assert(gcd_iter(48, 18) == 6 && gcd_rec(17, 5) == 1 && gcd_iter(0, 7) == 7 && lcm(4, 6) == 12);
    assert(lcm_of({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20}) == 232792560); // Project Euler 5
    assert(lcm(1000000000LL, 999999999LL) == 999999999000000000LL); // a * b trước sẽ vẫn vừa, nhưng chia trước an toàn hơn

    std::mt19937_64 rng(601);
    for (int t = 0; t < 100000; ++t) {
        unsigned long long a = rng() % 1000000000000ULL, b = rng() % 1000000000000ULL;
        long long g = std::gcd(static_cast<long long>(a), static_cast<long long>(b));
        assert(gcd_rec(a, b) == g && gcd_iter(a, b) == g && gcd_binary(a, b) == static_cast<unsigned long long>(g));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
