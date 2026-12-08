/**
 * @file 09_chinese_remainder.cpp
 * @brief Thuật toán 12.9 - Định lý số dư Trung Hoa (CRT), kể cả khi các modulo KHÔNG nguyên tố cùng nhau.
 *
 * Đề bài    : Tìm x nhỏ nhất không âm với x ≡ a_i (mod m_i) cho mọi i. Bài toán cổ (Tôn Tử, thế kỷ 3):
 *             "Số chia 3 dư 2, chia 5 dư 3, chia 7 dư 2" -> 23.
 * Ý tưởng   : Gộp lần lượt hai phương trình: x ≡ a1 (mod m1), x ≡ a2 (mod m2).
 *             Viết x = a1 + m1 t, cần m1 t ≡ a2 - a1 (mod m2). Gọi g = gcd(m1, m2):
 *             vô nghiệm nếu g không chia hết a2 - a1; ngược lại t = ((a2 - a1)/g) * inv(m1/g, m2/g) mod (m2/g).
 *             Kết quả: x ≡ a1 + m1 t (mod lcm(m1, m2)). Dùng __int128 tránh tràn khi nhân.
 * Độ phức tạp: O(k log M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_chinese_remainder.cpp -o chinese_remainder
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

static long long ext_gcd(long long a, long long b, long long &x, long long &y) {
    if (!b) { x = 1; y = 0; return a; }
    long long x1, y1, g = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Trả về (x, M) với nghiệm x mod M, hoặc nullopt nếu vô nghiệm
std::optional<std::pair<long long, long long>> crt(const std::vector<std::pair<long long, long long>> &eqs) {
    long long a = 0, m = 1;
    for (auto [ai, mi] : eqs) {
        ai %= mi;
        if (ai < 0) ai += mi;
        long long p, q;
        long long g = ext_gcd(m, mi, p, q);
        if ((ai - a) % g != 0) return std::nullopt;
        long long mod = mi / g;
        __int128 t = static_cast<__int128>((ai - a) / g) * p % mod; // p = inv(m/g) mod (mi/g)
        if (t < 0) t += mod;
        long long new_m = m / g * mi;
        a = static_cast<long long>((a + static_cast<__int128>(m) * t) % new_m);
        m = new_m;
    }
    return std::make_pair(a, m);
}

int main() {
    auto r = crt({{2, 3}, {3, 5}, {2, 7}});
    std::cout << "Chia 3 du 2, chia 5 du 3, chia 7 du 2: x = " << r->first << " (mod " << r->second << ")\n";
    assert(r && r->first == 23 && r->second == 105);
    auto r2 = crt({{2, 4}, {4, 6}}); // Modulo không nguyên tố cùng nhau, vẫn có nghiệm
    assert(r2 && r2->first == 10 && r2->second == 12);
    assert(!crt({{1, 4}, {2, 6}})); // Vô nghiệm: x lẻ và x chẵn

    for (long long m1 = 1; m1 <= 12; ++m1)
        for (long long m2 = 1; m2 <= 12; ++m2)
            for (long long a1 = 0; a1 < m1; ++a1)
                for (long long a2 = 0; a2 < m2; ++a2) {
                    long long L = std::lcm(m1, m2), brute = -1;
                    for (long long x = 0; x < L && brute < 0; ++x) if (x % m1 == a1 && x % m2 == a2) brute = x;
                    auto got = crt({{a1, m1}, {a2, m2}});
                    assert((brute < 0) == !got && (!got || (got->first == brute && got->second == L)));
                }
    auto big = crt({{1, 1000000007LL}, {2, 998244353LL}});
    assert(big && big->first % 1000000007LL == 1 && big->first % 998244353LL == 2);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
