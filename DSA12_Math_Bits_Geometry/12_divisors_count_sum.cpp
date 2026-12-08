/**
 * @file 12_divisors_count_sum.cpp
 * @brief Thuật toán 12.12 - Liệt kê ước O(sqrt n), số ước và tổng ước từ phân tích thừa số, sàng số ước cho 1..N.
 *
 * Đề bài    : (a) Liệt kê mọi ước của n. (b) Số ước d(n) và tổng ước σ(n). (c) d(i) cho mọi i <= N.
 * Ý tưởng   : (a) Ước đi theo cặp (d, n/d) với d <= sqrt(n) -> chỉ cần duyệt tới sqrt(n).
 *             (b) n = Π p^e -> d(n) = Π (e + 1), σ(n) = Π (p^(e+1) - 1) / (p - 1).
 *             (c) Sàng kiểu "điều hòa": với mỗi d, cộng 1 vào mọi bội của d. Tổng N/1 + N/2 + ... = O(N log N).
 *             Ứng dụng: số hoàn hảo (σ(n) = 2n), số tam giác có hơn 500 ước (Project Euler 12).
 * Độ phức tạp: (a), (b) O(sqrt n) | (c) O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_divisors_count_sum.cpp -o divisors
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

std::vector<long long> divisors(long long n) {
    std::vector<long long> small, large;
    for (long long d = 1; d * d <= n; ++d)
        if (n % d == 0) {
            small.push_back(d);
            if (d != n / d) large.push_back(n / d);
        }
    small.insert(small.end(), large.rbegin(), large.rend());
    return small;
}

void count_and_sum(long long n, long long &count, long long &sum) {
    count = 1;
    sum = 1;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p) continue;
        int e = 0;
        long long pk = 1, s = 1;
        while (n % p == 0) { n /= p; ++e; pk *= p; s += pk; } // s = 1 + p + ... + p^e
        count *= e + 1;
        sum *= s;
    }
    if (n > 1) { count *= 2; sum *= 1 + n; }
}

std::vector<int> divisor_count_sieve(int N) {
    std::vector<int> d(N + 1, 0);
    for (int i = 1; i <= N; ++i)
        for (int m = i; m <= N; m += i) ++d[m];
    return d;
}

int main() {
    auto d = divisors(36);
    std::cout << "Uoc cua 36:";
    for (long long x : d) std::cout << ' ' << x;
    long long c, s;
    count_and_sum(36, c, s);
    std::cout << " | d(36) = " << c << ", sigma(36) = " << s << '\n';
    assert(d == std::vector<long long>({1, 2, 3, 4, 6, 9, 12, 18, 36}) && c == 9 && s == 91);

    // Số hoàn hảo: sigma(n) = 2n
    std::vector<long long> perfect;
    for (long long n = 2; n <= 10000; ++n) { count_and_sum(n, c, s); if (s == 2 * n) perfect.push_back(n); }
    assert(perfect == std::vector<long long>({6, 28, 496, 8128}));

    auto sieve = divisor_count_sieve(100000);
    for (int n = 1; n <= 100000; n += 13) {
        auto dv = divisors(n);
        long long sum = 0;
        for (long long x : dv) sum += x;
        count_and_sum(n, c, s);
        assert(sieve[n] == static_cast<int>(dv.size()) && c == static_cast<long long>(dv.size()) && s == sum);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
