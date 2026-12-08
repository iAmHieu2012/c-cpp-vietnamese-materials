/**
 * @file 33_expression_tree.cpp
 * @brief Thuật toán 6.33 - Cây biểu thức (Expression Tree): dựng từ hậu tố, tính giá trị, in trung tố có ngoặc.
 *
 * Đề bài    : Từ biểu thức hậu tố "3 4 + 2 *", dựng cây biểu thức; tính giá trị; in lại dạng trung tố "((3 + 4) * 2)".
 * Ý tưởng   : Lá là toán hạng, nút trong là toán tử. Dựng bằng stack: gặp số thì push lá; gặp toán tử thì pop
 *             phải rồi pop trái, tạo nút mới và push lại.
 *             - Tính giá trị = duyệt Postorder (tính hai con trước, rồi áp dụng toán tử).
 *             - In trung tố = duyệt Inorder (thêm ngoặc quanh mỗi nút trong).
 *             - In tiền tố (Ba Lan) = duyệt Preorder.
 *             Trình biên dịch dựng đúng cấu trúc này (Abstract Syntax Tree) sau bước phân tích cú pháp.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 33_expression_tree.cpp -o expression_tree
 */

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stack>
#include <string>

struct Expr {
    std::string token; // số hoặc toán tử
    std::unique_ptr<Expr> left, right;
};

std::unique_ptr<Expr> from_postfix(const std::string &s) {
    std::istringstream in(s);
    std::stack<std::unique_ptr<Expr>> st;
    std::string tok;
    while (in >> tok) {
        auto node = std::make_unique<Expr>();
        node->token = tok;
        if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
            node->right = std::move(st.top()); st.pop();
            node->left = std::move(st.top()); st.pop();
        }
        st.push(std::move(node));
    }
    return std::move(st.top());
}

long long evaluate(const Expr *e) {
    if (!e->left) return std::stoll(e->token);
    long long a = evaluate(e->left.get()), b = evaluate(e->right.get());
    switch (e->token[0]) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        default: return a / b;
    }
}

std::string to_infix(const Expr *e) {
    if (!e->left) return e->token;
    return "(" + to_infix(e->left.get()) + " " + e->token + " " + to_infix(e->right.get()) + ")";
}

std::string to_prefix(const Expr *e) {
    if (!e->left) return e->token;
    return e->token + " " + to_prefix(e->left.get()) + " " + to_prefix(e->right.get());
}

int main() {
    auto tree = from_postfix("3 4 + 2 * 7 /");
    std::cout << "Trung to: " << to_infix(tree.get()) << " = " << evaluate(tree.get()) << '\n';
    std::cout << "Tien to : " << to_prefix(tree.get()) << '\n';
    assert(to_infix(tree.get()) == "(((3 + 4) * 2) / 7)");
    assert(to_prefix(tree.get()) == "/ * + 3 4 2 7");
    assert(evaluate(tree.get()) == 2);
    assert(evaluate(from_postfix("5 1 2 + 4 * + 3 -").get()) == 14);
    std::cout << "Tat ca test deu PASS\n"; // unique_ptr tự giải phóng toàn bộ cây
    return 0;
}
