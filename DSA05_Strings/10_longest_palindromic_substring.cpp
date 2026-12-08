/**
 * @file 10_longest_palindromic_substring.cpp
 * @brief Thuật toán 5.10 - Chuỗi con đối xứng dài nhất bằng "mở rộng từ tâm" (Expand Around Center).
 *
 * Đề bài    : "babad" -> "bab" (hoặc "aba"); "cbbd" -> "bb".
 * Ý tưởng   : Mọi palindrome đều có TÂM: một ký tự (độ dài lẻ) hoặc khe giữa hai ký tự (độ dài chẵn).
 *             Có 2N - 1 tâm; với mỗi tâm, mở rộng sang hai bên khi hai ký tự còn bằng nhau.
 *             Đơn giản hơn DP O(N^2) bộ nhớ; muốn O(N) xem Manacher (bài 11).
 * Độ phức tạp: O(N^2) thời gian | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_longest_palindromic_substring.cpp -o longest_palindromic_substring
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>

std::string longest_palindrome(const std::string &s) {
    const int n = static_cast<int>(s.size());
    int best_start = 0, best_len = n ? 1 : 0;
    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) { --l; ++r; }
        int len = r - l - 1; // Đoạn đối xứng là (l, r)
        if (len > best_len) { best_len = len; best_start = l + 1; }
    };
    for (int c = 0; c < n; ++c) {
        expand(c, c);     // Tâm là ký tự c (độ dài lẻ)
        expand(c, c + 1); // Tâm là khe giữa c và c + 1 (độ dài chẵn)
    }
    return s.substr(best_start, best_len);
}

static bool is_pal(const std::string &s) { return std::string(s.rbegin(), s.rend()) == s; }

int main() {
    std::cout << "babad -> " << longest_palindrome("babad") << ", cbbd -> " << longest_palindrome("cbbd") << '\n';
    assert(longest_palindrome("babad") == "bab" && longest_palindrome("cbbd") == "bb");
    assert(longest_palindrome("").empty() && longest_palindrome("a") == "a");

    std::mt19937 rng(110);
    for (int t = 0; t < 500; ++t) {
        std::string s(rng() % 20, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 3);
        size_t best = 0;
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t j = i; j < s.size(); ++j)
                if (is_pal(s.substr(i, j - i + 1)) && j - i + 1 > best) best = j - i + 1;
        std::string got = longest_palindrome(s);
        assert(got.size() == best && is_pal(got) && s.find(got) != std::string::npos);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
