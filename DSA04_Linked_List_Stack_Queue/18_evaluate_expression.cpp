/**
 * @file 18_evaluate_expression.cpp
 * @brief Thuật toán 4.18 - Tính giá trị biểu thức: hậu tố (RPN) và trung tố trực tiếp bằng hai stack.
 *
 * Đề bài    : (a) Tính biểu thức hậu tố "3 4 + 2 *" = 14.
 *             (b) Tính biểu thức trung tố có + - * / và ngoặc, ví dụ "2 * (3 + 4) - 10 / 5" = 12 (chia nguyên).
 * Ý tưởng   : (a) Gặp số thì push; gặp toán tử thì pop b rồi pop a (THỨ TỰ quan trọng với - và /),
 *                 push a op b.
 *             (b) Kết hợp Shunting-yard với tính toán: một stack số, một stack toán tử. Mỗi khi phải pop toán tử
 *                 thì áp dụng ngay lên hai số trên đỉnh stack số.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_evaluate_expression.cpp -o evaluate_expression
 */

#include <cassert>
#include <cctype>
#include <iostream>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>

static long long apply(long long a, long long b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) throw std::domain_error("chia cho 0");
            return a / b;
    }
    throw std::invalid_argument("toan tu khong hop le");
}

long long eval_postfix(const std::string &expr) {
    std::istringstream in(expr);
    std::stack<long long> st;
    std::string tok;
    while (in >> tok) {
        if (tok.size() == 1 && std::string("+-*/").find(tok[0]) != std::string::npos) {
            long long b = st.top(); st.pop(); // Toán hạng PHẢI được pop trước
            long long a = st.top(); st.pop();
            st.push(apply(a, b, tok[0]));
        } else {
            st.push(std::stoll(tok));
        }
    }
    return st.top();
}

static int prec(char op) { return (op == '+' || op == '-') ? 1 : (op == '*' || op == '/') ? 2 : 0; }

long long eval_infix(const std::string &s) {
    std::stack<long long> nums;
    std::stack<char> ops;
    auto reduce = [&]() {
        long long b = nums.top(); nums.pop();
        long long a = nums.top(); nums.pop();
        nums.push(apply(a, b, ops.top()));
        ops.pop();
    };
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == ' ') continue;
        if (std::isdigit(static_cast<unsigned char>(c))) {
            long long v = 0;
            while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) v = v * 10 + (s[i++] - '0');
            nums.push(v);
            --i;
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (ops.top() != '(') reduce();
            ops.pop();
        } else {
            while (!ops.empty() && prec(ops.top()) >= prec(c)) reduce(); // Mọi toán tử ở đây kết hợp trái
            ops.push(c);
        }
    }
    while (!ops.empty()) reduce();
    return nums.top();
}

int main() {
    std::cout << "\"3 4 + 2 *\" = " << eval_postfix("3 4 + 2 *") << '\n';
    assert(eval_postfix("3 4 + 2 *") == 14);
    assert(eval_postfix("10 4 - 3 -") == 3);
    assert(eval_postfix("4 13 5 / +") == 6);
    std::cout << "\"2 * (3 + 4) - 10 / 5\" = " << eval_infix("2 * (3 + 4) - 10 / 5") << '\n';
    assert(eval_infix("2 * (3 + 4) - 10 / 5") == 12);
    assert(eval_infix("10 - 4 - 3") == 3);
    assert(eval_infix("((15))") == 15);
    assert(eval_infix("1 + 2 * 3 - 4 / 2") == 5);
    try {
        eval_infix("1 / (2 - 2)");
        assert(false);
    } catch (const std::domain_error &e) {
        std::cout << "Bat duoc loi: " << e.what() << '\n';
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
