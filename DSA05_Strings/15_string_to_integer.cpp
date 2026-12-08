/**
 * @file 15_string_to_integer.cpp
 * @brief Thuật toán 5.15 - Tự cài đặt atoi an toàn: khoảng trắng, dấu, chữ số và chặn tràn số.
 *
 * Đề bài    : Chuyển chuỗi sang int 32-bit: bỏ khoảng trắng đầu, đọc dấu +/- tùy chọn, đọc các chữ số liên tiếp,
 *             dừng ở ký tự không phải số. Nếu vượt phạm vi thì kẹp (clamp) về INT_MAX / INT_MIN.
 * Ý tưởng   : Kiểm tra tràn TRƯỚC khi nhân: result > (INT_MAX - digit) / 10 thì result * 10 + digit sẽ tràn.
 *             Tích lũy theo số ÂM để biểu diễn được INT_MIN (vì |INT_MIN| = INT_MAX + 1).
 * Bẫy       : std::atoi gặp số tràn là Undefined Behavior; std::stoi ném std::out_of_range.
 *             Trong C++17 nên dùng std::from_chars (nhanh, không ném ngoại lệ, báo lỗi rõ ràng).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_string_to_integer.cpp -o string_to_integer
 */

#include <cassert>
#include <charconv>
#include <climits>
#include <iostream>
#include <string>

int my_atoi(const std::string &s) {
    size_t i = 0;
    while (i < s.size() && s[i] == ' ') ++i;
    bool negative = false;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) negative = (s[i++] == '-');
    int result = 0; // Luôn <= 0
    while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
        int digit = s[i++] - '0';
        if (result < (INT_MIN + digit) / 10) return negative ? INT_MIN : INT_MAX; // result*10 - digit < INT_MIN
        result = result * 10 - digit;
    }
    if (negative) return result;
    return result == INT_MIN ? INT_MAX : -result;
}

int main() {
    std::cout << "\"   -42abc\" -> " << my_atoi("   -42abc") << '\n';
    assert(my_atoi("42") == 42 && my_atoi("   -42abc") == -42 && my_atoi("words 987") == 0);
    assert(my_atoi("2147483647") == INT_MAX && my_atoi("2147483648") == INT_MAX);
    assert(my_atoi("-2147483648") == INT_MIN && my_atoi("-91283472332") == INT_MIN);
    assert(my_atoi("+1") == 1 && my_atoi("+-1") == 0 && my_atoi("") == 0 && my_atoi("00012") == 12);

    // std::from_chars: cách hiện đại, báo lỗi rõ ràng thay vì đoán
    const std::string big = "99999999999";
    int value = 0;
    auto [ptr, ec] = std::from_chars(big.data(), big.data() + big.size(), value);
    assert(ec == std::errc::result_out_of_range);
    (void)ptr;
    std::cout << "from_chars(\"99999999999\") bao loi result_out_of_range\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
