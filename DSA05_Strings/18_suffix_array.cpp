/**
 * @file 18_suffix_array.cpp
 * @brief Thuật toán 5.18 - Mảng hậu tố (Suffix Array) bằng nhân đôi tiền tố O(N log N) và tìm mẫu O(M log N).
 *
 * Đề bài    : sa = thứ tự bắt đầu của các hậu tố khi sắp xếp theo từ điển.
 *             "banana": hậu tố đã sắp xếp a, ana, anana, banana, na, nana -> sa = [5, 3, 1, 0, 4, 2].
 * Ý tưởng   : Sắp các hậu tố theo 2^k ký tự đầu, k = 0, 1, 2, ...
 *             Biết thứ hạng (rank) theo 2^k ký tự, thì khóa so sánh theo 2^(k+1) ký tự của hậu tố i là
 *             cặp (rank[i], rank[i + 2^k]). Thêm '$' (nhỏ hơn mọi ký tự) và làm việc trên chuỗi vòng.
 *             Mỗi vòng sắp xếp cặp bằng Counting Sort hai lượt (Radix Sort) -> O(N) -> tổng O(N log N).
 *             Tìm mẫu: các hậu tố bắt đầu bằng P nằm liên tiếp trong sa -> Binary Search.
 * Độ phức tạp: Xây dựng O(N log N) | tìm mẫu O(M log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_suffix_array.cpp -o suffix_array
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

std::vector<int> suffix_array(const std::string &str) {
    std::string s = str + '\0'; // '\0' đóng vai '$', nhỏ hơn mọi ký tự
    const int n = static_cast<int>(s.size());
    std::vector<int> p(n), c(n), pn(n), cn(n), cnt(std::max(256, n), 0);
    for (char ch : s) ++cnt[static_cast<unsigned char>(ch)];
    for (int i = 1; i < 256; ++i) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; --i) p[--cnt[static_cast<unsigned char>(s[i])]] = i;
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (s[p[i]] != s[p[i - 1]]) ++classes;
        c[p[i]] = classes - 1;
    }
    for (int h = 0; (1 << h) < n; ++h) {
        int len = 1 << h;
        // Đã sắp theo nửa sau (rank[i + len]) bằng cách dịch p sang trái len vị trí
        for (int i = 0; i < n; ++i) pn[i] = ((p[i] - len) % n + n) % n;
        std::fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; ++i) ++cnt[c[pn[i]]];
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) p[--cnt[c[pn[i]]]] = pn[i]; // Sắp ổn định theo nửa đầu
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; ++i) {
            bool diff = c[p[i]] != c[p[i - 1]] || c[(p[i] + len) % n] != c[(p[i - 1] + len) % n];
            if (diff) ++classes;
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
    }
    p.erase(p.begin()); // Bỏ hậu tố "$"
    return p;
}

// Đếm số lần P xuất hiện trong s dùng mảng hậu tố
int count_occurrences(const std::string &s, const std::vector<int> &sa, const std::string &pat) {
    auto lo = std::lower_bound(sa.begin(), sa.end(), pat,
                               [&](int i, const std::string &p) { return s.compare(i, p.size(), p) < 0; });
    auto hi = std::upper_bound(sa.begin(), sa.end(), pat,
                               [&](const std::string &p, int i) { return s.compare(i, p.size(), p) > 0; });
    return static_cast<int>(hi - lo);
}

int main() {
    auto sa = suffix_array("banana");
    std::cout << "SA(\"banana\") = ";
    for (int x : sa) std::cout << x << ' ';
    std::cout << '\n';
    assert(sa == std::vector<int>({5, 3, 1, 0, 4, 2}));
    assert(count_occurrences("banana", sa, "ana") == 2 && count_occurrences("banana", sa, "nab") == 0);

    std::mt19937 rng(118);
    for (int t = 0; t < 300; ++t) {
        std::string s(1 + rng() % 40, 'a');
        for (char &ch : s) ch = static_cast<char>('a' + rng() % 3);
        std::vector<int> expected(s.size());
        std::iota(expected.begin(), expected.end(), 0);
        std::sort(expected.begin(), expected.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
        auto got = suffix_array(s);
        assert(got == expected);
        std::string pat(1 + rng() % 3, 'a');
        for (char &ch : pat) ch = static_cast<char>('a' + rng() % 3);
        int naive = 0;
        for (size_t i = 0; i + pat.size() <= s.size(); ++i) naive += s.compare(i, pat.size(), pat) == 0;
        assert(count_occurrences(s, got, pat) == naive);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
