/**
 * @file 06_burnside_necklaces.cpp
 * @brief Thuật toán 17.6 - Bổ đề Burnside: đếm số vòng cổ / vòng tay khác nhau khi xoay (và lật) được coi là giống nhau.
 *
 * Đề bài    : Vòng cổ N hạt, mỗi hạt một trong K màu. Hai vòng giống nhau nếu xoay vòng này được vòng kia.
 *             Có bao nhiêu vòng cổ khác nhau? (Vòng tay: được cả lật ngược.)
 * Ý tưởng   : Burnside: số lớp tương đương = trung bình số cách tô ĐƯỢC GIỮ NGUYÊN bởi mỗi phép biến đổi trong nhóm.
 *             Phép xoay i bước tách N hạt thành gcd(i, N) chu trình, mỗi chu trình phải cùng màu -> K^gcd(i, N) cách.
 *             Vòng cổ: (1/N) Σ_{i=0..N-1} K^gcd(i, N)   (rút gọn: (1/N) Σ_{d|N} φ(N/d) K^d).
 *             Vòng tay thêm N phép lật: N lẻ: mỗi phép lật giữ K^((N+1)/2); N chẵn: nửa giữ K^(N/2+1), nửa giữ K^(N/2).
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_burnside_necklaces.cpp -o burnside
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>

static long long ipow(long long b, int e) { long long r = 1; while (e--) r *= b; return r; }

long long necklaces(int n, long long k) {
    long long total = 0;
    for (int i = 0; i < n; ++i) total += ipow(k, std::gcd(i, n));
    return total / n;
}

long long bracelets(int n, long long k) {
    long long rot = 0, refl = 0;
    for (int i = 0; i < n; ++i) rot += ipow(k, std::gcd(i, n));
    if (n % 2) refl = n * ipow(k, (n + 1) / 2);
    else refl = (n / 2) * ipow(k, n / 2 + 1) + (n / 2) * ipow(k, n / 2);
    return (rot + refl) / (2 * n);
}

// Vét cạn: sinh mọi cách tô, lấy dạng chuẩn (nhỏ nhất qua mọi phép biến đổi), đếm số dạng chuẩn khác nhau
static size_t brute(int n, int k, bool allow_flip) {
    std::set<std::vector<int>> canon;
    std::vector<int> c(n, 0);
    while (true) {
        std::vector<int> best = c;
        for (int flip = 0; flip <= (allow_flip ? 1 : 0); ++flip) {
            std::vector<int> base = c;
            if (flip) std::reverse(base.begin(), base.end());
            for (int r = 0; r < n; ++r) {
                std::rotate(base.begin(), base.begin() + 1, base.end());
                best = std::min(best, base);
            }
        }
        canon.insert(best);
        int i = 0;
        while (i < n && ++c[i] == k) c[i++] = 0;
        if (i == n) break;
    }
    return canon.size();
}

int main() {
    std::cout << "Vong co 6 hat, 2 mau: " << necklaces(6, 2) << ", vong tay: " << bracelets(6, 2) << '\n';
    assert(necklaces(6, 2) == 14 && bracelets(6, 2) == 13);
    for (int n = 1; n <= 8; ++n)
        for (int k = 1; k <= 3; ++k) {
            assert(necklaces(n, k) == static_cast<long long>(brute(n, k, false)));
            assert(bracelets(n, k) == static_cast<long long>(brute(n, k, true)));
        }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
