/**
 * @file 42_interleaving_strings.cpp
 * @brief Thuật toán 9.42 - Chuỗi đan xen (Interleaving String): s3 có được tạo bằng cách trộn s1 và s2 giữ thứ tự?
 *
 * Đề bài    : s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac" -> có. Ký tự lấy từ mỗi chuỗi giữ nguyên thứ tự tương đối.
 * Ý tưởng   : dp[i][j] = s3[0..i+j) là đan xen của s1[0..i) và s2[0..j).
 *             dp[i][j] = (dp[i-1][j] && s1[i-1] == s3[i+j-1]) || (dp[i][j-1] && s2[j-1] == s3[i+j-1]).
 *             Tham lam (cứ lấy từ s1 khi khớp) SAI khi cả hai chuỗi đều khớp ký tự hiện tại.
 *             Chỉ cần một hàng -> O(M) bộ nhớ.
 * Độ phức tạp: O(N * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 42_interleaving_strings.cpp -o interleaving_strings
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

bool is_interleave(const std::string &a, const std::string &b, const std::string &c) {
    if (a.size() + b.size() != c.size()) return false;
    std::vector<bool> dp(b.size() + 1, false);
    for (size_t i = 0; i <= a.size(); ++i)
        for (size_t j = 0; j <= b.size(); ++j) {
            if (i == 0 && j == 0) { dp[j] = true; continue; }
            bool from_a = i > 0 && dp[j] && a[i - 1] == c[i + j - 1];       // dp[j] đang là giá trị hàng i-1
            bool from_b = j > 0 && dp[j - 1] && b[j - 1] == c[i + j - 1];   // dp[j-1] đã là giá trị hàng i
            dp[j] = from_a || from_b;
        }
    return dp[b.size()];
}

static bool brute(const std::string &a, size_t i, const std::string &b, size_t j, const std::string &c) {
    if (i + j == c.size()) return i == a.size() && j == b.size();
    return (i < a.size() && a[i] == c[i + j] && brute(a, i + 1, b, j, c)) ||
           (j < b.size() && b[j] == c[i + j] && brute(a, i, b, j + 1, c));
}

int main() {
    std::cout << "aadbbcbcac: " << is_interleave("aabcc", "dbbca", "aadbbcbcac") << ", aadbbbaccc: "
              << is_interleave("aabcc", "dbbca", "aadbbbaccc") << '\n';
    assert(is_interleave("aabcc", "dbbca", "aadbbcbcac") && !is_interleave("aabcc", "dbbca", "aadbbbaccc"));
    assert(is_interleave("", "", ""));

    std::mt19937 rng(342);
    for (int t = 0; t < 2000; ++t) {
        std::string a(rng() % 5, 'a'), b(rng() % 5, 'a'), c(a.size() + b.size(), 'a');
        for (char &x : a) x = static_cast<char>('a' + rng() % 2);
        for (char &x : b) x = static_cast<char>('a' + rng() % 2);
        for (char &x : c) x = static_cast<char>('a' + rng() % 2);
        assert(is_interleave(a, b, c) == brute(a, 0, b, 0, c));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
