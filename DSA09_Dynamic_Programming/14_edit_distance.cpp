/**
 * @file 14_edit_distance.cpp
 * @brief Thuật toán 9.14 - Khoảng cách chỉnh sửa Levenshtein (Edit Distance) có in các thao tác.
 *
 * Đề bài    : Số thao tác ít nhất (chèn, xóa, thay 1 ký tự) để biến chuỗi a thành chuỗi b.
 *             "horse" -> "ros" cần 3 thao tác. Ứng dụng: gợi ý sửa lỗi chính tả, so sánh DNA.
 * Ý tưởng   : dp[i][j] = khoảng cách giữa a[0..i) và b[0..j). dp[i][0] = i (xóa hết), dp[0][j] = j (chèn hết).
 *             a[i-1] == b[j-1] -> dp[i-1][j-1] (không tốn gì)
 *             ngược lại -> 1 + min(dp[i-1][j] (xóa a[i-1]), dp[i][j-1] (chèn b[j-1]), dp[i-1][j-1] (thay))
 * Độ phức tạp: O(N * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_edit_distance.cpp -o edit_distance
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

int edit_distance(const std::string &a, const std::string &b, std::vector<std::string> *ops = nullptr) {
    const size_t n = a.size(), m = b.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1));
    for (size_t i = 0; i <= n; ++i) dp[i][0] = static_cast<int>(i);
    for (size_t j = 0; j <= m; ++j) dp[0][j] = static_cast<int>(j);
    for (size_t i = 1; i <= n; ++i)
        for (size_t j = 1; j <= m; ++j)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1]
                                              : 1 + std::min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
    if (ops) {
        ops->clear();
        size_t i = n, j = m;
        while (i > 0 || j > 0) {
            if (i > 0 && j > 0 && a[i - 1] == b[j - 1]) { --i; --j; }
            else if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + 1) { ops->push_back(std::string("thay '") + a[i - 1] + "' -> '" + b[j - 1] + "'"); --i; --j; }
            else if (i > 0 && dp[i][j] == dp[i - 1][j] + 1) { ops->push_back(std::string("xoa '") + a[i - 1] + "'"); --i; }
            else { ops->push_back(std::string("chen '") + b[j - 1] + "'"); --j; }
        }
        std::reverse(ops->begin(), ops->end());
    }
    return dp[n][m];
}

int main() {
    std::vector<std::string> ops;
    int d = edit_distance("horse", "ros", &ops);
    std::cout << "horse -> ros: " << d << " thao tac\n";
    for (auto &o : ops) std::cout << "  " << o << '\n';
    assert(d == 3 && ops.size() == 3);
    assert(edit_distance("intention", "execution") == 5 && edit_distance("", "abc") == 3 && edit_distance("abc", "abc") == 0);
    assert(edit_distance("kitten", "sitting") == 3);

    // Gợi ý sửa chính tả: từ gần nhất trong từ điển
    std::vector<std::string> dict = {"algorithm", "logarithm", "rhythm", "altruism"};
    std::string typo = "algoritm", best;
    int best_d = 1 << 30;
    for (auto &w : dict) { int x = edit_distance(typo, w); if (x < best_d) { best_d = x; best = w; } }
    std::cout << "Ban co y la \"" << best << "\"? (khoang cach " << best_d << ")\n";
    assert(best == "algorithm" && best_d == 1);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
