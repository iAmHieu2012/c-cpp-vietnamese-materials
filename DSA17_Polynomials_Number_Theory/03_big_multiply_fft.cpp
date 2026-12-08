/**
 * @file 03_big_multiply_fft.cpp
 * @brief Thuật toán 17.3 - Nhân hai số nguyên CỰC LỚN (hàng trăm nghìn chữ số) bằng FFT.
 *
 * Đề bài    : Nhân hai số mỗi số 200 000 chữ số. Nhân tay O(N^2) = 4 * 10^10 phép -> quá chậm.
 * Ý tưởng   : Một số là đa thức tại x = 10: 1234 = 4 + 3x + 2x^2 + 1x^3. Nhân hai đa thức bằng FFT (bài 1) rồi
 *             "xử lý nhớ" (carry) từ hàng thấp lên hàng cao.
 *             Gom 3 chữ số thành một "chữ số" cơ số 1000 để đa thức ngắn hơn 3 lần; hệ số kết quả cỡ N/3 * 999^2 ~ 7*10^10,
 *             vẫn nằm trong vùng an toàn của double (~10^15).
 *             Đây là cách các thư viện số lớn (GMP) nhân số khổng lồ (cùng với Karatsuba và Toom-Cook ở cỡ vừa).
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 03_big_multiply_fft.cpp -o big_multiply_fft
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

using cd = std::complex<double>;

static void fft(std::vector<cd> &a, bool invert) {
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    const double PI = std::acos(-1.0);
    for (size_t len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / static_cast<double>(len) * (invert ? -1 : 1);
        for (size_t i = 0; i < n; i += len)
            for (size_t j = 0; j < len / 2; ++j) {
                cd w = std::polar(1.0, ang * static_cast<double>(j)); // Tính trực tiếp từng w để giảm tích lũy sai số
                cd u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
            }
    }
    if (invert) for (cd &x : a) x /= static_cast<double>(n);
}

std::string multiply_big(const std::string &x, const std::string &y) {
    const int BASE_DIGITS = 3, BASE = 1000;
    auto to_limbs = [&](const std::string &s) {
        std::vector<cd> v;
        for (int end = static_cast<int>(s.size()); end > 0; end -= BASE_DIGITS) {
            int start = std::max(0, end - BASE_DIGITS);
            v.push_back(std::stoi(s.substr(start, end - start)));
        }
        return v;
    };
    std::vector<cd> a = to_limbs(x), b = to_limbs(y);
    size_t n = 1;
    while (n < a.size() + b.size()) n <<= 1;
    a.resize(n);
    b.resize(n);
    fft(a, false);
    fft(b, false);
    for (size_t i = 0; i < n; ++i) a[i] *= b[i];
    fft(a, true);
    std::vector<long long> limbs(n);
    long long carry = 0;
    for (size_t i = 0; i < n; ++i) {
        long long v = std::llround(a[i].real()) + carry;
        limbs[i] = v % BASE;
        carry = v / BASE;
    }
    while (carry) { limbs.push_back(carry % BASE); carry /= BASE; }
    while (limbs.size() > 1 && limbs.back() == 0) limbs.pop_back();
    std::string out = std::to_string(limbs.back());
    for (size_t i = limbs.size() - 1; i-- > 0;) {
        std::string part = std::to_string(limbs[i]);
        out += std::string(BASE_DIGITS - part.size(), '0') + part;
    }
    return out;
}

static std::string multiply_school(const std::string &a, const std::string &b) {
    std::vector<int> r(a.size() + b.size(), 0);
    for (size_t i = a.size(); i-- > 0;)
        for (size_t j = b.size(); j-- > 0;) {
            int cur = r[i + j + 1] + (a[i] - '0') * (b[j] - '0');
            r[i + j + 1] = cur % 10;
            r[i + j] += cur / 10;
        }
    std::string s;
    for (int d : r) if (!(s.empty() && d == 0)) s += static_cast<char>('0' + d);
    return s.empty() ? "0" : s;
}

int main() {
    std::cout << "12345678901234567890 * 98765432109876543210 = " << multiply_big("12345678901234567890", "98765432109876543210") << '\n';
    assert(multiply_big("12345678901234567890", "98765432109876543210") == "1219326311370217952237463801111263526900");
    assert(multiply_big("0", "12345") == "0" && multiply_big("999", "999") == "998001");
    std::mt19937 rng(1703);
    for (int t = 0; t < 100; ++t) {
        std::string a(1 + rng() % 300, '0'), b(1 + rng() % 300, '0');
        for (char &c : a) c = static_cast<char>('0' + rng() % 10);
        for (char &c : b) c = static_cast<char>('0' + rng() % 10);
        a[0] = static_cast<char>('1' + rng() % 9);
        b[0] = static_cast<char>('1' + rng() % 9);
        assert(multiply_big(a, b) == multiply_school(a, b));
    }
    std::string big1(200000, '9'), big2(200000, '9'); // (10^n - 1)^2 = 99..9800..01
    std::string r = multiply_big(big1, big2);
    assert(r == std::string(199999, '9') + "8" + std::string(199999, '0') + "1");
    std::cout << "Nhan hai so 200000 chu so: dung, ket qua dai " << r.size() << " chu so\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
