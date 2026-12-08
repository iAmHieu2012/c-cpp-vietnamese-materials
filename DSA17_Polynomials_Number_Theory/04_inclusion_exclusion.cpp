/**
 * @file 04_inclusion_exclusion.cpp
 * @brief Thuật toán 17.4 - Nguyên lý bao hàm - loại trừ: đếm số chia hết cho ít nhất một số, số hoán vị không điểm bất động.
 *
 * Đề bài    : (a) Có bao nhiêu số trong [1, N] (N tới 10^18) chia hết cho ÍT NHẤT MỘT số trong tập {p1, ..., pk}?
 *             (b) Số "xáo trộn" (derangement) D(n): hoán vị không phần tử nào ở đúng chỗ (n người lấy nhầm mũ).
 *             (c) Đếm số nghiệm nguyên x1 + ... + xk = S với 0 <= xi <= ci.
 * Ý tưởng   : |A1 ∪ ... ∪ Ak| = Σ|Ai| - Σ|Ai ∩ Aj| + Σ|Ai ∩ Aj ∩ Al| - ...
 *             Duyệt mọi tập con T khác rỗng (2^k): dấu (-1)^(|T|+1), giá trị floor(N / lcm(T)). Cắt nhánh khi lcm > N.
 *             (b) D(n) = Σ_{i=0..n} (-1)^i C(n, i) (n - i)! = n! Σ (-1)^i / i!   (≈ n!/e).
 *             (c) Đếm nghiệm không giới hạn C(S + k - 1, k - 1), trừ các nghiệm vi phạm xi > ci (đặt xi' = xi - ci - 1).
 * Độ phức tạp: (a) O(2^k) | (b) O(n) | (c) O(2^k * k)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_inclusion_exclusion.cpp -o inclusion_exclusion
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

long long count_divisible_by_any(long long N, const std::vector<long long> &p) {
    const int k = static_cast<int>(p.size());
    long long total = 0;
    for (int mask = 1; mask < (1 << k); ++mask) {
        long long l = 1;
        bool overflow = false;
        for (int i = 0; i < k && !overflow; ++i) {
            if (!(mask >> i & 1)) continue;
            long long g = std::gcd(l, p[i]);
            if (l / g > N / p[i]) overflow = true; // lcm > N: đóng góp 0
            else l = l / g * p[i];
        }
        if (overflow) continue;
        total += (__builtin_popcount(mask) % 2 ? 1 : -1) * (N / l);
    }
    return total;
}

long long derangements(int n) {
    // Dạng truy hồi tương đương: D(n) = (n - 1)(D(n-1) + D(n-2)); ở đây dùng đúng công thức bao hàm - loại trừ
    long long total = 0;
    std::vector<long long> f(n + 1, 1);
    for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i;
    for (int i = 0; i <= n; ++i) {
        long long c = f[n] / (f[i] * f[n - i]);
        total += (i % 2 ? -1 : 1) * c * f[n - i];
    }
    return total;
}

static long long binom(long long n, long long r) {
    if (r < 0 || n < r) return 0;
    long long res = 1;
    for (long long i = 1; i <= r; ++i) res = res * (n - r + i) / i;
    return res;
}

long long bounded_solutions(long long S, const std::vector<long long> &cap) {
    const int k = static_cast<int>(cap.size());
    long long total = 0;
    for (int mask = 0; mask < (1 << k); ++mask) {
        long long s = S;
        for (int i = 0; i < k; ++i) if (mask >> i & 1) s -= cap[i] + 1; // Ép xi >= ci + 1
        if (s < 0) continue;
        total += (__builtin_popcount(mask) % 2 ? -1 : 1) * binom(s + k - 1, k - 1);
    }
    return total;
}

int main() {
    std::cout << "So trong [1, 100] chia het cho 2, 3 hoac 5: " << count_divisible_by_any(100, {2, 3, 5}) << '\n';
    assert(count_divisible_by_any(100, {2, 3, 5}) == 74);
    for (long long N = 1; N <= 500; ++N) {
        std::vector<long long> p = {4, 6, 9, 10};
        long long brute = 0;
        for (long long x = 1; x <= N; ++x) brute += std::any_of(p.begin(), p.end(), [x](long long d) { return x % d == 0; });
        assert(count_divisible_by_any(N, p) == brute);
    }
    assert(count_divisible_by_any(1000000000000000000LL, {1000000007LL, 998244353LL}) > 0);

    const long long D[] = {1, 0, 1, 2, 9, 44, 265, 1854, 14833, 133496};
    for (int n = 0; n < 10; ++n) {
        std::vector<int> perm(n);
        std::iota(perm.begin(), perm.end(), 0);
        long long cnt = 0;
        do {
            bool ok = true;
            for (int i = 0; i < n; ++i) if (perm[i] == i) ok = false;
            cnt += ok;
        } while (std::next_permutation(perm.begin(), perm.end()));
        assert(derangements(n) == D[n] && cnt == D[n]);
    }
    std::cout << "D(10) = " << derangements(10) << " cach xao tron 10 chiec mu\n";

    for (long long S = 0; S <= 15; ++S) {
        std::vector<long long> cap = {3, 5, 2};
        long long brute = 0;
        for (long long a = 0; a <= 3; ++a) for (long long b = 0; b <= 5; ++b) for (long long c = 0; c <= 2; ++c) brute += a + b + c == S;
        assert(bounded_solutions(S, cap) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
