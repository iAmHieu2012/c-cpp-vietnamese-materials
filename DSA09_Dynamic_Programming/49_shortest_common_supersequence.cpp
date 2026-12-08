/**
 * @file 49_shortest_common_supersequence.cpp
 * @brief Thuật toán 9.49 - Chuỗi cha chung ngắn nhất (Shortest Common Supersequence) dựng từ bảng LCS.
 *
 * Đề bài    : Chuỗi ngắn nhất chứa cả a và b như DÃY CON. "abac" + "cab" -> "cabac" (dài 5).
 * Ý tưởng   : Độ dài = |a| + |b| - LCS(a, b) (ký tự chung chỉ cần viết một lần).
 *             Dựng chuỗi: truy vết bảng LCS từ cuối; ký tự bằng nhau thì viết một lần và đi chéo,
 *             ngược lại viết ký tự của phía có dp lớn hơn (phía còn "giữ" LCS) và lùi phía đó; hết một chuỗi thì
 *             chép nốt chuỗi kia.
 * Độ phức tạp: O(N * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 49_shortest_common_supersequence.cpp -o scs
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::string scs(const std::string &a, const std::string &b) {
    const size_t n = a.size(), m = b.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (size_t i = 1; i <= n; ++i)
        for (size_t j = 1; j <= m; ++j)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : std::max(dp[i - 1][j], dp[i][j - 1]);
    std::string out;
    size_t i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) { out += a[i - 1]; --i; --j; }
        else if (dp[i - 1][j] >= dp[i][j - 1]) out += a[--i];
        else out += b[--j];
    }
    while (i > 0) out += a[--i];
    while (j > 0) out += b[--j];
    std::reverse(out.begin(), out.end());
    return out;
}

static bool is_subseq(const std::string &s, const std::string &t) {
    size_t k = 0;
    for (char c : t) if (k < s.size() && s[k] == c) ++k;
    return k == s.size();
}

int main() {
    std::string r = scs("abac", "cab");
    std::cout << "SCS(\"abac\", \"cab\") = \"" << r << "\"\n";
    assert(r.size() == 5 && is_subseq("abac", r) && is_subseq("cab", r));

    std::mt19937 rng(349);
    for (int t = 0; t < 300; ++t) {
        std::string a(rng() % 6, 'a'), b(rng() % 6, 'a');
        for (char &c : a) c = static_cast<char>('a' + rng() % 2);
        for (char &c : b) c = static_cast<char>('a' + rng() % 2);
        std::string got = scs(a, b);
        assert(is_subseq(a, got) && is_subseq(b, got));
        // Không có chuỗi nào ngắn hơn: thử mọi chuỗi {a,b} độ dài nhỏ hơn
        for (size_t len = 0; len < got.size(); ++len)
            for (int mask = 0; mask < (1 << len); ++mask) {
                std::string s(len, 'a');
                for (size_t k = 0; k < len; ++k) if (mask >> k & 1) s[k] = 'b';
                assert(!(is_subseq(a, s) && is_subseq(b, s)));
            }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
