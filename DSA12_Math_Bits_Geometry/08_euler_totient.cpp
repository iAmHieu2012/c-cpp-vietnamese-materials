/**
 * @file 08_euler_totient.cpp
 * @brief Thuật toán 12.8 - Hàm phi Euler φ(n): số nguyên trong [1, n] nguyên tố cùng nhau với n; bản một số và bản sàng.
 *
 * Đề bài    : (a) φ(n) với n tới 10^12. (b) φ(1..N) cho N = 10^6.
 * Ý tưởng   : φ(n) = n * Π (1 - 1/p) với mọi thừa số nguyên tố p của n. Tính bằng số nguyên: n -= n / p.
 *             (b) Sàng: phi[i] = i; với mỗi p nguyên tố, mọi bội m của p: phi[m] -= phi[m] / p.
 *             Ứng dụng: định lý Euler a^φ(m) ≡ 1 (mod m) khi gcd(a, m) = 1 -> rút gọn số mũ lớn;
 *             đếm phân số tối giản; khóa RSA (φ(pq) = (p-1)(q-1)).
 * Độ phức tạp: (a) O(sqrt n) | (b) O(N log log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_euler_totient.cpp -o euler_totient
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

long long phi(long long n) {
    long long r = n;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p) continue;
        while (n % p == 0) n /= p;
        r -= r / p;
    }
    if (n > 1) r -= r / n;
    return r;
}

std::vector<int> phi_sieve(int n) {
    std::vector<int> ph(n + 1);
    std::iota(ph.begin(), ph.end(), 0);
    for (int p = 2; p <= n; ++p)
        if (ph[p] == p) // p chưa bị giảm -> p nguyên tố
            for (int m = p; m <= n; m += p) ph[m] -= ph[m] / p;
    return ph;
}

long long power_mod(long long a, long long b, long long m) {
    long long r = 1 % m;
    a %= m;
    for (; b; b >>= 1, a = a * a % m) if (b & 1) r = r * a % m;
    return r;
}

int main() {
    std::cout << "phi(36) = " << phi(36) << ", phi(10^12) = " << phi(1000000000000LL) << '\n';
    assert(phi(36) == 12 && phi(1) == 1 && phi(97) == 96 && phi(1000000000000LL) == 400000000000LL);
    auto ph = phi_sieve(100000);
    for (int n = 1; n <= 100000; n += 37) assert(ph[n] == phi(n));
    for (int n = 1; n <= 300; ++n) {
        int c = 0;
        for (int k = 1; k <= n; ++k) c += std::gcd(k, n) == 1;
        assert(ph[n] == c);
    }
    // Số phân số tối giản a/b với 0 < a < b <= 8 là Σ phi(2..8) = 21 (Project Euler 72)
    long long cnt = 0;
    for (int b = 2; b <= 8; ++b) cnt += ph[b];
    assert(cnt == 21);
    // Định lý Euler: a^phi(m) = 1 mod m
    for (long long m = 2; m <= 300; ++m)
        for (long long a = 1; a < m; ++a)
            if (std::gcd(a, m) == 1) assert(power_mod(a, phi(m), m) == 1);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
