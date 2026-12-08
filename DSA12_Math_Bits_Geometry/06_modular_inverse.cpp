/**
 * @file 06_modular_inverse.cpp
 * @brief Thuật toán 12.6 - Nghịch đảo modulo: Fermat nhỏ, Euclid mở rộng, và nghịch đảo của 1..N trong O(N).
 *
 * Đề bài    : Tìm x với a * x ≡ 1 (mod m). Cần để "chia" trong số học modulo: (a / b) mod m = a * inv(b) mod m.
 * Ý tưởng   : - Tồn tại <=> gcd(a, m) = 1.
 *             - m nguyên tố: inv(a) = a^(m-2) mod m (định lý Fermat nhỏ: a^(m-1) ≡ 1).
 *             - m bất kỳ: Euclid mở rộng giải a x + m y = 1.
 *             - Mọi inv(1..N) mod p nguyên tố: inv[i] = -(p / i) * inv[p % i] mod p (suy từ p = (p/i) i + p % i).
 * Bẫy       : (a / b) % m KHÔNG bằng ((a % m) / (b % m)) % m. Chia trong modulo phải dùng nghịch đảo.
 * Độ phức tạp: O(log m) mỗi lần | O(N) cho cả bảng
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_modular_inverse.cpp -o modular_inverse
 */

#include <cassert>
#include <iostream>
#include <vector>

long long power_mod(long long a, long long b, long long m) {
    long long r = 1 % m;
    a %= m;
    for (; b; b >>= 1, a = a * a % m) if (b & 1) r = r * a % m;
    return r;
}

long long inv_fermat(long long a, long long p) { return power_mod(a, p - 2, p); } // p nguyên tố, p không chia hết a

long long inv_ext(long long a, long long m) { // -1 nếu không tồn tại
    long long old_r = a % m, r = m, old_s = 1, s = 0;
    if (old_r < 0) old_r += m;
    while (r) { // Euclid mở rộng bản lặp, chỉ theo dõi hệ số của a
        long long q = old_r / r, t = old_r - q * r;
        old_r = r; r = t;
        t = old_s - q * s; old_s = s; s = t;
    }
    if (old_r != 1) return -1;
    return (old_s % m + m) % m;
}

std::vector<long long> inverses_upto(int n, long long p) {
    std::vector<long long> inv(n + 1, 0);
    inv[1] = 1;
    for (int i = 2; i <= n; ++i) inv[i] = (p - (p / i) * inv[p % i] % p) % p;
    return inv;
}

int main() {
    const long long P = 1000000007LL;
    std::cout << "inv(3) mod 11 = " << inv_ext(3, 11) << " (vi 3 * 4 = 12 = 1 mod 11), inv(2) mod 10^9+7 = " << inv_fermat(2, P) << '\n';
    assert(inv_ext(3, 11) == 4 && inv_ext(4, 8) == -1 && inv_ext(7, 26) == 15);
    assert(inv_fermat(2, P) == 500000004);
    // (10 / 4) mod 7 phải tính bằng nghịch đảo: 10 * inv(4) mod 7 = 3 * 2 = 6 (kiểm tra: 6 * 4 = 24 = 3 = 10 mod 7)
    assert(10 % 7 * inv_ext(4, 7) % 7 == 6);
    auto inv = inverses_upto(1000000, P);
    for (int i = 1; i <= 1000000; i += 997) assert(inv[i] == inv_fermat(i, P) && i * inv[i] % P == 1);
    for (long long m = 2; m <= 200; ++m)
        for (long long a = 0; a < m; ++a) {
            long long x = inv_ext(a, m);
            bool exists = false;
            for (long long y = 0; y < m && !exists; ++y) exists = a * y % m == 1 % m;
            assert((x != -1) == exists && (x == -1 || a * x % m == 1 % m));
        }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
