/**
 * @file 20_count_distinct_substrings.cpp
 * @brief Thuật toán 5.20 - Đếm số chuỗi con PHÂN BIỆT bằng Suffix Array + LCP.
 *
 * Đề bài    : "abab" có các chuỗi con phân biệt: a, b, ab, ba, aba, bab, abab -> 7.
 * Ý tưởng   : Mỗi chuỗi con là TIỀN TỐ của một hậu tố. Duyệt hậu tố theo thứ tự trong sa:
 *             hậu tố sa[i] có (N - sa[i]) tiền tố, nhưng lcp[i] tiền tố đầu đã được đếm ở hậu tố sa[i - 1].
 *             => Kết quả = Σ (N - sa[i]) - Σ lcp[i] = N(N + 1)/2 - Σ lcp[i].
 * Độ phức tạp: O(N log^2 N) với SA đơn giản (O(N log N) với bài 18) | vét cạn bằng set tốn O(N^3)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_count_distinct_substrings.cpp -o count_distinct_substrings
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>

static std::vector<int> build_sa(const std::string &s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> sa(n), rank(n), tmp(n);
    std::iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; ++i) rank[i] = static_cast<unsigned char>(s[i]);
    for (int k = 1; n > 0; k <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rank[a] != rank[b]) return rank[a] < rank[b];
            return (a + k < n ? rank[a + k] : -1) < (b + k < n ? rank[b + k] : -1);
        };
        std::sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i) tmp[sa[i]] = tmp[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
        rank = tmp;
        if (rank[sa[n - 1]] == n - 1) break;
    }
    return sa;
}

static std::vector<int> kasai(const std::string &s, const std::vector<int> &sa) {
    const int n = static_cast<int>(s.size());
    std::vector<int> rank(n), lcp(n, 0);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    for (int i = 0, h = 0; i < n; ++i) {
        if (rank[i] == 0) { h = 0; continue; }
        int j = sa[rank[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
        lcp[rank[i]] = h;
        if (h > 0) --h;
    }
    return lcp;
}

long long count_distinct_substrings(const std::string &s) {
    long long n = static_cast<long long>(s.size());
    auto lcp = kasai(s, build_sa(s));
    return n * (n + 1) / 2 - std::accumulate(lcp.begin(), lcp.end(), 0LL);
}

int main() {
    std::cout << "abab -> " << count_distinct_substrings("abab") << " chuoi con phan biet\n";
    assert(count_distinct_substrings("abab") == 7);
    assert(count_distinct_substrings("aaaa") == 4 && count_distinct_substrings("abc") == 6);
    assert(count_distinct_substrings("") == 0);

    std::mt19937 rng(120);
    for (int t = 0; t < 300; ++t) {
        std::string s(rng() % 25, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 3);
        std::set<std::string> all;
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t len = 1; i + len <= s.size(); ++len) all.insert(s.substr(i, len));
        assert(count_distinct_substrings(s) == static_cast<long long>(all.size()));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
