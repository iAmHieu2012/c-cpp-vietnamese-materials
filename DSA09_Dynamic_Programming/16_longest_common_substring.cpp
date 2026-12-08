/**
 * @file 16_longest_common_substring.cpp
 * @brief Thuật toán 9.16 - Chuỗi con CHUNG LIÊN TIẾP dài nhất (Longest Common Substring), khác với LCS.
 *
 * Đề bài    : "ABABC" và "BABCA" -> "BABC" dài 4. Chuỗi con phải LIÊN TIẾP (khác bài 9.13).
 * Ý tưởng   : dp[i][j] = độ dài hậu tố chung dài nhất của a[0..i) và b[0..j).
 *             a[i-1] == b[j-1] -> dp[i-1][j-1] + 1, ngược lại 0 (đứt mạch).
 *             Đáp án là max mọi ô (không phải ô cuối như LCS). Chỉ cần hàng trước -> O(M) bộ nhớ.
 *             (Suffix Automaton / Suffix Array giải được trong O(N + M).)
 * Độ phức tạp: O(N * M) thời gian | O(M) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_longest_common_substring.cpp -o longest_common_substring
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::string longest_common_substring(const std::string &a, const std::string &b) {
    std::vector<int> prev(b.size() + 1, 0), cur(b.size() + 1, 0);
    int best = 0;
    size_t end_a = 0;
    for (size_t i = 1; i <= a.size(); ++i) {
        for (size_t j = 1; j <= b.size(); ++j) {
            cur[j] = (a[i - 1] == b[j - 1]) ? prev[j - 1] + 1 : 0;
            if (cur[j] > best) { best = cur[j]; end_a = i; }
        }
        std::swap(prev, cur);
    }
    return a.substr(end_a - best, best);
}

int main() {
    std::string r = longest_common_substring("ABABC", "BABCA");
    std::cout << "Chuoi con chung lien tiep dai nhat: \"" << r << "\"\n";
    assert(r == "BABC");
    assert(longest_common_substring("abc", "xyz").empty());

    std::mt19937 rng(316);
    for (int t = 0; t < 300; ++t) {
        std::string a(rng() % 15, 'a'), b(rng() % 15, 'a');
        for (char &c : a) c = static_cast<char>('a' + rng() % 2);
        for (char &c : b) c = static_cast<char>('a' + rng() % 2);
        size_t best = 0;
        for (size_t i = 0; i < a.size(); ++i)
            for (size_t len = 1; i + len <= a.size(); ++len)
                if (b.find(a.substr(i, len)) != std::string::npos) best = std::max(best, len);
        std::string got = longest_common_substring(a, b);
        assert(got.size() == best && a.find(got) != std::string::npos && b.find(got) != std::string::npos);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
