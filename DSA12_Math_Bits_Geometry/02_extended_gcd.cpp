/**
 * @file 02_extended_gcd.cpp
 * @brief Thuật toán 12.2 - Euclid mở rộng: tìm x, y với ax + by = gcd(a, b); giải phương trình Diophantine ax + by = c.
 *
 * Đề bài    : (a) Tìm x, y nguyên thỏa ax + by = gcd(a, b) (đẳng thức Bézout).
 *             (b) Phương trình ax + by = c có nghiệm nguyên không? Tìm một nghiệm và nghiệm tổng quát.
 *             Ví dụ: có tờ 7 nghìn và 11 nghìn, trả đúng 100 nghìn được không?
 * Ý tưởng   : Từ gcd(a, b) = gcd(b, a mod b): nếu b x1 + (a mod b) y1 = g thì với a mod b = a - (a/b) b:
 *             x = y1, y = x1 - (a/b) y1.
 *             (b) Có nghiệm <=> g | c. Nghiệm: x0 = x * c/g, y0 = y * c/g; tổng quát x0 + k b/g, y0 - k a/g.
 * Độ phức tạp: O(log min(a, b))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_extended_gcd.cpp -o extended_gcd
 */

#include <cassert>
#include <iostream>
#include <random>

long long ext_gcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1;
    long long g = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Tìm nghiệm x, y >= 0 của ax + by = c (a, b > 0) với x nhỏ nhất; trả về false nếu không có
bool nonneg_solution(long long a, long long b, long long c, long long &x, long long &y) {
    long long g = ext_gcd(a, b, x, y);
    if (c % g) return false;
    x *= c / g;
    y *= c / g;
    long long step = b / g;
    x = ((x % step) + step) % step; // x nhỏ nhất không âm trong họ nghiệm
    y = (c - a * x) / b;
    return y >= 0;
}

int main() {
    long long x, y;
    long long g = ext_gcd(240, 46, x, y);
    std::cout << "240x + 46y = " << g << " voi x = " << x << ", y = " << y << '\n';
    assert(g == 2 && 240 * x + 46 * y == 2);
    assert(nonneg_solution(7, 11, 100, x, y) && 7 * x + 11 * y == 100);
    std::cout << "100 = 7 * " << x << " + 11 * " << y << '\n';
    assert(!nonneg_solution(6, 10, 7, x, y));  // gcd = 2 không chia hết 7
    assert(!nonneg_solution(5, 7, 23, x, y));  // Số Frobenius của {5, 7} là 23

    std::mt19937 rng(602);
    for (int t = 0; t < 100000; ++t) {
        long long a = 1 + rng() % 1000000, b = 1 + rng() % 1000000;
        long long gg = ext_gcd(a, b, x, y);
        assert(a * x + b * y == gg && a % gg == 0 && b % gg == 0);
    }
    for (long long a = 1; a <= 15; ++a)
        for (long long b = 1; b <= 15; ++b)
            for (long long c = 0; c <= 60; ++c) {
                bool brute = false;
                for (long long i = 0; i * a <= c && !brute; ++i) brute = (c - i * a) % b == 0;
                assert(nonneg_solution(a, b, c, x, y) == brute);
            }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
