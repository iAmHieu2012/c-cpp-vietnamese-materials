/**
 * @file 12_generate_parentheses.cpp
 * @brief Thuật toán 11.12 - Sinh mọi dãy n cặp ngoặc hợp lệ bằng quay lui có điều kiện.
 *
 * Đề bài    : n = 3 -> ((())), (()()), (())(), ()(()), ()()()
 * Ý tưởng   : Không sinh 2^(2n) chuỗi rồi lọc. Chỉ đi vào nhánh còn có thể hợp lệ:
 *             - được thêm '(' nếu số '(' đã dùng < n
 *             - được thêm ')' nếu số ')' < số '(' (luôn có ngoặc mở đang chờ đóng)
 *             Mọi lá của cây đệ quy đều là lời giải -> không lãng phí. Số lời giải là số Catalan C(n).
 * Độ phức tạp: O(n * C(n)) ~ O(4^n / sqrt(n))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_generate_parentheses.cpp -o generate_parentheses
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

static void gen(int n, int open, int close, std::string &cur, std::vector<std::string> &out) {
    if (static_cast<int>(cur.size()) == 2 * n) { out.push_back(cur); return; }
    if (open < n) { cur += '('; gen(n, open + 1, close, cur, out); cur.pop_back(); }
    if (close < open) { cur += ')'; gen(n, open, close + 1, cur, out); cur.pop_back(); }
}

std::vector<std::string> generate_parentheses(int n) {
    std::vector<std::string> out;
    std::string cur;
    gen(n, 0, 0, cur, out);
    return out;
}

int main() {
    auto r = generate_parentheses(3);
    std::cout << "n = 3:";
    for (auto &s : r) std::cout << ' ' << s;
    std::cout << '\n';
    assert(r == std::vector<std::string>({"((()))", "(()())", "(())()", "()(())", "()()()"}));
    const long long catalan[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796, 58786};
    for (int n = 0; n <= 11; ++n) {
        auto v = generate_parentheses(n);
        assert(static_cast<long long>(v.size()) == catalan[n]);
        for (auto &s : v) { // Mỗi chuỗi đều hợp lệ
            int depth = 0;
            for (char c : s) { depth += c == '(' ? 1 : -1; assert(depth >= 0); }
            assert(depth == 0);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
