/**
 * @file 41_catalan_numbers.cpp
 * @brief Thuật toán 9.41 - Số Catalan và các bài toán đếm tương đương (số BST, dãy ngoặc hợp lệ, đường đi Dyck).
 *
 * Đề bài    : Đếm (a) số cây BST khác nhau với khóa 1..n, (b) số dãy n cặp ngoặc hợp lệ,
 *             (c) số cách chia đa giác lồi n + 2 đỉnh thành tam giác. Cả ba đều là số Catalan C(n).
 * Ý tưởng   : Chọn khóa i làm gốc BST: trái có i - 1 khóa, phải có n - i khóa ->
 *             C(n) = Σ_{i=1..n} C(i-1) * C(n-i), C(0) = 1. (DP O(n^2).)
 *             Công thức đóng: C(n) = binom(2n, n) / (n + 1). Dãy: 1, 1, 2, 5, 14, 42, 132, 429, ...
 *             Liệt kê dãy ngoặc hợp lệ bằng quay lui để kiểm chứng.
 * Độ phức tạp: DP O(n^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 41_catalan_numbers.cpp -o catalan
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

std::vector<long long> catalan(int n) {
    std::vector<long long> c(n + 1, 0);
    c[0] = 1;
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= k; ++i) c[k] += c[i - 1] * c[k - i];
    return c;
}

long long catalan_closed(int n) { // binom(2n, n) / (n + 1), tính tăng dần để không tràn sớm
    long long r = 1;
    for (int i = 0; i < n; ++i) r = r * 2 * (2 * i + 1) / (i + 2); // C(i+1) = C(i) * 2(2i+1) / (i+2)
    return r;
}

static void gen(int open, int close, int n, std::string &cur, long long &count) {
    if (static_cast<int>(cur.size()) == 2 * n) { ++count; return; }
    if (open < n) { cur += '('; gen(open + 1, close, n, cur, count); cur.pop_back(); }
    if (close < open) { cur += ')'; gen(open, close + 1, n, cur, count); cur.pop_back(); }
}

int main() {
    auto c = catalan(35);
    std::cout << "So Catalan:";
    for (int i = 0; i <= 10; ++i) std::cout << ' ' << c[i];
    std::cout << "\nSo BST voi 19 khoa = " << c[19] << '\n';
    assert(c[3] == 5 && c[10] == 16796 && c[19] == 1767263190LL);
    for (int n = 0; n <= 30; ++n) assert(c[n] == catalan_closed(n));
    for (int n = 0; n <= 10; ++n) {
        long long cnt = 0;
        std::string cur;
        gen(0, 0, n, cur, cnt);
        assert(cnt == c[n]);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
