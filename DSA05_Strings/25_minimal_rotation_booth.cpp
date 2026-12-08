/**
 * @file 25_minimal_rotation_booth.cpp
 * @brief Thuật toán 5.25 - Phép xoay nhỏ nhất theo thứ tự từ điển (Lexicographically Minimal Rotation) trong O(N).
 *
 * Đề bài    : Trong mọi phép xoay của s, tìm phép xoay nhỏ nhất. "bbaaccaadd" -> "aaccaaddbb".
 *             Ứng dụng: dạng chuẩn (canonical form) của chuỗi vòng/vòng cổ (necklace) để so sánh nhanh,
 *             ví dụ kiểm tra hai vòng tròn hạt có giống nhau sau khi xoay không.
 * Ý tưởng   : Thuật toán hai con trỏ (biến thể đơn giản của Booth): i, j là hai ứng viên vị trí bắt đầu,
 *             k là độ dài phần đã so khớp. So s[(i+k) % n] với s[(j+k) % n]:
 *             - Bằng nhau: k++.
 *             - Ứng viên i thua: mọi vị trí i..i+k cũng không thể tốt nhất -> i = i + k + 1. Tương tự với j.
 *             Mỗi bước loại ít nhất k + 1 ứng viên -> O(N).
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ (cách thử mọi phép xoay tốn O(N^2))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 25_minimal_rotation_booth.cpp -o minimal_rotation
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>

size_t min_rotation_index(const std::string &s) {
    const size_t n = s.size();
    size_t i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) { ++k; continue; }
        if (a > b) i += k + 1;
        else j += k + 1;
        if (i == j) ++j;
        k = 0;
    }
    return std::min(i, j);
}

std::string min_rotation(const std::string &s) {
    if (s.empty()) return s;
    size_t p = min_rotation_index(s);
    return s.substr(p) + s.substr(0, p);
}

int main() {
    std::cout << "bbaaccaadd -> " << min_rotation("bbaaccaadd") << '\n';
    assert(min_rotation("bbaaccaadd") == "aaccaaddbb");
    assert(min_rotation("cba") == "acb" && min_rotation("aaaa") == "aaaa");
    // Hai vòng hạt giống nhau sau khi xoay <=> cùng dạng chuẩn
    assert(min_rotation("rgbrb") == min_rotation("brbrg"));

    std::mt19937 rng(125);
    for (int t = 0; t < 2000; ++t) {
        std::string s(1 + rng() % 12, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        std::string best = s;
        for (size_t k = 0; k < s.size(); ++k) best = std::min(best, s.substr(k) + s.substr(0, k));
        assert(min_rotation(s) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
