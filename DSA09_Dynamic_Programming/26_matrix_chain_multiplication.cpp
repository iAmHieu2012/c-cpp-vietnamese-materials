/**
 * @file 26_matrix_chain_multiplication.cpp
 * @brief Thuật toán 9.26 - Nhân chuỗi ma trận (Matrix Chain Multiplication): đặt ngoặc tối ưu, DP khoảng.
 *
 * Đề bài    : Nhân A1 A2 ... An, Ai có kích thước d[i-1] x d[i]. Phép nhân có tính kết hợp nên kết quả giống nhau
 *             với mọi cách đặt ngoặc, nhưng SỐ PHÉP NHÂN vô hướng khác nhau rất nhiều. Tìm cách đặt ngoặc tốt nhất.
 *             Ví dụ 10x30, 30x5, 5x60: (AB)C tốn 4500, A(BC) tốn 27000.
 * Ý tưởng   : DP trên KHOẢNG: cost[i][j] = chi phí nhỏ nhất để nhân Ai..Aj.
 *             cost[i][j] = min over k in [i, j) của cost[i][k] + cost[k+1][j] + d[i-1] * d[k] * d[j].
 *             Duyệt theo độ dài khoảng tăng dần. split[i][j] = k tốt nhất để in cách đặt ngoặc.
 *             Khuôn mẫu "chọn điểm chia cuối cùng/đầu tiên trong khoảng" dùng cho bài 27, 28, 30 và Optimal BST.
 * Độ phức tạp: O(n^3)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 26_matrix_chain_multiplication.cpp -o matrix_chain
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <string>
#include <vector>

struct MCM {
    long long cost;
    std::string parens;
};

static std::string build(const std::vector<std::vector<int>> &split, int i, int j) {
    if (i == j) return "A" + std::to_string(i);
    return "(" + build(split, i, split[i][j]) + build(split, split[i][j] + 1, j) + ")";
}

MCM matrix_chain(const std::vector<int> &d) {
    const int n = static_cast<int>(d.size()) - 1; // số ma trận, đánh số 1..n
    std::vector<std::vector<long long>> cost(n + 1, std::vector<long long>(n + 1, 0));
    std::vector<std::vector<int>> split(n + 1, std::vector<int>(n + 1, 0));
    for (int len = 2; len <= n; ++len)
        for (int i = 1; i + len - 1 <= n; ++i) {
            int j = i + len - 1;
            cost[i][j] = LLONG_MAX;
            for (int k = i; k < j; ++k) {
                long long c = cost[i][k] + cost[k + 1][j] + 1LL * d[i - 1] * d[k] * d[j];
                if (c < cost[i][j]) { cost[i][j] = c; split[i][j] = k; }
            }
        }
    return {cost[1][n], build(split, 1, n)};
}

int main() {
    auto r = matrix_chain({10, 30, 5, 60});
    std::cout << "10x30, 30x5, 5x60: " << r.parens << " ton " << r.cost << " phep nhan\n";
    assert(r.cost == 4500 && r.parens == "((A1A2)A3)");
    auto r2 = matrix_chain({30, 35, 15, 5, 10, 20, 25}); // Ví dụ CLRS
    std::cout << "Vi du CLRS: " << r2.parens << " ton " << r2.cost << '\n';
    assert(r2.cost == 15125 && r2.parens == "((A1(A2A3))((A4A5)A6))");
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
