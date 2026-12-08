/**
 * @file 17_infix_to_postfix.cpp
 * @brief Thuật toán 4.17 - Chuyển biểu thức trung tố sang hậu tố (Shunting-yard của Dijkstra).
 *
 * Đề bài    : Chuyển "3 + 4 * (2 - 1) ^ 2" (trung tố, người đọc) sang "3 4 2 1 - 2 ^ * +" (hậu tố / RPN,
 *             máy tính dễ tính toán, không cần ngoặc).
 * Ý tưởng   : Duyệt từng token:
 *             - Số: đưa thẳng ra output.
 *             - '(' : push vào stack toán tử. ')' : pop ra output tới khi gặp '('.
 *             - Toán tử op: pop các toán tử ở đỉnh có độ ưu tiên CAO HƠN op, hoặc BẰNG op nếu op kết hợp TRÁI
 *               (+ - * /). '^' kết hợp PHẢI: 2^3^2 = 2^(3^2) nên không pop toán tử '^' bằng ưu tiên.
 *             Cuối cùng pop hết stack ra output.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_infix_to_postfix.cpp -o infix_to_postfix
 */

#include <cassert>
#include <cctype>
#include <iostream>
#include <stack>
#include <string>

static int precedence(char op) {
    switch (op) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        case '^': return 3;
        default: return 0;
    }
}

std::string infix_to_postfix(const std::string &expr) {
    std::string out;
    std::stack<char> ops;
    for (size_t i = 0; i < expr.size(); ++i) {
        char c = expr[i];
        if (std::isspace(static_cast<unsigned char>(c))) continue;
        if (std::isdigit(static_cast<unsigned char>(c))) {
            while (i < expr.size() && std::isdigit(static_cast<unsigned char>(expr[i]))) out += expr[i++];
            out += ' ';
            --i;
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (ops.top() != '(') { out += ops.top(); out += ' '; ops.pop(); }
            ops.pop(); // Bỏ '('
        } else {
            while (!ops.empty() && ops.top() != '(' &&
                   (precedence(ops.top()) > precedence(c) || (precedence(ops.top()) == precedence(c) && c != '^'))) {
                out += ops.top();
                out += ' ';
                ops.pop();
            }
            ops.push(c);
        }
    }
    while (!ops.empty()) { out += ops.top(); out += ' '; ops.pop(); }
    if (!out.empty()) out.pop_back(); // Bỏ dấu cách cuối
    return out;
}

int main() {
    std::string e = "3 + 4 * (2 - 1) ^ 2";
    std::cout << e << "  =>  " << infix_to_postfix(e) << '\n';
    assert(infix_to_postfix(e) == "3 4 2 1 - 2 ^ * +");
    assert(infix_to_postfix("10 - 4 - 3") == "10 4 - 3 -"); // Kết hợp trái: (10 - 4) - 3
    assert(infix_to_postfix("2 ^ 3 ^ 2") == "2 3 2 ^ ^");   // Kết hợp phải: 2 ^ (3 ^ 2)
    assert(infix_to_postfix("(1 + 2) * (3 + 4)") == "1 2 + 3 4 + *");
    assert(infix_to_postfix("100") == "100");
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
