/**
 * @file 23_decode_string.cpp
 * @brief Thuật toán 4.23 - Giải mã chuỗi lồng nhau "3[a2[c]]" -> "accaccacc" bằng stack.
 *
 * Đề bài    : Chuỗi mã hóa có dạng k[chuỗi] nghĩa là lặp chuỗi k lần; các khối có thể lồng nhau.
 * Ý tưởng   : Hai stack song song: số lần lặp và chuỗi đang xây dựng TRƯỚC dấu '['.
 *             - Chữ số: tích lũy k (k có thể nhiều chữ số, ví dụ 12[ab]).
 *             - '[' : lưu (k, chuỗi hiện tại) vào stack, bắt đầu chuỗi mới rỗng.
 *             - ']' : lấy ra (k, prev), chuỗi hiện tại = prev + k lần chuỗi hiện tại.
 *             - Chữ cái: nối vào chuỗi hiện tại.
 * Độ phức tạp: O(độ dài kết quả)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 23_decode_string.cpp -o decode_string
 */

#include <cassert>
#include <cctype>
#include <iostream>
#include <stack>
#include <string>

std::string decode_string(const std::string &s) {
    std::stack<int> counts;
    std::stack<std::string> prefixes;
    std::string cur;
    int k = 0;
    for (char c : s) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            k = k * 10 + (c - '0');
        } else if (c == '[') {
            counts.push(k);
            prefixes.push(cur);
            k = 0;
            cur.clear();
        } else if (c == ']') {
            std::string repeated;
            for (int i = 0; i < counts.top(); ++i) repeated += cur;
            cur = prefixes.top() + repeated;
            counts.pop();
            prefixes.pop();
        } else {
            cur += c;
        }
    }
    return cur;
}

int main() {
    std::cout << "3[a2[c]] -> " << decode_string("3[a2[c]]") << '\n';
    assert(decode_string("3[a]2[bc]") == "aaabcbc");
    assert(decode_string("3[a2[c]]") == "accaccacc");
    assert(decode_string("2[abc]3[cd]ef") == "abcabccdcdcdef");
    assert(decode_string("10[x]") == "xxxxxxxxxx");
    assert(decode_string("ab") == "ab");
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
