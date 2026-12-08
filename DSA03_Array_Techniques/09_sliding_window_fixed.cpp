/**
 * @file 09_sliding_window_fixed.cpp
 * @brief Thuật toán 3.9 - Cửa sổ trượt kích thước cố định: tổng lớn nhất của K phần tử liên tiếp, đếm anagram.
 *
 * Đề bài    : (a) Tìm tổng lớn nhất của một đoạn con độ dài đúng K.
 *             (b) Đếm số vị trí trong chuỗi s mà đoạn con dài |p| là hoán vị (anagram) của p.
 * Ý tưởng   : Khi cửa sổ dịch sang phải 1 ô: CỘNG phần tử mới vào, TRỪ phần tử vừa rời khỏi.
 *             Không cần tính lại cả cửa sổ -> mỗi bước O(1) (hoặc O(26) với bảng tần suất).
 * Độ phức tạp: O(N) thay vì O(N * K)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_sliding_window_fixed.cpp -o sliding_window_fixed
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <string>
#include <vector>

long long max_sum_k(const std::vector<int> &a, size_t k) {
    long long window = 0;
    for (size_t i = 0; i < k; ++i) window += a[i];
    long long best = window;
    for (size_t i = k; i < a.size(); ++i) {
        window += a[i] - a[i - k]; // Vào a[i], ra a[i - k]
        best = std::max(best, window);
    }
    return best;
}

int count_anagrams(const std::string &s, const std::string &p) {
    if (p.size() > s.size()) return 0;
    std::array<int, 26> need{}, have{};
    for (char c : p) ++need[c - 'a'];
    int count = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        ++have[s[i] - 'a'];
        if (i >= p.size()) --have[s[i - p.size()] - 'a'];
        if (i + 1 >= p.size() && have == need) ++count;
    }
    return count;
}

int main() {
    std::vector<int> a = {2, 1, 5, 1, 3, 2};
    std::cout << "Tong lon nhat cua 3 phan tu lien tiep: " << max_sum_k(a, 3) << '\n';
    assert(max_sum_k(a, 3) == 9); // 5 + 1 + 3
    std::cout << "So anagram cua \"abc\" trong \"cbaebabacd\": " << count_anagrams("cbaebabacd", "abc") << '\n';
    assert(count_anagrams("cbaebabacd", "abc") == 2 && count_anagrams("abab", "ab") == 3);

    std::mt19937 rng(49);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(1 + rng() % 40);
        for (int &x : v) x = static_cast<int>(rng() % 41) - 20;
        size_t k = 1 + rng() % v.size();
        long long best = LLONG_MIN;
        for (size_t i = 0; i + k <= v.size(); ++i) {
            long long s = 0;
            for (size_t j = i; j < i + k; ++j) s += v[j];
            best = std::max(best, s);
        }
        assert(max_sum_k(v, k) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
