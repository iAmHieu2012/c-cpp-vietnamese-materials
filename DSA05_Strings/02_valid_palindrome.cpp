/**
 * @file 02_valid_palindrome.cpp
 * @brief Thuật toán 5.2 - Kiểm tra chuỗi đối xứng (chỉ xét chữ và số) và "đối xứng nếu xóa tối đa 1 ký tự".
 *
 * Đề bài    : (a) "A man, a plan, a canal: Panama" có đối xứng không khi bỏ ký tự không phải chữ/số
 *                 và không phân biệt hoa thường?
 *             (b) Có thể thành đối xứng bằng cách xóa TỐI ĐA một ký tự không?
 * Ý tưởng   : Hai con trỏ từ hai đầu tiến vào giữa, bỏ qua ký tự không hợp lệ.
 *             (b) Khi gặp cặp lệch s[l] != s[r] thì thử hai khả năng: bỏ s[l] hoặc bỏ s[r]
 *                 (mỗi khả năng kiểm tra đoạn còn lại có đối xứng không). Chỉ rẽ nhánh đúng một lần -> O(N).
 * Lưu ý     : Các hàm <cctype> phải nhận unsigned char, nếu không byte UTF-8 (> 127) gây Undefined Behavior.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_valid_palindrome.cpp -o valid_palindrome
 */

#include <cassert>
#include <cctype>
#include <iostream>
#include <string>

bool is_palindrome_alnum(const std::string &s) {
    size_t l = 0, r = s.empty() ? 0 : s.size() - 1;
    while (l < r) {
        unsigned char a = static_cast<unsigned char>(s[l]), b = static_cast<unsigned char>(s[r]);
        if (!std::isalnum(a)) { ++l; continue; }
        if (!std::isalnum(b)) { --r; continue; }
        if (std::tolower(a) != std::tolower(b)) return false;
        ++l;
        --r;
    }
    return true;
}

static bool is_pal_range(const std::string &s, size_t l, size_t r) { // [l, r] đóng
    while (l < r) if (s[l++] != s[r--]) return false;
    return true;
}

bool valid_palindrome_one_delete(const std::string &s) {
    if (s.empty()) return true;
    size_t l = 0, r = s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return is_pal_range(s, l + 1, r) || is_pal_range(s, l, r - 1);
        ++l;
        --r;
    }
    return true;
}

int main() {
    std::string t = "A man, a plan, a canal: Panama";
    std::cout << '"' << t << "\" doi xung? " << (is_palindrome_alnum(t) ? "co" : "khong") << '\n';
    assert(is_palindrome_alnum(t) && !is_palindrome_alnum("race a car") && is_palindrome_alnum(" "));
    assert(valid_palindrome_one_delete("aba") && valid_palindrome_one_delete("abca"));
    assert(!valid_palindrome_one_delete("abc"));
    assert(valid_palindrome_one_delete("deeee")); // xóa 'd'
    // Vét cạn: thử xóa từng ký tự
    for (const std::string s : {"ebcbbececabbacecbbcbe", "abccdba", "cbbcc", "abcdba", "a", ""}) {
        bool expected = is_pal_range(s, 0, s.empty() ? 0 : s.size() - 1);
        for (size_t i = 0; i < s.size() && !expected; ++i) {
            std::string u = s.substr(0, i) + s.substr(i + 1);
            expected = u.empty() || is_pal_range(u, 0, u.size() - 1);
        }
        assert(valid_palindrome_one_delete(s) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
