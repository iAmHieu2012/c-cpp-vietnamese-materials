/**
 * @file 06_integer_sqrt.cpp
 * @brief Thuật toán 2.6 - Căn bậc hai nguyên floor(sqrt(n)) bằng Binary Search và căn thực bằng chia đôi.
 *
 * Đề bài    : (a) Cho n >= 0 (tới 10^18), tìm số nguyên lớn nhất r với r * r <= n, KHÔNG dùng sqrt().
 *             (b) Tính căn bậc 3 của số thực x với sai số 1e-9.
 * Ý tưởng   : Vị từ "r * r <= n" có dạng true...true false...false theo r -> tìm điểm chuyển.
 *             Để tránh tràn số khi r * r, so sánh r <= n / r thay vì r * r <= n.
 *             Với số thực: lặp chia đôi một số lần cố định (100 lần) thay vì so epsilon -> luôn dừng.
 * Bẫy       : (long long)sqrt((double)n) có thể sai 1 đơn vị với n lớn do double chỉ có 53 bit.
 * Độ phức tạp: O(log n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_integer_sqrt.cpp -o integer_sqrt
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

long long isqrt(long long n) {
    if (n < 2) return n;
    long long lo = 1, hi = n / 2 + 1, ans = 1; // Với n >= 2: floor(sqrt(n)) <= n / 2 + 1
    if (hi > 3037000499LL) hi = 3037000499LL;  // floor(sqrt(2^63 - 1))
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid <= n / mid) { ans = mid; lo = mid + 1; } // mid*mid <= n, viết dạng không tràn
        else hi = mid - 1;
    }
    return ans;
}

double cube_root(double x) {
    double lo = std::min(-1.0, x), hi = std::max(1.0, x);
    for (int iter = 0; iter < 100; ++iter) { // Mỗi lần thu hẹp một nửa -> 100 lần là quá đủ
        double mid = (lo + hi) / 2;
        if (mid * mid * mid < x) lo = mid;
        else hi = mid;
    }
    return (lo + hi) / 2;
}

int main() {
    std::cout << "isqrt(10^18) = " << isqrt(1000000000000000000LL) << '\n';
    assert(isqrt(0) == 0 && isqrt(1) == 1 && isqrt(3) == 1 && isqrt(4) == 2 && isqrt(99) == 9);
    assert(isqrt(1000000000000000000LL) == 1000000000LL);
    assert(isqrt(9223372036854775807LL) == 3037000499LL);
    for (long long n = 0; n <= 100000; ++n) {
        long long r = isqrt(n);
        assert(r * r <= n && (r + 1) * (r + 1) > n);
    }
    std::cout << "cbrt(27) = " << cube_root(27.0) << ", cbrt(-8) = " << cube_root(-8.0) << '\n';
    assert(std::fabs(cube_root(27.0) - 3.0) < 1e-9);
    assert(std::fabs(cube_root(-8.0) + 2.0) < 1e-9);
    assert(std::fabs(cube_root(0.001) - 0.1) < 1e-9);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
