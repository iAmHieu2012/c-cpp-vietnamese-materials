/**
 * @file 04_lyndon_duval.cpp
 * @brief Thuật toán 16.4 - Phân tích Lyndon bằng thuật toán Duval O(N) và phép xoay nhỏ nhất suy ra từ nó.
 *
 * Đề bài    : (a) Từ Lyndon là chuỗi NHỎ HƠN NGHIÊM NGẶT mọi phép xoay của nó (ví dụ "aab", "ab"; "aba" thì không).
 *                 Định lý Chen-Fox-Lyndon: mọi chuỗi phân tích DUY NHẤT thành w1 w2 ... wk với các wi là từ Lyndon
 *                 và w1 >= w2 >= ... >= wk (theo thứ tự từ điển). Tìm phân tích đó.
 *             (b) Phép xoay nhỏ nhất của s (cách khác bài Booth, nhóm 5 bài 25).
 * Ý tưởng   : Duval duyệt với ba con trỏ i (đầu phần chưa xử lý), j, k: duy trì s[i..j) có dạng w^m w' (w là từ Lyndon, w'
 *             là tiền tố của w). So s[k] với s[j]: bằng thì tiếp tục chu kỳ, lớn hơn thì cả đoạn gộp thành một từ Lyndon
 *             dài hơn, nhỏ hơn thì xuất các bản sao w và bắt đầu lại.
 *             (b) Chạy Duval trên s + s; từ Lyndon cuối cùng bắt đầu trước vị trí N chính là điểm bắt đầu phép xoay nhỏ nhất.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_lyndon_duval.cpp -o lyndon_duval
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::vector<std::string> lyndon_factorization(const std::string &s) {
    std::vector<std::string> out;
    size_t n = s.size(), i = 0;
    while (i < n) {
        size_t j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            k = (s[k] < s[j]) ? i : k + 1;
            ++j;
        }
        while (i <= k) { // Xuất các bản sao của từ Lyndon độ dài j - k
            out.push_back(s.substr(i, j - k));
            i += j - k;
        }
    }
    return out;
}

size_t min_rotation_start(const std::string &s) {
    std::string t = s + s;
    size_t n = s.size(), i = 0, ans = 0;
    while (i < n) {
        ans = i;
        size_t j = i + 1, k = i;
        while (j < 2 * n && t[k] <= t[j]) {
            k = (t[k] < t[j]) ? i : k + 1;
            ++j;
        }
        while (i <= k) i += j - k;
    }
    return ans;
}

static bool is_lyndon(const std::string &w) {
    for (size_t r = 1; r < w.size(); ++r)
        if (!(w < w.substr(r) + w.substr(0, r))) return false;
    return !w.empty();
}

int main() {
    auto f = lyndon_factorization("abaabaab");
    std::cout << "Phan tich Lyndon cua \"abaabaab\":";
    for (auto &w : f) std::cout << ' ' << w;
    std::cout << '\n';
    assert(f == std::vector<std::string>({"ab", "aab", "aab"}));

    std::mt19937 rng(1604);
    for (int t = 0; t < 2000; ++t) {
        std::string s(1 + rng() % 14, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 3);
        auto fac = lyndon_factorization(s);
        std::string joined;
        for (size_t i = 0; i < fac.size(); ++i) {
            joined += fac[i];
            assert(is_lyndon(fac[i]));
            if (i) assert(fac[i - 1] >= fac[i]); // Không tăng
        }
        assert(joined == s);
        std::string best = s;
        for (size_t k = 0; k < s.size(); ++k) best = std::min(best, s.substr(k) + s.substr(0, k));
        size_t st = min_rotation_start(s);
        assert(s.substr(st) + s.substr(0, st) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
