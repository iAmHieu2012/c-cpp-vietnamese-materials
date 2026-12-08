/**
 * @file 13_longest_common_subsequence.cpp
 * @brief Thuật toán 9.13 - Dãy con chung dài nhất (LCS) có truy vết, ứng dụng trong lệnh diff.
 *
 * Đề bài    : "ABCBDAB" và "BDCABA" -> LCS dài 4 (ví dụ "BCBA"). Dãy con không cần liên tiếp.
 * Ý tưởng   : dp[i][j] = LCS của a[0..i) và b[0..j).
 *             a[i-1] == b[j-1] -> dp[i][j] = dp[i-1][j-1] + 1
 *             ngược lại        -> dp[i][j] = max(dp[i-1][j], dp[i][j-1])
 *             Truy vết từ dp[n][m] đi ngược. Lệnh diff/git diff dựa trên LCS giữa các DÒNG:
 *             dòng không thuộc LCS ở file cũ là '-', ở file mới là '+'.
 * Độ phức tạp: O(N * M) thời gian | O(N * M) bộ nhớ (chỉ độ dài thì O(min(N, M)) với 2 hàng)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_longest_common_subsequence.cpp -o lcs
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

template <typename Seq>
std::vector<std::vector<int>> lcs_table(const Seq &a, const Seq &b) {
    std::vector<std::vector<int>> dp(a.size() + 1, std::vector<int>(b.size() + 1, 0));
    for (size_t i = 1; i <= a.size(); ++i)
        for (size_t j = 1; j <= b.size(); ++j)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1 : std::max(dp[i - 1][j], dp[i][j - 1]);
    return dp;
}

std::string lcs(const std::string &a, const std::string &b) {
    auto dp = lcs_table(a, b);
    std::string out;
    for (size_t i = a.size(), j = b.size(); i > 0 && j > 0;) {
        if (a[i - 1] == b[j - 1]) { out += a[i - 1]; --i; --j; }
        else if (dp[i - 1][j] >= dp[i][j - 1]) --i;
        else --j;
    }
    std::reverse(out.begin(), out.end());
    return out;
}

// diff đơn giản giữa hai danh sách dòng
std::vector<std::string> diff(const std::vector<std::string> &old_lines, const std::vector<std::string> &new_lines) {
    auto dp = lcs_table(old_lines, new_lines);
    std::vector<std::string> out;
    size_t i = old_lines.size(), j = new_lines.size();
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && old_lines[i - 1] == new_lines[j - 1]) { out.push_back("  " + old_lines[--i]); --j; }
        else if (j > 0 && (i == 0 || dp[i][j - 1] >= dp[i - 1][j])) out.push_back("+ " + new_lines[--j]);
        else out.push_back("- " + old_lines[--i]);
    }
    std::reverse(out.begin(), out.end());
    return out;
}

static bool is_subseq(const std::string &s, const std::string &t) {
    size_t j = 0;
    for (char c : t) if (j < s.size() && s[j] == c) ++j;
    return j == s.size();
}

int main() {
    std::string r = lcs("ABCBDAB", "BDCABA");
    std::cout << "LCS = \"" << r << "\"\n";
    assert(r.size() == 4 && is_subseq(r, "ABCBDAB") && is_subseq(r, "BDCABA"));

    for (auto &line : diff({"int main() {", "  int x = 1;", "  return x;", "}"},
                           {"int main() {", "  int x = 2;", "  print(x);", "  return x;", "}"}))
        std::cout << line << '\n';

    std::mt19937 rng(313);
    for (int t = 0; t < 300; ++t) {
        std::string a(rng() % 10, 'a'), b(rng() % 10, 'a');
        for (char &c : a) c = static_cast<char>('a' + rng() % 3);
        for (char &c : b) c = static_cast<char>('a' + rng() % 3);
        size_t best = 0;
        for (int mask = 0; mask < (1 << a.size()); ++mask) {
            std::string sub;
            for (size_t i = 0; i < a.size(); ++i) if (mask >> i & 1) sub += a[i];
            if (sub.size() > best && is_subseq(sub, b)) best = sub.size();
        }
        std::string got = lcs(a, b);
        assert(got.size() == best && is_subseq(got, a) && is_subseq(got, b));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
