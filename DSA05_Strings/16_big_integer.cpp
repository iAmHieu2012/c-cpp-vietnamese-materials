/**
 * @file 16_big_integer.cpp
 * @brief Thuật toán 5.16 - Số nguyên lớn dạng chuỗi: cộng, trừ, nhân (vượt giới hạn long long).
 *
 * Đề bài    : Cộng, trừ (a >= b), nhân hai số nguyên KHÔNG ÂM dài hàng nghìn chữ số. Ví dụ tính 50!.
 * Ý tưởng   : Mô phỏng phép tính tay như ở tiểu học.
 *             - Cộng/trừ: duyệt từ hàng đơn vị (cuối chuỗi), mang theo carry/borrow.
 *             - Nhân: chữ số a[i] * b[j] đóng góp vào vị trí i + j của kết quả (đánh số từ hàng đơn vị),
 *               cộng dồn vào mảng int rồi mới xử lý nhớ một lượt.
 *             Bỏ các số 0 thừa ở đầu kết quả (nhưng giữ lại "0").
 * Độ phức tạp: Cộng/trừ O(N) | Nhân O(N * M) (Karatsuba đạt O(N^1.585), FFT đạt O(N log N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_big_integer.cpp -o big_integer
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

static std::string strip_zeros(std::string s) {
    size_t p = s.find_first_not_of('0');
    return p == std::string::npos ? "0" : s.substr(p);
}

std::string add(const std::string &a, const std::string &b) {
    std::string out;
    int i = static_cast<int>(a.size()) - 1, j = static_cast<int>(b.size()) - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry + (i >= 0 ? a[i--] - '0' : 0) + (j >= 0 ? b[j--] - '0' : 0);
        out += static_cast<char>('0' + sum % 10);
        carry = sum / 10;
    }
    std::reverse(out.begin(), out.end());
    return strip_zeros(out);
}

// Yêu cầu a >= b
std::string subtract(const std::string &a, const std::string &b) {
    std::string out;
    int i = static_cast<int>(a.size()) - 1, j = static_cast<int>(b.size()) - 1, borrow = 0;
    while (i >= 0) {
        int d = (a[i--] - '0') - borrow - (j >= 0 ? b[j--] - '0' : 0);
        borrow = d < 0;
        out += static_cast<char>('0' + (d + 10) % 10);
    }
    std::reverse(out.begin(), out.end());
    return strip_zeros(out);
}

std::string multiply(const std::string &a, const std::string &b) {
    std::vector<int> r(a.size() + b.size(), 0); // r[k] = hệ số của 10^k
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = 0; j < b.size(); ++j)
            r[(a.size() - 1 - i) + (b.size() - 1 - j)] += (a[i] - '0') * (b[j] - '0');
    for (size_t k = 0; k + 1 < r.size(); ++k) { r[k + 1] += r[k] / 10; r[k] %= 10; }
    std::string out;
    for (size_t k = r.size(); k-- > 0;) out += static_cast<char>('0' + r[k]);
    return strip_zeros(out);
}

int main() {
    std::string f = "1";
    for (int i = 2; i <= 50; ++i) f = multiply(f, std::to_string(i));
    std::cout << "50! = " << f << '\n';
    assert(f == "30414093201713378043612608166064768844377641568960512000000000000");
    assert(add("999", "1") == "1000" && subtract("1000", "1") == "999" && subtract("5", "5") == "0");
    assert(multiply("0", "12345") == "0" && multiply("123", "456") == "56088");

    std::mt19937_64 rng(116);
    for (int t = 0; t < 2000; ++t) {
        unsigned long long x = rng() % 4000000000ULL, y = rng() % 4000000000ULL;
        std::string sx = std::to_string(x), sy = std::to_string(y);
        assert(add(sx, sy) == std::to_string(x + y));
        assert(multiply(sx, sy) == std::to_string(x * y)); // x * y < 1.6e19 < 2^64
        if (x >= y) assert(subtract(sx, sy) == std::to_string(x - y));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
