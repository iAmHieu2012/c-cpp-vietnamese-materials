/**
 * @file 19_base_conversion.cpp
 * @brief Thuật toán 12.19 - Đổi cơ số 2..36, cơ số âm (-2), và tên cột Excel (cơ số 26 "không có số 0").
 *
 * Đề bài    : (a) Đổi số nguyên (kể cả âm) sang chuỗi trong cơ số b (2 <= b <= 36) và ngược lại.
 *             (b) Cơ số -2: mọi số nguyên đều biểu diễn được bằng 0/1 mà KHÔNG cần dấu trừ.
 *             (c) Excel: 1 -> A, 26 -> Z, 27 -> AA, 28 -> AB, 702 -> ZZ, 703 -> AAA.
 * Ý tưởng   : (a) Chia liên tiếp cho b, lấy dư làm chữ số (từ phải sang), đảo ngược. Ngược lại: Horner r = r * b + d.
 *             (b) Như (a) nhưng phần dư có thể âm -> nếu dư < 0 thì dư += 2, thương += 1.
 *             (c) "Cơ số 26 bijective": chữ số 1..26 chứ không phải 0..25 -> trừ 1 trước khi lấy dư.
 * Độ phức tạp: O(log_b n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_base_conversion.cpp -o base_conversion
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <string>

std::string to_base(long long n, int b) {
    if (n == 0) return "0";
    const char *digits = "0123456789abcdefghijklmnopqrstuvwxyz";
    bool neg = n < 0;
    unsigned long long u = neg ? 0ULL - static_cast<unsigned long long>(n) : static_cast<unsigned long long>(n); // An toàn với LLONG_MIN
    std::string s;
    while (u) { s += digits[u % b]; u /= b; }
    if (neg) s += '-';
    std::reverse(s.begin(), s.end());
    return s;
}

long long from_base(const std::string &s, int b) {
    size_t i = (s[0] == '-') ? 1 : 0;
    long long r = 0;
    for (; i < s.size(); ++i) {
        char c = s[i];
        int d = (c >= '0' && c <= '9') ? c - '0' : c - 'a' + 10;
        r = r * b + d;
    }
    return s[0] == '-' ? -r : r;
}

std::string to_negabinary(long long n) {
    if (n == 0) return "0";
    std::string s;
    while (n != 0) {
        long long r = n % -2, q = n / -2;
        if (r < 0) { r += 2; q += 1; }
        s += static_cast<char>('0' + r);
        n = q;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

long long from_negabinary(const std::string &s) {
    long long r = 0;
    for (char c : s) r = r * -2 + (c - '0');
    return r;
}

std::string excel_column(long long n) {
    std::string s;
    while (n > 0) {
        --n; // Chữ số 1..26 -> 0..25
        s += static_cast<char>('A' + n % 26);
        n /= 26;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

long long excel_number(const std::string &s) {
    long long r = 0;
    for (char c : s) r = r * 26 + (c - 'A' + 1);
    return r;
}

int main() {
    std::cout << "255 = " << to_base(255, 2) << " (2) = " << to_base(255, 16) << " (16); 6 trong co so -2 = " << to_negabinary(6)
              << "; cot 28 = " << excel_column(28) << ", cot 16384 = " << excel_column(16384) << '\n';
    assert(to_base(255, 16) == "ff" && to_base(-10, 2) == "-1010" && to_base(LLONG_MIN, 2).size() == 65);
    assert(to_negabinary(6) == "11010" && excel_column(702) == "ZZ" && excel_column(703) == "AAA" && excel_column(16384) == "XFD");
    std::mt19937_64 rng(619);
    for (int t = 0; t < 100000; ++t) {
        long long n = static_cast<long long>(rng() % 2000000000001ULL) - 1000000000000LL;
        int b = 2 + static_cast<int>(rng() % 35);
        assert(from_base(to_base(n, b), b) == n && from_negabinary(to_negabinary(n)) == n);
        if (n > 0) assert(excel_number(excel_column(n)) == n);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
