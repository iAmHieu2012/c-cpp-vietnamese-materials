/**
 * @file 19_regex_matching.cpp
 * @brief Thuật toán 9.19 - So khớp biểu thức chính quy đơn giản: '.' khớp 1 ký tự bất kỳ, 'x*' là 0 hoặc nhiều 'x'.
 *
 * Đề bài    : "aab" có khớp "c*a*b" không? (Có: c* = rỗng, a* = "aa", b.) Phải khớp TOÀN BỘ chuỗi.
 * Ý tưởng   : Khác wildcard: '*' gắn với KÝ TỰ ĐỨNG TRƯỚC nó.
 *             dp[i][j] = s[0..i) khớp p[0..j).
 *             p[j-1] == '*': bỏ cả cặp "x*" -> dp[i][j-2]; hoặc nếu x khớp s[i-1] thì "x*" nuốt thêm s[i-1] -> dp[i-1][j].
 *             ngược lại: (p[j-1] == '.' || p[j-1] == s[i-1]) && dp[i-1][j-1].
 * Độ phức tạp: O(N * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_regex_matching.cpp -o regex_matching
 */

#include <cassert>
#include <iostream>
#include <random>
#include <regex>
#include <string>
#include <vector>

bool regex_match_dp(const std::string &s, const std::string &p) {
    const size_t n = s.size(), m = p.size();
    std::vector<std::vector<bool>> dp(n + 1, std::vector<bool>(m + 1, false));
    dp[0][0] = true;
    auto match = [&](size_t i, size_t j) { return p[j - 1] == '.' || p[j - 1] == s[i - 1]; }; // ký tự p[j-1] khớp s[i-1]
    for (size_t i = 0; i <= n; ++i)
        for (size_t j = 1; j <= m; ++j) {
            if (p[j - 1] == '*') {
                dp[i][j] = (j >= 2 && dp[i][j - 2]) || (i > 0 && j >= 2 && match(i, j - 1) && dp[i - 1][j]);
            } else if (i > 0) {
                dp[i][j] = match(i, j) && dp[i - 1][j - 1];
            }
        }
    return dp[n][m];
}

int main() {
    std::cout << "\"aab\" ~ \"c*a*b\": " << regex_match_dp("aab", "c*a*b") << ", \"ab\" ~ \".*\": " << regex_match_dp("ab", ".*") << '\n';
    assert(regex_match_dp("aab", "c*a*b") && regex_match_dp("ab", ".*") && !regex_match_dp("aa", "a"));
    assert(!regex_match_dp("mississippi", "mis*is*p*.") && regex_match_dp("mississippi", "mis*is*ip*."));

    // Đối chiếu với std::regex (ECMAScript hiểu '.' và '*' cùng nghĩa)
    std::mt19937 rng(319);
    for (int t = 0; t < 2000; ++t) {
        std::string s(rng() % 6, 'a'), p;
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        for (int k = static_cast<int>(rng() % 4); k > 0; --k) { // Mẫu hợp lệ: mỗi '*' đứng sau một ký tự
            const char pc[] = {'a', 'b', '.'};
            p += pc[rng() % 3];
            if (rng() % 2) p += '*';
        }
        assert(regex_match_dp(s, p) == std::regex_match(s, std::regex(p)));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
