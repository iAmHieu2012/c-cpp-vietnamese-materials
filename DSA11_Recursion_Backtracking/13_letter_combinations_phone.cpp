/**
 * @file 13_letter_combinations_phone.cpp
 * @brief Thuật toán 11.13 - Tổ hợp chữ cái từ bàn phím điện thoại (T9): quay lui và bản lặp kiểu "tích Descartes".
 *
 * Đề bài    : "23" -> ad, ae, af, bd, be, bf, cd, ce, cf (phím 2 = abc, 3 = def, ..., 7 = pqrs, 9 = wxyz).
 * Ý tưởng   : Quay lui: vị trí k thử mọi chữ của phím digits[k]. Hoặc lặp: kết quả = tích Descartes,
 *             mở rộng danh sách hiện có với từng chữ của phím tiếp theo.
 *             Tổng số chuỗi = tích số chữ của từng phím (3 hoặc 4).
 * Độ phức tạp: O(4^n * n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_letter_combinations_phone.cpp -o letter_combinations
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

static const char *KEYS[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

static void bt(const std::string &d, size_t k, std::string &cur, std::vector<std::string> &out) {
    if (k == d.size()) { out.push_back(cur); return; }
    for (const char *p = KEYS[d[k] - '0']; *p; ++p) {
        cur += *p;
        bt(d, k + 1, cur, out);
        cur.pop_back();
    }
}

std::vector<std::string> letter_combinations(const std::string &digits) {
    std::vector<std::string> out;
    if (digits.empty()) return out;
    std::string cur;
    bt(digits, 0, cur, out);
    return out;
}

std::vector<std::string> letter_combinations_iter(const std::string &digits) {
    if (digits.empty()) return {};
    std::vector<std::string> res = {""};
    for (char d : digits) {
        std::vector<std::string> next;
        for (auto &prefix : res)
            for (const char *p = KEYS[d - '0']; *p; ++p) next.push_back(prefix + *p);
        res.swap(next);
    }
    return res;
}

int main() {
    auto r = letter_combinations("23");
    std::cout << "\"23\":";
    for (auto &s : r) std::cout << ' ' << s;
    std::cout << '\n';
    assert(r == std::vector<std::string>({"ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"}));
    assert(letter_combinations("").empty() && letter_combinations("79").size() == 16);
    for (const char *d : {"2", "234", "7979", "5678"}) assert(letter_combinations(d) == letter_combinations_iter(d));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
