/**
 * @file 07_ncr_mod_p.cpp
 * @brief Thuật toán 12.7 - Tổ hợp C(n, k) mod p: tam giác Pascal, giai thừa + nghịch đảo, và định lý Lucas.
 *
 * Đề bài    : Tính C(n, k) mod p trong ba bối cảnh:
 *             (a) n <= 1000, p bất kỳ -> tam giác Pascal C(n, k) = C(n-1, k-1) + C(n-1, k). O(n^2).
 *             (b) n <= 10^6, p nguyên tố lớn (1e9+7), nhiều truy vấn -> fact[n] * inv_fact[k] * inv_fact[n-k]. O(1)/truy vấn.
 *             (c) n tới 10^18, p nguyên tố NHỎ (ví dụ 13) -> định lý Lucas: C(n, k) ≡ Π C(n_i, k_i) mod p
 *                 với n_i, k_i là các chữ số trong cơ số p.
 * Bẫy       : Cách (b) sai khi n >= p (fact[n] ≡ 0 mod p) -> phải dùng Lucas.
 * Độ phức tạp: (a) O(n^2) | (b) O(N) tiền xử lý, O(1) truy vấn | (c) O(p + log_p n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_ncr_mod_p.cpp -o ncr_mod_p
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

class Binomial { // p nguyên tố, n < p
public:
    Binomial(int n, long long p) : p_(p), fact_(n + 1), inv_fact_(n + 1) {
        fact_[0] = 1;
        for (int i = 1; i <= n; ++i) fact_[i] = fact_[i - 1] * i % p;
        inv_fact_[n] = power_mod(fact_[n], p - 2, p);
        for (int i = n; i > 0; --i) inv_fact_[i - 1] = inv_fact_[i] * i % p; // Một lần nghịch đảo duy nhất
    }
    long long C(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        return fact_[n] * inv_fact_[k] % p_ * inv_fact_[n - k] % p_;
    }

private:
    long long p_;
    std::vector<long long> fact_, inv_fact_;
};

long long lucas(long long n, long long k, long long p, const Binomial &small) {
    long long r = 1;
    while (n || k) {
        r = r * small.C(n % p, k % p) % p;
        if (!r) return 0;
        n /= p;
        k /= p;
    }
    return r;
}

int main() {
    const long long P = 1000000007LL;
    Binomial big(1000000, P);
    std::cout << "C(10^6, 5*10^5) mod (10^9+7) = " << big.C(1000000, 500000) << '\n';
    assert(big.C(5, 2) == 10 && big.C(10, 0) == 1 && big.C(3, 5) == 0);

    std::vector<std::vector<long long>> pascal(201, std::vector<long long>(201, 0));
    for (int n = 0; n <= 200; ++n) {
        pascal[n][0] = 1;
        for (int k = 1; k <= n; ++k) pascal[n][k] = (pascal[n - 1][k - 1] + pascal[n - 1][k]) % P;
    }
    for (int n = 0; n <= 200; ++n) for (int k = 0; k <= n; ++k) assert(big.C(n, k) == pascal[n][k]);

    const long long p = 13;
    Binomial small(p - 1, p);
    std::vector<std::vector<long long>> pas13(301, std::vector<long long>(301, 0));
    for (int n = 0; n <= 300; ++n) {
        pas13[n][0] = 1;
        for (int k = 1; k <= n; ++k) pas13[n][k] = (pas13[n - 1][k - 1] + pas13[n - 1][k]) % p;
    }
    for (int n = 0; n <= 300; ++n) for (int k = 0; k <= n; ++k) assert(lucas(n, k, p, small) == pas13[n][k]);
    std::cout << "C(10^18, 10^9) mod 13 = " << lucas(1000000000000000000LL, 1000000000LL, p, small) << " (Lucas)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
