/**
 * @file 17_word_break.cpp
 * @brief Thuật toán 9.17 - Word Break: tách chuỗi thành các từ trong từ điển (kiểm tra và liệt kê mọi cách tách).
 *
 * Đề bài    : (a) "applepenapple" với từ điển {apple, pen} -> tách được. (b) Liệt kê mọi câu tách được.
 *             Ứng dụng: tách từ cho tiếng Nhật/Trung (không có dấu cách), gõ hashtag "#iloveyou".
 * Ý tưởng   : (a) ok[i] = s[0..i) tách được. ok[i] = OR ok[j] với s[j..i) thuộc từ điển. Chỉ cần thử j
 *                 trong phạm vi độ dài từ dài nhất.
 *             (b) Đệ quy có nhớ: sentences(i) = mọi câu tách s[i..n). Số câu có thể tăng theo cấp số mũ
 *                 ("aaaa...a" với từ điển {a, aa, aaa}), nên chỉ dùng khi đầu ra nhỏ.
 * Độ phức tạp: (a) O(N * L) phép tra từ điển, L = độ dài từ dài nhất
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_word_break.cpp -o word_break
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

bool word_break(const std::string &s, const std::unordered_set<std::string> &dict) {
    size_t max_len = 0;
    for (auto &w : dict) max_len = std::max(max_len, w.size());
    std::vector<bool> ok(s.size() + 1, false);
    ok[0] = true;
    for (size_t i = 1; i <= s.size(); ++i)
        for (size_t len = 1; len <= std::min(i, max_len) && !ok[i]; ++len)
            if (ok[i - len] && dict.count(s.substr(i - len, len))) ok[i] = true;
    return ok[s.size()];
}

static const std::vector<std::string> &sentences(size_t i, const std::string &s, const std::unordered_set<std::string> &dict,
                                                 std::unordered_map<size_t, std::vector<std::string>> &memo) {
    auto it = memo.find(i);
    if (it != memo.end()) return it->second;
    std::vector<std::string> res;
    if (i == s.size()) res.push_back("");
    for (size_t j = i + 1; j <= s.size(); ++j) {
        std::string w = s.substr(i, j - i);
        if (!dict.count(w)) continue;
        for (auto &rest : sentences(j, s, dict, memo)) res.push_back(rest.empty() ? w : w + " " + rest);
    }
    return memo[i] = res;
}

std::vector<std::string> word_break_all(const std::string &s, const std::unordered_set<std::string> &dict) {
    std::unordered_map<size_t, std::vector<std::string>> memo;
    auto r = sentences(0, s, dict, memo);
    std::sort(r.begin(), r.end());
    return r;
}

int main() {
    std::unordered_set<std::string> d = {"cat", "cats", "and", "sand", "dog"};
    auto all = word_break_all("catsanddog", d);
    std::cout << "Cac cach tach \"catsanddog\":\n";
    for (auto &x : all) std::cout << "  " << x << '\n';
    assert(all == std::vector<std::string>({"cat sand dog", "cats and dog"}));
    assert(word_break("applepenapple", {"apple", "pen"}) && !word_break("catsandog", d));
    assert(word_break_all("aaaa", {"a", "aa"}).size() == 5); // Số Fibonacci F(5)
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
