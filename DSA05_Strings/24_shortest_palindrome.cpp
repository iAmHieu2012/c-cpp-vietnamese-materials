/**
 * @file 24_shortest_palindrome.cpp
 * @brief Thuật toán 5.24 - Palindrome ngắn nhất tạo được bằng cách thêm ký tự vào ĐẦU chuỗi (dùng KMP).
 *
 * Đề bài    : "aacecaaa" -> "aaacecaaa"; "abcd" -> "dcbabcd".
 * Ý tưởng   : Cần tìm TIỀN TỐ ĐỐI XỨNG dài nhất của s; phần còn lại đảo ngược rồi đặt lên đầu.
 *             Tiền tố đối xứng dài nhất = tiền tố của s trùng với hậu tố của reverse(s).
 *             -> Tính mảng pi của t = s + '#' + reverse(s); pi cuối cùng chính là độ dài cần tìm.
 *             Dấu '#' ngăn khớp vượt qua ranh giới giữa hai nửa.
 * Độ phức tạp: O(N) (cách thử từng tiền tố tốn O(N^2))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 24_shortest_palindrome.cpp -o shortest_palindrome
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::string shortest_palindrome(const std::string &s) {
    std::string rev(s.rbegin(), s.rend());
    std::string t = s + '#' + rev;
    std::vector<int> pi(t.size(), 0);
    for (size_t i = 1; i < t.size(); ++i) {
        int k = pi[i - 1];
        while (k > 0 && t[i] != t[k]) k = pi[k - 1];
        if (t[i] == t[k]) ++k;
        pi[i] = k;
    }
    int keep = pi.back(); // Độ dài tiền tố đối xứng dài nhất
    return rev.substr(0, s.size() - keep) + s;
}

static bool is_pal(const std::string &s) { return std::string(s.rbegin(), s.rend()) == s; }

int main() {
    std::cout << "aacecaaa -> " << shortest_palindrome("aacecaaa") << ", abcd -> " << shortest_palindrome("abcd") << '\n';
    assert(shortest_palindrome("aacecaaa") == "aaacecaaa" && shortest_palindrome("abcd") == "dcbabcd");
    assert(shortest_palindrome("").empty() && shortest_palindrome("aba") == "aba");

    std::mt19937 rng(124);
    for (int t = 0; t < 1000; ++t) {
        std::string s(rng() % 12, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        size_t keep = 0;
        for (size_t len = s.size(); len > 0; --len)
            if (is_pal(s.substr(0, len))) { keep = len; break; }
        std::string expected = std::string(s.rbegin(), s.rbegin() + static_cast<long>(s.size() - keep)) + s;
        assert(shortest_palindrome(s) == expected && is_pal(expected));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
