/**
 * @file 01_fft.cpp
 * @brief Thuật toán 17.1 - Biến đổi Fourier nhanh (FFT): nhân hai đa thức bậc N trong O(N log N) thay vì O(N^2).
 *
 * Đề bài    : Cho A(x) và B(x) (hệ số nguyên), tính hệ số của C(x) = A(x) * B(x).
 *             Ứng dụng: nhân số lớn (bài 3), đếm tổng các cặp (a + b = s), so khớp chuỗi có ký tự đại diện, xử lý tín hiệu.
 * Ý tưởng   : Đa thức bậc < n được xác định bởi giá trị tại n điểm. Chọn n điểm là các căn bậc n của đơn vị
 *             w_k = e^(2πik/n): chia đa thức thành phần hệ số chẵn và lẻ, A(w) = A_chẵn(w^2) + w * A_lẻ(w^2),
 *             và (w_k)^2 chính là các căn bậc n/2 -> chia để trị T(n) = 2T(n/2) + O(n) = O(n log n).
 *             Nhân: FFT(A), FFT(B), nhân từng điểm, FFT ngược (dùng w liên hợp rồi chia n). Làm tròn kết quả về số nguyên.
 *             Bản lặp: đảo bit chỉ số (bit-reversal) rồi gộp các khối 2, 4, 8, ...
 * Lưu ý     : Sai số dấu phẩy động: an toàn khi hệ số kết quả cỡ < 10^14 với double. Cần chính xác tuyệt đối -> NTT (bài 2).
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 01_fft.cpp -o fft
 */

#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

using cd = std::complex<double>;
const double PI = std::acos(-1.0);

void fft(std::vector<cd> &a, bool invert) {
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; ++i) { // Hoán vị đảo bit
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (size_t len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / static_cast<double>(len) * (invert ? -1 : 1);
        cd wlen(std::cos(ang), std::sin(ang));
        for (size_t i = 0; i < n; i += len) {
            cd w(1);
            for (size_t j = 0; j < len / 2; ++j) {
                cd u = a[i + j], v = a[i + j + len / 2] * w; // "Phép bướm" (butterfly)
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) for (cd &x : a) x /= static_cast<double>(n);
}

std::vector<long long> multiply(const std::vector<long long> &a, const std::vector<long long> &b) {
    if (a.empty() || b.empty()) return {};
    size_t n = 1;
    while (n < a.size() + b.size()) n <<= 1;
    std::vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    fft(fa, false);
    fft(fb, false);
    for (size_t i = 0; i < n; ++i) fa[i] *= fb[i];
    fft(fa, true);
    std::vector<long long> res(a.size() + b.size() - 1);
    for (size_t i = 0; i < res.size(); ++i) res[i] = std::llround(fa[i].real());
    return res;
}

int main() {
    auto c = multiply({1, 2, 3}, {4, 5}); // (1 + 2x + 3x^2)(4 + 5x)
    std::cout << "(1 + 2x + 3x^2)(4 + 5x) =";
    for (size_t i = 0; i < c.size(); ++i) std::cout << (i ? " + " : " ") << c[i] << "x^" << i;
    std::cout << '\n';
    assert(c == std::vector<long long>({4, 13, 22, 15}));

    std::mt19937 rng(1701);
    for (int t = 0; t < 200; ++t) {
        std::vector<long long> a(1 + rng() % 60), b(1 + rng() % 60);
        for (auto &x : a) x = static_cast<long long>(rng() % 2001) - 1000;
        for (auto &x : b) x = static_cast<long long>(rng() % 2001) - 1000;
        std::vector<long long> naive(a.size() + b.size() - 1, 0);
        for (size_t i = 0; i < a.size(); ++i) for (size_t j = 0; j < b.size(); ++j) naive[i + j] += a[i] * b[j];
        assert(multiply(a, b) == naive);
    }
    // Ứng dụng: đếm số cách viết s = x + y với x thuộc A, y thuộc B (đa thức chỉ thị)
    std::vector<long long> A(11, 0), B(11, 0);
    for (int x : {1, 2, 3}) A[x] = 1;
    for (int y : {2, 4}) B[y] = 1;
    auto ways = multiply(A, B);
    assert(ways[5] == 2 && ways[6] == 1 && ways[3] == 1); // 5 = 1+4 = 3+2
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
