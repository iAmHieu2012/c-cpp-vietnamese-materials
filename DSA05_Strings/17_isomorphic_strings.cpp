/**
 * @file 17_isomorphic_strings.cpp
 * @brief Thuật toán 5.17 - Chuỗi đẳng cấu (Isomorphic) và Word Pattern: ánh xạ song ánh hai chiều.
 *
 * Đề bài    : (a) "egg" và "add" đẳng cấu: thay e->a, g->d. "foo"/"bar" thì không.
 *                 Mọi lần xuất hiện của một ký tự phải đổi thành CÙNG một ký tự, hai ký tự khác nhau
 *                 không được đổi thành cùng một ký tự.
 *             (b) Word Pattern: pattern "abba" khớp "dog cat cat dog".
 * Ý tưởng   : Cần ánh xạ là SONG ÁNH (một-một) -> phải kiểm tra CẢ HAI CHIỀU.
 *             Mẹo gọn: lưu "vị trí xuất hiện gần nhất" của mỗi ký tự ở cả hai chuỗi; tại mỗi i hai giá trị phải bằng nhau.
 * Bẫy       : Chỉ kiểm tra một chiều sẽ chấp nhận sai "ab" -> "aa".
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_isomorphic_strings.cpp -o isomorphic_strings
 */

#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

bool is_isomorphic(const std::string &s, const std::string &t) {
    if (s.size() != t.size()) return false;
    std::array<int, 256> last_s{}, last_t{}; // 0 = chưa gặp; lưu i + 1
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char a = static_cast<unsigned char>(s[i]), b = static_cast<unsigned char>(t[i]);
        if (last_s[a] != last_t[b]) return false;
        last_s[a] = last_t[b] = static_cast<int>(i + 1);
    }
    return true;
}

bool word_pattern(const std::string &pattern, const std::string &sentence) {
    std::istringstream in(sentence);
    std::vector<std::string> words;
    std::string w;
    while (in >> w) words.push_back(w);
    if (words.size() != pattern.size()) return false;
    std::unordered_map<char, std::string> p2w;
    std::unordered_map<std::string, char> w2p;
    for (size_t i = 0; i < words.size(); ++i) {
        auto [it1, new1] = p2w.emplace(pattern[i], words[i]);
        auto [it2, new2] = w2p.emplace(words[i], pattern[i]);
        if (it1->second != words[i] || it2->second != pattern[i]) return false;
    }
    return true;
}

int main() {
    std::cout << "egg/add: " << is_isomorphic("egg", "add") << ", foo/bar: " << is_isomorphic("foo", "bar") << '\n';
    assert(is_isomorphic("egg", "add") && is_isomorphic("paper", "title"));
    assert(!is_isomorphic("foo", "bar") && !is_isomorphic("ab", "aa") && !is_isomorphic("badc", "baba"));
    assert(word_pattern("abba", "dog cat cat dog") && !word_pattern("abba", "dog dog dog dog"));
    assert(!word_pattern("aaa", "dog cat dog"));

    std::mt19937 rng(117);
    for (int t = 0; t < 2000; ++t) {
        size_t n = rng() % 6;
        std::string s(n, 'a'), u(n, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 3);
        for (char &c : u) c = static_cast<char>('a' + rng() % 3);
        std::map<char, char> f, g;
        bool ok = true;
        for (size_t i = 0; i < n && ok; ++i) {
            if (f.count(s[i]) && f[s[i]] != u[i]) ok = false;
            if (g.count(u[i]) && g[u[i]] != s[i]) ok = false;
            f[s[i]] = u[i];
            g[u[i]] = s[i];
        }
        assert(is_isomorphic(s, u) == ok);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
