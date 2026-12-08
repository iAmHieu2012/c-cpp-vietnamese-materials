/**
 * @file 07_discrete_log_bsgs.cpp
 * @brief Thuật toán 17.7 - Logarit rời rạc bằng Baby-step Giant-step: tìm x nhỏ nhất với a^x ≡ b (mod m) trong O(sqrt m).
 *
 * Đề bài    : Cho a, b, m (m tới 10^12), tìm x >= 0 nhỏ nhất thỏa a^x ≡ b (mod m), hoặc báo không có.
 *             Phép ngược của lũy thừa nhanh (nhóm 12 bài 5) - không có công thức, độ khó là nền tảng của mật mã Diffie-Hellman.
 * Ý tưởng   : Đặt n = ceil(sqrt(m)), viết x = i * n - j với 1 <= i <= n, 0 <= j < n:
 *             a^(i n) ≡ b * a^j (mod m).
 *             - Baby steps: lưu b * a^j cho j = 0..n-1 vào hash map (giữ j LỚN nhất cho mỗi giá trị để x nhỏ nhất).
 *             - Giant steps: tính a^(i n) cho i = 1..n, gặp giá trị trong map thì x = i n - j.
 *             Bản này cần gcd(a, m) = 1 (để phép biến đổi khả nghịch); trường hợp tổng quát cần thêm bước rút gcd.
 *             Kiểm tra riêng các x nhỏ (< n) trước để chắc chắn lấy x nhỏ nhất.
 * Độ phức tạp: O(sqrt m) thời gian và bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 07_discrete_log_bsgs.cpp -o discrete_log
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <unordered_map>

static long long mul_mod(long long a, long long b, long long m) { return static_cast<long long>(static_cast<__int128>(a) * b % m); }

long long discrete_log(long long a, long long b, long long m) { // yêu cầu gcd(a, m) = 1
    a %= m;
    b %= m;
    long long n = static_cast<long long>(std::sqrt(static_cast<double>(m))) + 1;
    long long cur = 1 % m;
    for (long long x = 0; x < n; ++x) { // x nhỏ: kiểm tra trực tiếp
        if (cur == b) return x;
        cur = mul_mod(cur, a, m);
    }
    std::unordered_map<long long, long long> baby; // b * a^j -> j lớn nhất
    long long v = b;
    for (long long j = 0; j < n; ++j) {
        baby[v] = j;
        v = mul_mod(v, a, m);
    }
    long long an = 1 % m;
    for (long long k = 0; k < n; ++k) an = mul_mod(an, a, m); // a^n
    long long giant = 1 % m;
    for (long long i = 1; i <= n; ++i) {
        giant = mul_mod(giant, an, m);
        auto it = baby.find(giant);
        if (it != baby.end()) return i * n - it->second;
    }
    return -1;
}

int main() {
    std::cout << "2^x = 22 (mod 29): x = " << discrete_log(2, 22, 29) << '\n';
    assert(discrete_log(2, 22, 29) == 26);
    for (long long m = 2; m <= 120; ++m)
        for (long long a = 1; a < m; ++a) {
            if (std::gcd(a, m) != 1) continue;
            for (long long b = 0; b < m; ++b) {
                long long expected = -1, cur = 1 % m;
                for (long long x = 0; x <= m && expected < 0; ++x) { if (cur == b) expected = x; cur = cur * a % m; }
                assert(discrete_log(a, b, m) == expected);
            }
        }
    const long long P = 999999999989LL; // số nguyên tố ~ 10^12
    long long secret = 123456789012LL, a = 7;
    long long b = 1, base = a;
    for (long long e = secret; e; e >>= 1, base = mul_mod(base, base, P)) if (e & 1) b = mul_mod(b, base, P);
    long long x = discrete_log(a, b, P);
    long long check = 1;
    base = a;
    for (long long e = x; e; e >>= 1, base = mul_mod(base, base, P)) if (e & 1) check = mul_mod(check, base, P);
    std::cout << "Modulo ~10^12: tim duoc x = " << x << " voi 7^x = b\n";
    assert(x >= 0 && x <= secret && check == b);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
