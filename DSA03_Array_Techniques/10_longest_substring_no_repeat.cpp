/**
 * @file 10_longest_substring_no_repeat.cpp
 * @brief Thuật toán 3.10 - Cửa sổ trượt kích thước thay đổi: chuỗi con dài nhất không có ký tự lặp lại.
 *
 * Đề bài    : Cho chuỗi s, tìm độ dài chuỗi con LIÊN TIẾP dài nhất mà mọi ký tự đều khác nhau.
 * Ý tưởng   : Cửa sổ [left, right]. Mở rộng right từng bước; nếu s[right] đã xuất hiện trong cửa sổ
 *             (vị trí cuối last[c] >= left) thì nhảy left tới last[c] + 1. Mỗi ký tự vào/ra tối đa 1 lần.
 *             Khuôn mẫu chung: "mở rộng bên phải, thu hẹp bên trái khi vi phạm điều kiện".
 * Độ phức tạp: O(N) thời gian | O(Σ) bộ nhớ với Σ = 256 ký tự
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_longest_substring_no_repeat.cpp -o longest_substring_no_repeat
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <string>

int longest_unique_substring(const std::string &s) {
    std::array<int, 256> last;
    last.fill(-1);
    int best = 0, left = 0;
    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        unsigned char c = static_cast<unsigned char>(s[right]); // unsigned: ký tự UTF-8 có byte > 127
        if (last[c] >= left) left = last[c] + 1;
        last[c] = right;
        best = std::max(best, right - left + 1);
    }
    return best;
}

int main() {
    std::cout << "\"abcabcbb\" -> " << longest_unique_substring("abcabcbb") << '\n';
    assert(longest_unique_substring("abcabcbb") == 3);
    assert(longest_unique_substring("bbbbb") == 1);
    assert(longest_unique_substring("pwwkew") == 3);
    assert(longest_unique_substring("") == 0);
    assert(longest_unique_substring("abba") == 2); // left không được lùi lại khi gặp 'a' lần 2

    std::mt19937 rng(50);
    for (int t = 0; t < 500; ++t) {
        std::string s(rng() % 30, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 5);
        int best = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            std::set<char> seen;
            for (size_t j = i; j < s.size() && seen.insert(s[j]).second; ++j)
                best = std::max(best, static_cast<int>(j - i + 1));
        }
        assert(longest_unique_substring(s) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
