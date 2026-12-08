/**
 * @file 05_mobius_function.cpp
 * @brief Thuật toán 17.5 - Hàm Möbius và nghịch đảo Möbius: đếm cặp nguyên tố cùng nhau, tổng gcd trên lưới.
 *
 * Đề bài    : (a) Có bao nhiêu cặp (x, y) với 1 <= x, y <= N và gcd(x, y) = 1? (N tới 10^7)
 *             (b) Σ_{x=1..N} Σ_{y=1..N} gcd(x, y).
 * Ý tưởng   : μ(n) = 0 nếu n có thừa số chính phương, ngược lại (-1)^(số thừa số nguyên tố). Tính cho 1..N bằng sàng tuyến tính.
 *             Tính chất cốt lõi: Σ_{d | n} μ(d) = [n == 1]. Do đó
 *             [gcd(x, y) == 1] = Σ_{d | gcd} μ(d) -> đổi thứ tự tổng: (a) = Σ_{d=1..N} μ(d) * floor(N/d)^2.
 *             Đây là bao hàm - loại trừ (bài 4) trên MỌI số nguyên tố cùng lúc, μ chính là dấu +/-.
 *             (b) gcd(x, y) = Σ_{d | gcd} φ(d) -> Σ_d φ(d) floor(N/d)^2.
 * Độ phức tạp: O(N) sàng + O(N) tổng (có thể O(sqrt N) mỗi truy vấn bằng chia khối floor(N/d))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 05_mobius_function.cpp -o mobius
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

void sieve_mu_phi(int n, std::vector<int> &mu, std::vector<int> &phi) {
    mu.assign(n + 1, 0);
    phi.assign(n + 1, 0);
    std::vector<int> primes;
    std::vector<bool> composite(n + 1, false);
    mu[1] = phi[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!composite[i]) { primes.push_back(i); mu[i] = -1; phi[i] = i - 1; }
        for (int p : primes) {
            long long ip = 1LL * i * p;
            if (ip > n) break;
            composite[ip] = true;
            if (i % p == 0) { mu[ip] = 0; phi[ip] = phi[i] * p; break; } // p^2 | ip
            mu[ip] = -mu[i];
            phi[ip] = phi[i] * (p - 1);
        }
    }
}

long long coprime_pairs(int N, const std::vector<int> &mu) {
    long long total = 0;
    for (int d = 1; d <= N; ++d) total += 1LL * mu[d] * (N / d) * (N / d);
    return total;
}

long long gcd_sum(int N, const std::vector<int> &phi) {
    long long total = 0;
    for (int d = 1; d <= N; ++d) total += 1LL * phi[d] * (N / d) * (N / d);
    return total;
}

int main() {
    std::vector<int> mu, phi;
    sieve_mu_phi(10000000, mu, phi);
    std::cout << "mu(1..10):";
    for (int i = 1; i <= 10; ++i) std::cout << ' ' << mu[i];
    std::cout << "\nSo cap nguyen to cung nhau voi N = 10^7: " << coprime_pairs(10000000, mu) << '\n';
    for (int N = 1; N <= 150; ++N) {
        long long c = 0, g = 0;
        for (int x = 1; x <= N; ++x) for (int y = 1; y <= N; ++y) { int d = std::gcd(x, y); c += d == 1; g += d; }
        assert(coprime_pairs(N, mu) == c && gcd_sum(N, phi) == g);
    }
    for (int n = 1; n <= 1000; ++n) { // Σ_{d|n} μ(d) = [n == 1]
        int s = 0;
        for (int d = 1; d <= n; ++d) if (n % d == 0) s += mu[d];
        assert(s == (n == 1));
    }
    // Xác suất hai số ngẫu nhiên nguyên tố cùng nhau -> 6/π^2 ≈ 0.6079
    double ratio = static_cast<double>(coprime_pairs(10000000, mu)) / (1e7 * 1e7);
    assert(ratio > 0.6079 && ratio < 0.6080);
    std::cout << "Ti le ~ " << ratio << " (6/pi^2 = 0.60793)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
