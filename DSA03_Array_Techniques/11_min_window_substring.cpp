/**
 * @file 11_min_window_substring.cpp
 * @brief Thuật toán 3.11 - Minimum Window Substring: đoạn ngắn nhất của s chứa mọi ký tự của t.
 *
 * Đề bài    : Tìm chuỗi con ngắn nhất của s chứa tất cả ký tự của t (tính cả số lần lặp). Không có thì "".
 * Ý tưởng   : need[c] = số ký tự c còn thiếu; missing = tổng số ký tự còn thiếu.
 *             - Mở rộng right: nếu need[s[right]] > 0 thì missing giảm. Luôn --need[s[right]] (có thể âm = thừa).
 *             - Khi missing == 0 (cửa sổ hợp lệ): co left hết mức có thể, cập nhật đáp án,
 *               rồi bỏ s[left] ra để cửa sổ lại thiếu và tiếp tục.
 * Độ phức tạp: O(|s| + |t|)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_min_window_substring.cpp -o min_window_substring
 */

#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <string>

std::string min_window(const std::string &s, const std::string &t) {
    std::array<int, 128> need{};
    for (char c : t) ++need[static_cast<unsigned char>(c)];
    int missing = static_cast<int>(t.size());
    size_t best_start = 0, best_len = std::string::npos, left = 0;
    for (size_t right = 0; right < s.size(); ++right) {
        if (need[static_cast<unsigned char>(s[right])]-- > 0) --missing;
        while (missing == 0) {
            if (right - left + 1 < best_len) { best_len = right - left + 1; best_start = left; }
            if (++need[static_cast<unsigned char>(s[left])] > 0) ++missing; // Bỏ s[left] làm cửa sổ thiếu
            ++left;
        }
    }
    return best_len == std::string::npos ? "" : s.substr(best_start, best_len);
}

static bool covers(const std::string &w, const std::string &t) {
    std::array<int, 128> cnt{};
    for (char c : w) ++cnt[static_cast<unsigned char>(c)];
    for (char c : t) if (--cnt[static_cast<unsigned char>(c)] < 0) return false;
    return true;
}

int main() {
    std::cout << "min_window(\"ADOBECODEBANC\", \"ABC\") = \"" << min_window("ADOBECODEBANC", "ABC") << "\"\n";
    assert(min_window("ADOBECODEBANC", "ABC") == "BANC");
    assert(min_window("a", "aa") == "");
    assert(min_window("aa", "aa") == "aa");

    std::mt19937 rng(51);
    for (int t = 0; t < 300; ++t) {
        std::string s(rng() % 25, 'a'), p(1 + rng() % 4, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 4);
        for (char &c : p) c = static_cast<char>('a' + rng() % 4);
        size_t best = std::string::npos;
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t j = i; j < s.size(); ++j)
                if (covers(s.substr(i, j - i + 1), p) && j - i + 1 < best) best = j - i + 1;
        std::string got = min_window(s, p);
        if (best == std::string::npos) assert(got.empty());
        else assert(got.size() == best && covers(got, p));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
