/**
 * @file 05_longest_common_prefix.cpp
 * @brief Thuật toán 5.5 - Tiền tố chung dài nhất của nhiều chuỗi (Longest Common Prefix).
 *
 * Đề bài    : ["flower","flow","flight"] -> "fl".
 * Ý tưởng   : - So dọc (vertical scanning): xét ký tự thứ i của mọi chuỗi; dừng khi có chuỗi hết hoặc khác ký tự.
 *             - Mẹo sắp xếp: sau khi sắp xếp, LCP của cả tập = LCP của chuỗi ĐẦU và chuỗi CUỐI
 *               (hai chuỗi khác nhau nhiều nhất theo thứ tự từ điển).
 * Độ phức tạp: So dọc O(S) với S là tổng độ dài các chuỗi
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_longest_common_prefix.cpp -o longest_common_prefix
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::string lcp_vertical(const std::vector<std::string> &v) {
    if (v.empty()) return "";
    for (size_t i = 0; i < v[0].size(); ++i) {
        for (size_t k = 1; k < v.size(); ++k) {
            if (i >= v[k].size() || v[k][i] != v[0][i]) return v[0].substr(0, i);
        }
    }
    return v[0];
}

std::string lcp_sort(std::vector<std::string> v) {
    if (v.empty()) return "";
    std::sort(v.begin(), v.end());
    const std::string &a = v.front(), &b = v.back();
    size_t i = 0;
    while (i < a.size() && i < b.size() && a[i] == b[i]) ++i;
    return a.substr(0, i);
}

int main() {
    std::vector<std::string> v = {"flower", "flow", "flight"};
    std::cout << "LCP = \"" << lcp_vertical(v) << "\"\n";
    assert(lcp_vertical(v) == "fl" && lcp_sort(v) == "fl");
    assert(lcp_vertical({"dog", "racecar", "car"}).empty());
    assert(lcp_vertical({"abc"}) == "abc");

    std::mt19937 rng(105);
    for (int t = 0; t < 500; ++t) {
        std::vector<std::string> w(1 + rng() % 5);
        for (auto &s : w) {
            s.resize(rng() % 5);
            for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        }
        assert(lcp_vertical(w) == lcp_sort(w));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
