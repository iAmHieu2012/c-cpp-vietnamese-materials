/**
 * @file 11_miller_rabin.cpp
 * @brief Thuật toán 12.11 - Kiểm tra nguyên tố Miller-Rabin (tất định cho 64 bit) và phân tích Pollard's Rho.
 *
 * Đề bài    : (a) n tới 1.8 * 10^19 có nguyên tố không? Thử chia tới sqrt(n) cần ~10^9 phép -> quá chậm.
 *             (b) Phân tích thừa số nguyên tố số 64 bit.
 * Ý tưởng   : (a) Viết n - 1 = d * 2^s (d lẻ). Với cơ số a, n là "nguyên tố có thể" nếu a^d ≡ 1 hoặc
 *                 a^(d*2^r) ≡ -1 (mod n) với r nào đó < s. Hợp số qua được phép thử với rất ít cơ số.
 *                 Với 12 cơ số nguyên tố đầu tiên {2, 3, ..., 37}, kết quả ĐÚNG TUYỆT ĐỐI cho mọi n < 3.3 * 10^24.
 *             (b) Pollard's Rho: dãy x -> x^2 + c (mod n) rơi vào chu trình mod p (p là ước) sau ~sqrt(p) bước;
 *                 phát hiện bằng Floyd và gcd(|x - y|, n). Kết hợp đệ quy với Miller-Rabin.
 * Độ phức tạp: (a) O(k log^3 n) | (b) kỳ vọng O(n^(1/4))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 11_miller_rabin.cpp -o miller_rabin
 */

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using u64 = std::uint64_t;
using u128 = unsigned __int128;

static u64 mul_mod(u64 a, u64 b, u64 m) { return static_cast<u64>(static_cast<u128>(a) * b % m); }
static u64 power_mod(u64 a, u64 e, u64 m) {
    u64 r = 1;
    a %= m;
    for (; e; e >>= 1, a = mul_mod(a, a, m)) if (e & 1) r = mul_mod(r, a, m);
    return r;
}

bool is_prime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (u64 a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        u64 x = power_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s && composite; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) composite = false;
        }
        if (composite) return false; // a là "nhân chứng" chứng minh n là hợp số
    }
    return true;
}

static u64 pollard_rho(u64 n, std::mt19937_64 &rng) {
    if (n % 2 == 0) return 2;
    while (true) {
        u64 c = rng() % (n - 1) + 1, x = rng() % n, y = x, d = 1;
        auto f = [&](u64 v) { return (mul_mod(v, v, n) + c) % n; };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            d = std::gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d; // d == n: thất bại, thử hằng số c khác
    }
}

void factorize(u64 n, std::vector<u64> &out, std::mt19937_64 &rng) {
    if (n == 1) return;
    if (is_prime(n)) { out.push_back(n); return; }
    u64 d = pollard_rho(n, rng);
    factorize(d, out, rng);
    factorize(n / d, out, rng);
}

int main() {
    std::cout << "2^61 - 1 nguyen to? " << is_prime((1ULL << 61) - 1) << " | 3215031751 (so gia nguyen to manh) nguyen to? "
              << is_prime(3215031751ULL) << '\n';
    assert(is_prime((1ULL << 61) - 1) && is_prime(18446744073709551557ULL)); // Số nguyên tố 64 bit lớn nhất
    assert(!is_prime(3215031751ULL) && !is_prime(561) && !is_prime(1ULL << 63)); // 561 là số Carmichael

    std::vector<bool> composite(1000001, false);
    for (u64 p = 2; p * p <= 1000000; ++p)
        if (!composite[p]) for (u64 m = p * p; m <= 1000000; m += p) composite[m] = true;
    for (u64 n = 0; n <= 1000000; ++n) assert(is_prime(n) == (n >= 2 && !composite[n]));

    std::mt19937_64 rng(611);
    u64 n = 999999000001ULL * 1000003ULL; // Tích hai số nguyên tố ~ 10^18
    std::vector<u64> f;
    factorize(n, f, rng);
    std::sort(f.begin(), f.end());
    std::cout << n << " = " << f[0] << " * " << f[1] << '\n';
    assert(f.size() == 2 && f[0] * f[1] == n);
    for (int t = 0; t < 200; ++t) {
        u64 x = rng() % 1000000000000000000ULL + 2;
        std::vector<u64> g;
        factorize(x, g, rng);
        u64 prod = 1;
        for (u64 p : g) { assert(is_prime(p)); prod *= p; }
        assert(prod == x);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
