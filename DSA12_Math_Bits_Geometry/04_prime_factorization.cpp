/**
 * @file 04_prime_factorization.cpp
 * @brief Thuật toán 12.4 - Phân tích thừa số nguyên tố: thử chia tới sqrt(n), và mảng SPF để phân tích O(log n).
 *
 * Đề bài    : (a) Phân tích một số n tới 10^12. (b) Phân tích RẤT NHIỀU số <= 10^7.
 * Ý tưởng   : (a) Thử chia cho d = 2, 3, 4, ... khi d * d <= n; chia hết thì chia mãi. Còn lại n > 1 thì n là
 *                 thừa số nguyên tố cuối (chỉ có tối đa một thừa số > sqrt(n)). O(sqrt n).
 *             (b) Sàng ra spf[x] = thừa số nguyên tố NHỎ NHẤT của x. Phân tích: x -> x / spf[x] liên tục.
 *                 Mỗi bước ít nhất chia đôi -> O(log x) mỗi số.
 *             (n lớn hơn, tới 10^18: thuật toán Pollard's Rho kết hợp Miller-Rabin ở bài 11.)
 * Độ phức tạp: (a) O(sqrt n) | (b) tiền xử lý O(N), mỗi số O(log x)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 04_prime_factorization.cpp -o prime_factorization
 */

#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <utility>
#include <vector>

std::vector<std::pair<long long, int>> factorize(long long n) {
    std::vector<std::pair<long long, int>> f;
    for (long long d = 2; d * d <= n; d += (d == 2 ? 1 : 2)) { // 2 rồi chỉ thử số lẻ
        int e = 0;
        while (n % d == 0) { n /= d; ++e; }
        if (e) f.push_back({d, e});
    }
    if (n > 1) f.push_back({n, 1});
    return f;
}

class SPF {
public:
    explicit SPF(int n) : spf_(n + 1, 0) {
        for (int i = 2; i <= n; ++i)
            if (spf_[i] == 0)
                for (long long m = i; m <= n; m += i)
                    if (spf_[m] == 0) spf_[m] = i;
    }
    std::vector<std::pair<long long, int>> factorize(int x) const {
        std::vector<std::pair<long long, int>> f;
        while (x > 1) {
            int p = spf_[x], e = 0;
            while (x % p == 0) { x /= p; ++e; }
            f.push_back({p, e});
        }
        return f;
    }

private:
    std::vector<int> spf_;
};

int main() {
    auto f = factorize(600851475143LL); // Project Euler 3
    std::cout << "600851475143 =";
    for (size_t i = 0; i < f.size(); ++i) std::cout << (i ? " *" : "") << ' ' << f[i].first << (f[i].second > 1 ? "^" + std::to_string(f[i].second) : "");
    std::cout << '\n';
    assert(f.back().first == 6857);
    assert(factorize(360) == (std::vector<std::pair<long long, int>>{{2, 3}, {3, 2}, {5, 1}}));
    assert(factorize(999999999989LL).size() == 1); // Số nguyên tố lớn

    SPF spf(1000000);
    std::mt19937 rng(604);
    for (int t = 0; t < 20000; ++t) {
        int x = 2 + static_cast<int>(rng() % 999999);
        auto a = spf.factorize(x);
        assert(a == factorize(x));
        long long back = 1;
        for (auto [p, e] : a) for (int k = 0; k < e; ++k) back *= p;
        assert(back == x);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
