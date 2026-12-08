/**
 * @file 18_wildcard_matching.cpp
 * @brief Thuật toán 9.18 - So khớp mẫu Wildcard: '?' khớp đúng 1 ký tự, '*' khớp chuỗi bất kỳ (kể cả rỗng).
 *
 * Đề bài    : "adceb" có khớp mẫu "*a*b" không? (Giống cách shell hiểu "*.cpp".)
 * Ý tưởng   : dp[i][j] = s[0..i) khớp p[0..j).
 *             p[j-1] == '*' -> dp[i][j-1] ('*' khớp rỗng) OR dp[i-1][j] ('*' nuốt thêm s[i-1])
 *             p[j-1] == '?' hoặc bằng s[i-1] -> dp[i-1][j-1]
 *             Cơ sở: dp[0][j] = true khi p[0..j) toàn '*'.
 * Độ phức tạp: O(N * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_wildcard_matching.cpp -o wildcard_matching
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

bool wildcard_match(const std::string &s, const std::string &p) {
    const size_t n = s.size(), m = p.size();
    std::vector<std::vector<bool>> dp(n + 1, std::vector<bool>(m + 1, false));
    dp[0][0] = true;
    for (size_t j = 1; j <= m && p[j - 1] == '*'; ++j) dp[0][j] = true;
    for (size_t i = 1; i <= n; ++i)
        for (size_t j = 1; j <= m; ++j) {
            if (p[j - 1] == '*') dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
            else if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) dp[i][j] = dp[i - 1][j - 1];
        }
    return dp[n][m];
}

// Đệ quy vét cạn để đối chiếu
static bool brute(const std::string &s, size_t i, const std::string &p, size_t j) {
    if (j == p.size()) return i == s.size();
    if (p[j] == '*') {
        for (size_t k = i; k <= s.size(); ++k) if (brute(s, k, p, j + 1)) return true;
        return false;
    }
    return i < s.size() && (p[j] == '?' || p[j] == s[i]) && brute(s, i + 1, p, j + 1);
}

int main() {
    std::cout << "\"adceb\" ~ \"*a*b\": " << wildcard_match("adceb", "*a*b") << ", \"main.cpp\" ~ \"*.cpp\": "
              << wildcard_match("main.cpp", "*.cpp") << '\n';
    assert(wildcard_match("adceb", "*a*b") && !wildcard_match("acdcb", "a*c?b") && !wildcard_match("aa", "a"));
    assert(wildcard_match("", "***") && wildcard_match("main.cpp", "*.cpp") && !wildcard_match("main.c", "*.cpp"));

    std::mt19937 rng(318);
    const char pc[] = {'a', 'b', '?', '*'};
    for (int t = 0; t < 2000; ++t) {
        std::string s(rng() % 7, 'a'), p(rng() % 6, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        for (char &c : p) c = pc[rng() % 4];
        assert(wildcard_match(s, p) == brute(s, 0, p, 0));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
