/**
 * @file 16_balanced_parentheses.cpp
 * @brief Thuật toán 4.16 - Kiểm tra dấu ngoặc hợp lệ và độ dài đoạn ngoặc hợp lệ dài nhất.
 *
 * Đề bài    : (a) Chuỗi gồm ()[]{} có hợp lệ không (mở/đóng đúng loại, đúng thứ tự)?
 *             (b) Chuỗi chỉ gồm '(' và ')': độ dài đoạn con hợp lệ dài nhất.
 * Ý tưởng   : (a) Gặp ngoặc mở thì push; gặp ngoặc đóng thì đỉnh stack phải là ngoặc mở cùng loại.
 *                 Cuối cùng stack phải rỗng.
 *             (b) Stack lưu CHỈ SỐ, đáy stack là "vị trí ngay trước đoạn hợp lệ hiện tại" (khởi tạo -1).
 *                 Gặp ')' thì pop; nếu stack rỗng thì vị trí này thành đáy mới, ngược lại độ dài = i - top.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_balanced_parentheses.cpp -o balanced_parentheses
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <stack>
#include <string>

bool is_valid(const std::string &s) {
    std::stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            char need = (c == ')') ? '(' : (c == ']') ? '[' : '{';
            if (st.empty() || st.top() != need) return false;
            st.pop();
        }
    }
    return st.empty();
}

int longest_valid(const std::string &s) {
    std::stack<int> st;
    st.push(-1);
    int best = 0;
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        if (s[i] == '(') {
            st.push(i);
        } else {
            st.pop();
            if (st.empty()) st.push(i); // ')' không ghép được -> đáy mới
            else best = std::max(best, i - st.top());
        }
    }
    return best;
}

static bool balanced_simple(const std::string &s) { // chỉ '(' ')'
    int depth = 0;
    for (char c : s) {
        depth += (c == '(') ? 1 : -1;
        if (depth < 0) return false;
    }
    return depth == 0;
}

int main() {
    std::cout << "\"{[()]}\" hop le? " << (is_valid("{[()]}") ? "co" : "khong") << '\n';
    assert(is_valid("()[]{}") && is_valid("{[()]}") && is_valid(""));
    assert(!is_valid("(]") && !is_valid("([)]") && !is_valid("((") && !is_valid(")"));
    std::cout << "Doan hop le dai nhat cua \")()())\": " << longest_valid(")()())") << '\n';
    assert(longest_valid(")()())") == 4 && longest_valid("(()") == 2 && longest_valid("") == 0);

    std::mt19937 rng(86);
    for (int t = 0; t < 500; ++t) {
        std::string s(rng() % 16, '(');
        for (char &c : s) c = (rng() % 2) ? '(' : ')';
        int best = 0;
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t j = i; j < s.size(); ++j)
                if (balanced_simple(s.substr(i, j - i + 1))) best = std::max(best, static_cast<int>(j - i + 1));
        assert(longest_valid(s) == best && is_valid(s) == balanced_simple(s));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
