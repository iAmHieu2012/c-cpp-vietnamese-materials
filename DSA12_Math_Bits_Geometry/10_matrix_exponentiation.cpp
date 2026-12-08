/**
 * @file 10_matrix_exponentiation.cpp
 * @brief Thuật toán 12.10 - Lũy thừa ma trận: Fibonacci thứ 10^18 và đếm đường đi độ dài K trên đồ thị trong O(log K).
 *
 * Đề bài    : (a) F(n) mod 1e9+7 với n tới 10^18. (b) Số đường đi (có thể lặp đỉnh) dài đúng K từ u tới v.
 * Ý tưởng   : Mọi truy hồi TUYẾN TÍNH bậc d viết được thành nhân ma trận d x d:
 *             [F(n+1), F(n)]^T = [[1, 1], [1, 0]] * [F(n), F(n-1)]^T  =>  [[1,1],[1,0]]^n = [[F(n+1), F(n)], [F(n), F(n-1)]].
 *             Lũy thừa nhanh (bài 5) trên ma trận: O(d^3 log n).
 *             (b) Gọi A là ma trận kề; (A^K)[u][v] = số đường đi dài K từ u tới v.
 * Độ phức tạp: O(d^3 log n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_matrix_exponentiation.cpp -o matrix_exponentiation
 */

#include <cassert>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;
constexpr long long MOD = 1000000007LL;

Matrix multiply(const Matrix &a, const Matrix &b) {
    size_t n = a.size(), m = b[0].size(), k = b.size();
    Matrix c(n, std::vector<long long>(m, 0));
    for (size_t i = 0; i < n; ++i)
        for (size_t t = 0; t < k; ++t) {
            if (!a[i][t]) continue;
            for (size_t j = 0; j < m; ++j) c[i][j] = (c[i][j] + a[i][t] * b[t][j]) % MOD;
        }
    return c;
}

Matrix power(Matrix a, unsigned long long e) {
    size_t n = a.size();
    Matrix r(n, std::vector<long long>(n, 0));
    for (size_t i = 0; i < n; ++i) r[i][i] = 1; // Ma trận đơn vị
    for (; e; e >>= 1, a = multiply(a, a)) if (e & 1) r = multiply(r, a);
    return r;
}

long long fib(unsigned long long n) { return power({{1, 1}, {1, 0}}, n)[0][1]; }

int main() {
    std::cout << "F(90) = " << fib(90) % MOD << " (mod), F(10^18) mod (10^9+7) = " << fib(1000000000000000000ULL) << '\n';
    long long a = 0, b = 1;
    for (int n = 0; n <= 1000; ++n) {
        assert(fib(n) == a);
        long long c = (a + b) % MOD;
        a = b;
        b = c;
    }
    // Đồ thị tam giác 0-1-2: số đường đi dài K từ 0 về 0
    Matrix tri = {{0, 1, 1}, {1, 0, 1}, {1, 1, 0}};
    for (int K = 0; K <= 15; ++K) {
        long long walks = power(tri, K)[0][0];
        long long expected = ((1LL << K) + 2 * (K % 2 ? -1 : 1)) / 3; // (2^K + 2(-1)^K) / 3
        assert(walks == expected);
    }
    std::cout << "So duong di dai 10 tu 0 ve 0 tren tam giac = " << power(tri, 10)[0][0] << '\n';
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
