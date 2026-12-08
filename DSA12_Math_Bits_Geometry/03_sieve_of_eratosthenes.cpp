/**
 * @file 03_sieve_of_eratosthenes.cpp
 * @brief Thuật toán 12.3 - Sàng Eratosthenes, sàng tuyến tính (Euler) và sàng phân đoạn cho khoảng [L, R] lớn.
 *
 * Đề bài    : (a) Mọi số nguyên tố <= N (N = 10^7). (b) Mọi số nguyên tố trong [L, R] với R tới 10^12, R - L <= 10^6.
 * Ý tưởng   : (a) Eratosthenes: với mỗi p nguyên tố, gạch bội của p bắt đầu từ p * p (bội nhỏ hơn đã bị gạch bởi
 *                 thừa số nhỏ hơn). O(N log log N).
 *                 Sàng tuyến tính: mỗi hợp số bị gạch ĐÚNG MỘT LẦN bởi thừa số nguyên tố nhỏ nhất của nó. O(N).
 *             (b) Sàng phân đoạn: chỉ cần các số nguyên tố <= sqrt(R), dùng chúng gạch trên mảng dài R - L + 1.
 * Độ phức tạp: O(N log log N) | O(N) | O((R - L) log log R + sqrt R)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 03_sieve_of_eratosthenes.cpp -o sieve
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

std::vector<int> sieve(int n) {
    std::vector<bool> composite(n + 1, false);
    std::vector<int> primes;
    for (long long p = 2; p <= n; ++p) {
        if (composite[p]) continue;
        primes.push_back(static_cast<int>(p));
        for (long long m = p * p; m <= n; m += p) composite[m] = true;
    }
    return primes;
}

std::vector<int> linear_sieve(int n) {
    std::vector<int> lp(n + 1, 0), primes; // lp[x] = thừa số nguyên tố nhỏ nhất
    for (int i = 2; i <= n; ++i) {
        if (lp[i] == 0) { lp[i] = i; primes.push_back(i); }
        for (int p : primes) {
            if (p > lp[i] || 1LL * i * p > n) break;
            lp[i * p] = p;
        }
    }
    return primes;
}

std::vector<long long> segmented_sieve(long long L, long long R) {
    long long lim = 1;
    while ((lim + 1) * (lim + 1) <= R) ++lim;
    std::vector<int> small = sieve(static_cast<int>(lim));
    std::vector<bool> composite(R - L + 1, false);
    for (long long p : small)
        for (long long m = std::max(p * p, (L + p - 1) / p * p); m <= R; m += p) composite[m - L] = true;
    std::vector<long long> res;
    for (long long x = std::max(L, 2LL); x <= R; ++x) if (!composite[x - L]) res.push_back(x);
    return res;
}

int main() {
    auto p = sieve(10000000);
    std::cout << "So nguyen to <= 10^7: " << p.size() << '\n';
    assert(p.size() == 664579 && linear_sieve(10000000) == p);
    assert(sieve(30) == std::vector<int>({2, 3, 5, 7, 11, 13, 17, 19, 23, 29}));

    auto seg = segmented_sieve(1000000000000LL, 1000000000000LL + 1000);
    std::cout << "So nguyen to trong [10^12, 10^12 + 1000]: " << seg.size() << ", nho nhat " << seg.front() << '\n';
    assert(seg.front() == 1000000000039LL);
    auto small_seg = segmented_sieve(1, 10000);
    assert(std::vector<long long>(p.begin(), p.begin() + small_seg.size()) == small_seg && small_seg.size() == 1229);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
