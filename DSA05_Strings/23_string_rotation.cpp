/**
 * @file 23_string_rotation.cpp
 * @brief Thuật toán 5.23 - Kiểm tra một chuỗi có phải là phép xoay của chuỗi kia ("waterbottle" / "erbottlewat").
 *
 * Đề bài    : B có phải là A xoay vòng một số vị trí không? Nếu có, xoay bao nhiêu?
 * Ý tưởng   : Mọi phép xoay của A đều là chuỗi con độ dài |A| của A + A.
 *             -> B là phép xoay của A  <=>  |A| == |B| và B xuất hiện trong A + A.
 *             Dùng KMP để tìm, bảo đảm O(N) (std::string::find có thể O(N^2) ở trường hợp xấu).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 23_string_rotation.cpp -o string_rotation
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// Trả về k nhỏ nhất sao cho xoay TRÁI a đi k vị trí được b; -1 nếu không phải phép xoay
int rotation_offset(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return -1;
    if (a.empty()) return 0;
    std::vector<int> pi(b.size(), 0);
    for (size_t i = 1; i < b.size(); ++i) {
        int k = pi[i - 1];
        while (k > 0 && b[i] != b[k]) k = pi[k - 1];
        if (b[i] == b[k]) ++k;
        pi[i] = k;
    }
    std::string text = a + a;
    int j = 0;
    for (size_t i = 0; i + 1 < text.size(); ++i) { // Bỏ ký tự cuối: vị trí bắt đầu chỉ cần < |a|
        while (j > 0 && text[i] != b[j]) j = pi[j - 1];
        if (text[i] == b[j]) ++j;
        if (j == static_cast<int>(b.size())) return static_cast<int>(i + 1 - b.size());
    }
    return a == b ? 0 : -1;
}

int main() {
    std::cout << "waterbottle -> erbottlewat: xoay trai " << rotation_offset("waterbottle", "erbottlewat") << " vi tri\n";
    assert(rotation_offset("waterbottle", "erbottlewat") == 3);
    assert(rotation_offset("abc", "acb") == -1 && rotation_offset("aa", "aaa") == -1);
    assert(rotation_offset("a", "a") == 0);

    std::mt19937 rng(123);
    for (int t = 0; t < 1000; ++t) {
        std::string a(rng() % 10, 'a'), b;
        for (char &c : a) c = static_cast<char>('a' + rng() % 2);
        if (rng() % 2 && !a.empty()) { b = a; std::rotate(b.begin(), b.begin() + rng() % a.size(), b.end()); }
        else { b = std::string(a.size(), 'a'); for (char &c : b) c = static_cast<char>('a' + rng() % 2); }
        int expected = -1;
        for (size_t k = 0; k < std::max<size_t>(a.size(), 1); ++k) {
            std::string r = a;
            if (!a.empty()) std::rotate(r.begin(), r.begin() + k, r.end());
            if (r == b) { expected = static_cast<int>(k); break; }
        }
        assert(rotation_offset(a, b) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
