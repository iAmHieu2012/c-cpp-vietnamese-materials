/**
 * @file 03_anagram_check.cpp
 * @brief Thuật toán 5.3 - Kiểm tra hai chuỗi là đảo chữ (Anagram) của nhau.
 *
 * Đề bài    : "listen" và "silent" là anagram (cùng tập ký tự, cùng số lần xuất hiện, khác thứ tự).
 * Ý tưởng   : - Sắp xếp cả hai rồi so sánh: O(N log N).
 *             - Đếm tần suất: cộng cho s, trừ cho t, mọi ô phải về 0: O(N) thời gian, O(Σ) bộ nhớ.
 *             Với Unicode đầy đủ, dùng unordered_map<char32_t, int> thay cho mảng 256 ô.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_anagram_check.cpp -o anagram_check
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <string>

bool is_anagram(const std::string &s, const std::string &t) {
    if (s.size() != t.size()) return false;
    std::array<int, 256> cnt{};
    for (size_t i = 0; i < s.size(); ++i) {
        ++cnt[static_cast<unsigned char>(s[i])];
        --cnt[static_cast<unsigned char>(t[i])];
    }
    return std::all_of(cnt.begin(), cnt.end(), [](int c) { return c == 0; });
}

int main() {
    std::cout << "listen / silent: " << (is_anagram("listen", "silent") ? "anagram" : "khong") << '\n';
    assert(is_anagram("listen", "silent") && is_anagram("", ""));
    assert(!is_anagram("rat", "car") && !is_anagram("ab", "a"));

    std::mt19937 rng(101);
    for (int t = 0; t < 1000; ++t) {
        std::string a(rng() % 8, 'a'), b(rng() % 8, 'a');
        for (char &c : a) c = static_cast<char>('a' + rng() % 3);
        for (char &c : b) c = static_cast<char>('a' + rng() % 3);
        if (rng() % 2) { b = a; std::shuffle(b.begin(), b.end(), rng); }
        std::string sa = a, sb = b;
        std::sort(sa.begin(), sa.end());
        std::sort(sb.begin(), sb.end());
        assert(is_anagram(a, b) == (sa == sb));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
