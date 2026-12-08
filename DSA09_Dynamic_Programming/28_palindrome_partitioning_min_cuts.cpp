/**
 * @file 28_palindrome_partitioning_min_cuts.cpp
 * @brief Thuật toán 9.28 - Số lát cắt ít nhất để mọi đoạn đều là palindrome (Palindrome Partitioning II).
 *
 * Đề bài    : "aab" -> cắt 1 lần: "aa" | "b".
 * Ý tưởng   : Hai tầng DP:
 *             1) pal[i][j] = s[i..j] là palindrome: s[i] == s[j] && (j - i < 2 || pal[i+1][j-1]).
 *             2) cuts[j] = số lát cắt ít nhất cho s[0..j]: nếu s[0..j] là palindrome thì 0,
 *                ngược lại min(cuts[i-1] + 1) với mọi i mà s[i..j] là palindrome.
 *             Dùng bảng phụ để biến một kiểm tra O(N) thành O(1) là mẹo thường gặp.
 * Độ phức tạp: O(N^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 28_palindrome_partitioning_min_cuts.cpp -o palindrome_min_cuts
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

int min_cuts(const std::string &s) {
    const int n = static_cast<int>(s.size());
    if (n == 0) return 0;
    std::vector<std::vector<bool>> pal(n, std::vector<bool>(n, false));
    for (int i = n - 1; i >= 0; --i)
        for (int j = i; j < n; ++j) pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
    std::vector<int> cuts(n);
    for (int j = 0; j < n; ++j) {
        if (pal[0][j]) { cuts[j] = 0; continue; }
        cuts[j] = j; // Cắt sau mọi ký tự
        for (int i = 1; i <= j; ++i)
            if (pal[i][j]) cuts[j] = std::min(cuts[j], cuts[i - 1] + 1);
    }
    return cuts[n - 1];
}

static bool is_pal(const std::string &s, int i, int j) {
    while (i < j) if (s[i++] != s[j--]) return false;
    return true;
}

int main() {
    std::cout << "\"aab\" -> " << min_cuts("aab") << " lat cat, \"abccbc\" -> " << min_cuts("abccbc") << '\n';
    assert(min_cuts("aab") == 1 && min_cuts("a") == 0 && min_cuts("ab") == 1 && min_cuts("abccbc") == 2);

    std::mt19937 rng(328);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 12);
        std::string s(n, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 3);
        int best = n;
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) { // bit k = cắt sau ký tự k
            int start = 0, cuts = 0;
            bool ok = true;
            for (int k = 0; k < n && ok; ++k)
                if (k == n - 1 || (mask >> k & 1)) {
                    ok = is_pal(s, start, k);
                    start = k + 1;
                    if (k < n - 1) ++cuts;
                }
            if (ok) best = std::min(best, cuts);
        }
        assert(min_cuts(s) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
