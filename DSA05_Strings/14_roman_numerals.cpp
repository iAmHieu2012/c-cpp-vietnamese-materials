/**
 * @file 14_roman_numerals.cpp
 * @brief Thuật toán 5.14 - Chuyển đổi số La Mã <-> số nguyên (1..3999).
 *
 * Đề bài    : 1994 <-> "MCMXCIV".
 * Ý tưởng   : Số nguyên -> La Mã: tham lam với bảng 13 giá trị GIẢM dần, gồm cả các cặp trừ
 *             (900 CM, 400 CD, 90 XC, 40 XL, 9 IX, 4 IV). Lấy giá trị lớn nhất còn trừ được.
 *             La Mã -> số nguyên: duyệt từ trái; nếu ký tự hiện tại NHỎ HƠN ký tự sau thì trừ, ngược lại cộng.
 * Độ phức tạp: O(1) vì kết quả dài tối đa 15 ký tự (MMMDCCCLXXXVIII = 3888)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_roman_numerals.cpp -o roman_numerals
 */

#include <cassert>
#include <iostream>
#include <string>

std::string int_to_roman(int num) {
    static const int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    static const char *symbols[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
    std::string out;
    for (int i = 0; i < 13; ++i) {
        while (num >= values[i]) {
            num -= values[i];
            out += symbols[i];
        }
    }
    return out;
}

static int value_of(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0;
    }
}

int roman_to_int(const std::string &s) {
    int total = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        int v = value_of(s[i]);
        if (i + 1 < s.size() && v < value_of(s[i + 1])) total -= v;
        else total += v;
    }
    return total;
}

int main() {
    std::cout << "1994 = " << int_to_roman(1994) << ", MCMXCIV = " << roman_to_int("MCMXCIV") << '\n';
    assert(int_to_roman(1994) == "MCMXCIV" && int_to_roman(58) == "LVIII" && int_to_roman(3999) == "MMMCMXCIX");
    assert(roman_to_int("III") == 3 && roman_to_int("IV") == 4 && roman_to_int("MCMXCIV") == 1994);
    for (int n = 1; n <= 3999; ++n) assert(roman_to_int(int_to_roman(n)) == n);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
