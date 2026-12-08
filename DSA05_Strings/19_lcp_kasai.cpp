/**
 * @file 19_lcp_kasai.cpp
 * @brief Thuật toán 5.19 - Mảng LCP bằng thuật toán Kasai O(N) và chuỗi con lặp lại dài nhất.
 *
 * Đề bài    : lcp[i] = độ dài tiền tố chung dài nhất của hai hậu tố KỀ NHAU sa[i - 1] và sa[i].
 *             Ứng dụng: chuỗi con xuất hiện ít nhất hai lần dài nhất = max(lcp).
 * Ý tưởng   : Duyệt hậu tố theo thứ tự VỊ TRÍ trong chuỗi gốc (i = 0, 1, 2, ...), không theo sa.
 *             Nhận xét: nếu hậu tố i có LCP = h với hậu tố đứng trước nó trong sa, thì hậu tố i + 1 có LCP >= h - 1.
 *             Vì vậy h chỉ giảm tối đa 1 mỗi bước -> tổng số lần tăng h là O(N).
 * Độ phức tạp: O(N) (sau khi có mảng hậu tố)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_lcp_kasai.cpp -o lcp_kasai
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

// Mảng hậu tố đơn giản O(N log^2 N) để file tự chứa (bản O(N log N) xem bài 18)
std::vector<int> build_sa(const std::string &s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> sa(n), rank(n), tmp(n);
    std::iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; ++i) rank[i] = static_cast<unsigned char>(s[i]);
    for (int k = 1; n > 0; k <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rank[a] != rank[b]) return rank[a] < rank[b];
            int ra = a + k < n ? rank[a + k] : -1, rb = b + k < n ? rank[b + k] : -1;
            return ra < rb;
        };
        std::sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i) tmp[sa[i]] = tmp[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
        rank = tmp;
        if (rank[sa[n - 1]] == n - 1) break;
    }
    return sa;
}

std::vector<int> kasai(const std::string &s, const std::vector<int> &sa) {
    const int n = static_cast<int>(s.size());
    std::vector<int> rank(n), lcp(n, 0); // lcp[0] = 0 theo quy ước
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    for (int i = 0, h = 0; i < n; ++i) {
        if (rank[i] == 0) { h = 0; continue; }
        int j = sa[rank[i] - 1]; // Hậu tố đứng ngay trước trong sa
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
        lcp[rank[i]] = h;
        if (h > 0) --h;
    }
    return lcp;
}

std::string longest_repeated_substring(const std::string &s) {
    if (s.empty()) return "";
    auto sa = build_sa(s);
    auto lcp = kasai(s, sa);
    int best = static_cast<int>(std::max_element(lcp.begin(), lcp.end()) - lcp.begin());
    return s.substr(sa[best], lcp[best]);
}

int main() {
    std::string s = "banana";
    auto sa = build_sa(s);
    auto lcp = kasai(s, sa);
    std::cout << "LCP(\"banana\") = ";
    for (int x : lcp) std::cout << x << ' ';
    std::cout << "| lap lai dai nhat: " << longest_repeated_substring(s) << '\n';
    assert(lcp == std::vector<int>({0, 1, 3, 0, 0, 2})); // a | ana | anana | banana | na | nana
    assert(longest_repeated_substring("banana") == "ana");

    std::mt19937 rng(119);
    for (int t = 0; t < 300; ++t) {
        std::string x(1 + rng() % 30, 'a');
        for (char &c : x) c = static_cast<char>('a' + rng() % 2);
        auto sx = build_sa(x);
        auto lx = kasai(x, sx);
        for (size_t i = 1; i < x.size(); ++i) {
            int h = 0;
            while (sx[i] + h < static_cast<int>(x.size()) && sx[i - 1] + h < static_cast<int>(x.size()) &&
                   x[sx[i] + h] == x[sx[i - 1] + h]) ++h;
            assert(lx[i] == h);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
