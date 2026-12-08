/**
 * @file 02_ntt.cpp
 * @brief Thuật toán 17.2 - Biến đổi số học (NTT): FFT trên trường modulo 998244353, chính xác tuyệt đối, không sai số.
 *
 * Đề bài    : Nhân hai đa thức với hệ số lấy modulo p = 998244353 (rất phổ biến trong bài đếm tổ hợp).
 * Ý tưởng   : FFT cần "căn bậc n của đơn vị". Trong số học modulo p nguyên tố, nếu n | (p - 1) thì tồn tại phần tử
 *             w có bậc đúng bằng n: w = g^((p-1)/n) với g là căn nguyên thủy của p.
 *             p = 998244353 = 119 * 2^23 + 1, g = 3 -> có căn bậc 2^k của đơn vị với mọi 2^k <= 2^23 (~8 triệu).
 *             Thuật toán giống hệt FFT (bài 1), chỉ thay số phức bằng số nguyên modulo; phép ngược dùng w^-1 và nhân n^-1.
 * Độ phức tạp: O(N log N), kết quả CHÍNH XÁC (không làm tròn)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 02_ntt.cpp -o ntt
 */

#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

constexpr long long MOD = 998244353, G = 3;

long long power_mod(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    for (; e; e >>= 1, a = a * a % MOD) if (e & 1) r = r * a % MOD;
    return r;
}

void ntt(std::vector<long long> &a, bool invert) {
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (size_t len = 2; len <= n; len <<= 1) {
        long long w_len = power_mod(G, (MOD - 1) / static_cast<long long>(len)); // Căn bậc len của đơn vị
        if (invert) w_len = power_mod(w_len, MOD - 2);
        for (size_t i = 0; i < n; i += len) {
            long long w = 1;
            for (size_t j = 0; j < len / 2; ++j) {
                long long u = a[i + j], v = a[i + j + len / 2] * w % MOD;
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                w = w * w_len % MOD;
            }
        }
    }
    if (invert) {
        long long inv_n = power_mod(static_cast<long long>(n), MOD - 2);
        for (auto &x : a) x = x * inv_n % MOD;
    }
}

std::vector<long long> multiply_mod(std::vector<long long> a, std::vector<long long> b) {
    if (a.empty() || b.empty()) return {};
    size_t need = a.size() + b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    a.resize(n);
    b.resize(n);
    ntt(a, false);
    ntt(b, false);
    for (size_t i = 0; i < n; ++i) a[i] = a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(need);
    return a;
}

int main() {
    auto c = multiply_mod({1, 2, 3}, {4, 5});
    assert(c == std::vector<long long>({4, 13, 22, 15}));
    std::mt19937_64 rng(1702);
    for (int t = 0; t < 100; ++t) {
        std::vector<long long> a(1 + rng() % 80), b(1 + rng() % 80);
        for (auto &x : a) x = static_cast<long long>(rng() % MOD);
        for (auto &x : b) x = static_cast<long long>(rng() % MOD);
        std::vector<long long> naive(a.size() + b.size() - 1, 0);
        for (size_t i = 0; i < a.size(); ++i) for (size_t j = 0; j < b.size(); ++j) naive[i + j] = (naive[i + j] + a[i] * b[j]) % MOD;
        assert(multiply_mod(a, b) == naive);
    }
    // Ứng dụng: (1 + x)^n mod p cho hệ số nhị thức C(n, k) bằng lũy thừa đa thức (nhân liên tiếp)
    std::vector<long long> poly = {1};
    for (int i = 0; i < 20; ++i) poly = multiply_mod(poly, {1, 1});
    std::cout << "(1 + x)^20: he so x^10 = " << poly[10] << " (= C(20, 10))\n";
    assert(poly[10] == 184756);
    std::vector<long long> big(1 << 18, 1);
    auto sq = multiply_mod(big, big); // Hệ số giữa = 2^18 (số cặp i + j = 2^18 - 1)
    assert(sq[(1 << 18) - 1] == (1 << 18));
    std::cout << "Nhan hai da thuc 262144 he so: chinh xac tuyet doi\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
