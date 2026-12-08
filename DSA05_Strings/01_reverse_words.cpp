/**
 * @file 01_reverse_words.cpp
 * @brief Thuật toán 5.1 - Đảo thứ tự các từ trong câu, chuẩn hóa khoảng trắng (tại chỗ, O(1) bộ nhớ phụ).
 *
 * Đề bài    : "  the sky   is blue " -> "blue is sky the" (bỏ khoảng trắng thừa ở đầu, cuối và giữa các từ).
 * Ý tưởng   : 1) Nén khoảng trắng bằng Two Pointers (giữ đúng một dấu cách giữa các từ).
 *             2) Đảo ngược cả chuỗi: "eulb si yks eht".
 *             3) Đảo ngược lại từng từ: "blue is sky the".
 *             Cùng ý tưởng 3 lần đảo với bài xoay mảng (nhóm 3, bài 22).
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ phụ (sửa trên chính chuỗi)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_reverse_words.cpp -o reverse_words
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::string reverse_words(std::string s) {
    // 1) Nén khoảng trắng
    size_t write = 0;
    for (size_t read = 0; read < s.size(); ++read) {
        if (s[read] == ' ') continue;
        if (write > 0) s[write++] = ' '; // Dấu cách ngăn cách với từ trước
        while (read < s.size() && s[read] != ' ') s[write++] = s[read++];
    }
    s.resize(write);
    // 2) Đảo cả chuỗi, 3) Đảo từng từ
    std::reverse(s.begin(), s.end());
    for (size_t i = 0; i < s.size();) {
        size_t j = s.find(' ', i);
        if (j == std::string::npos) j = s.size();
        std::reverse(s.begin() + i, s.begin() + j);
        i = j + 1;
    }
    return s;
}

// Cách "nhanh gọn" bằng stringstream (O(N) bộ nhớ) để đối chiếu
static std::string reverse_words_ss(const std::string &s) {
    std::istringstream in(s);
    std::vector<std::string> words;
    std::string w;
    while (in >> w) words.push_back(w);
    std::string out;
    for (auto it = words.rbegin(); it != words.rend(); ++it) out += (out.empty() ? "" : " ") + *it;
    return out;
}

int main() {
    std::cout << '"' << reverse_words("  the sky   is blue ") << "\"\n";
    assert(reverse_words("  the sky   is blue ") == "blue is sky the");
    assert(reverse_words("hello") == "hello" && reverse_words("   ").empty());
    for (const char *t : {"a good   example", " x y z ", "", "one"})
        assert(reverse_words(t) == reverse_words_ss(t));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
