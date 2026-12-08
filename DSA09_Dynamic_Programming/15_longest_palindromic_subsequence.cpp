/**
 * @file 15_longest_palindromic_subsequence.cpp
 * @brief Thuật toán 9.15 - Dãy con đối xứng dài nhất (LPS) và số ký tự ít nhất cần chèn để thành palindrome.
 *
 * Đề bài    : (a) "bbbab" -> LPS = "bbbb" dài 4 (dãy con, không cần liên tiếp).
 *             (b) Chèn ít nhất bao nhiêu ký tự (ở vị trí bất kỳ) để chuỗi thành palindrome? = N - LPS.
 * Ý tưởng   : DP trên KHOẢNG: dp[i][j] = LPS của s[i..j].
 *             s[i] == s[j] -> dp[i+1][j-1] + 2;  ngược lại max(dp[i+1][j], dp[i][j-1]).
 *             Duyệt theo độ dài đoạn tăng dần (hoặc i giảm dần) để dp[i+1][...] đã có.
 *             Cách khác: LPS(s) = LCS(s, reverse(s)).
 * Độ phức tạp: O(N^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_longest_palindromic_subsequence.cpp -o lps
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

int lps(const std::string &s) {
    const int n = static_cast<int>(s.size());
    if (n == 0) return 0;
    std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));
    for (int i = n - 1; i >= 0; --i) {
        dp[i][i] = 1;
        for (int j = i + 1; j < n; ++j)
            dp[i][j] = (s[i] == s[j]) ? dp[i + 1][j - 1] + 2 : std::max(dp[i + 1][j], dp[i][j - 1]);
    }
    return dp[0][n - 1];
}

int min_insertions(const std::string &s) { return static_cast<int>(s.size()) - lps(s); }

static int lcs(const std::string &a, const std::string &b) {
    std::vector<std::vector<int>> dp(a.size() + 1, std::vector<int>(b.size() + 1, 0));
    for (size_t i = 1; i <= a.size(); ++i)
        for (size_t j = 1; j <= b.size(); ++j)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : std::max(dp[i - 1][j], dp[i][j - 1]);
    return dp[a.size()][b.size()];
}

int main() {
    std::cout << "LPS(\"bbbab\") = " << lps("bbbab") << ", chen it nhat de \"mbadm\" doi xung: " << min_insertions("mbadm") << '\n';
    assert(lps("bbbab") == 4 && lps("cbbd") == 2 && min_insertions("mbadm") == 2 && min_insertions("zzazz") == 0);

    std::mt19937 rng(315);
    for (int t = 0; t < 500; ++t) {
        std::string s(rng() % 20, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 3);
        assert(lps(s) == lcs(s, std::string(s.rbegin(), s.rend())));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
