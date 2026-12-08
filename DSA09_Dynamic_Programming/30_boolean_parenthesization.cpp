/**
 * @file 30_boolean_parenthesization.cpp
 * @brief Thuật toán 9.30 - Đếm số cách đặt ngoặc để biểu thức logic cho kết quả TRUE.
 *
 * Đề bài    : Biểu thức gồm T/F xen kẽ toán tử & | ^, ví dụ "T|F&T^F". Có bao nhiêu cách đặt ngoặc
 *             cho ra True? (Tổng số cách đặt ngoặc là số Catalan.)
 * Ý tưởng   : DP khoảng trên các toán hạng: T[i][j] / F[i][j] = số cách đoạn i..j ra True / False.
 *             Chọn toán tử ở vị trí k làm phép tính CUỐI CÙNG, kết hợp số cách của hai bên:
 *               &: True khi cả hai True;  |: False khi cả hai False;  ^: True khi hai bên khác nhau.
 *             Cùng khuôn mẫu với Matrix Chain (bài 9.26), chỉ khác là ĐẾM thay vì min.
 * Độ phức tạp: O(n^3) với n toán hạng
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 30_boolean_parenthesization.cpp -o boolean_parenthesization
 */

#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

long long count_true(const std::string &expr) {
    std::vector<bool> val;
    std::vector<char> ops;
    for (size_t i = 0; i < expr.size(); ++i) (i % 2 == 0) ? val.push_back(expr[i] == 'T') : ops.push_back(expr[i]);
    const int n = static_cast<int>(val.size());
    std::vector<std::vector<long long>> T(n, std::vector<long long>(n, 0)), F = T;
    for (int i = 0; i < n; ++i) { T[i][i] = val[i]; F[i][i] = !val[i]; }
    for (int len = 2; len <= n; ++len)
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            for (int k = i; k < j; ++k) { // ops[k] nằm giữa toán hạng k và k+1
                long long lt = T[i][k], lf = F[i][k], rt = T[k + 1][j], rf = F[k + 1][j];
                long long total = (lt + lf) * (rt + rf);
                long long t = 0;
                switch (ops[k]) {
                    case '&': t = lt * rt; break;
                    case '|': t = total - lf * rf; break;
                    case '^': t = lt * rf + lf * rt; break;
                }
                T[i][j] += t;
                F[i][j] += total - t;
            }
        }
    return T[0][n - 1];
}

// Đệ quy vét cạn: trả về (số cách True, số cách False)
static std::pair<long long, long long> brute(const std::string &e, int i, int j) {
    if (i == j) return {e[i] == 'T', e[i] == 'F'};
    long long t = 0, f = 0;
    for (int k = i + 1; k < j; k += 2) {
        auto [lt, lf] = brute(e, i, k - 1);
        auto [rt, rf] = brute(e, k + 1, j);
        long long tt = e[k] == '&' ? lt * rt : e[k] == '|' ? (lt + lf) * (rt + rf) - lf * rf : lt * rf + lf * rt;
        t += tt;
        f += (lt + lf) * (rt + rf) - tt;
    }
    return {t, f};
}

int main() {
    std::cout << "\"T|F&T^F\" co " << count_true("T|F&T^F") << " cach dat ngoac cho True\n";
    assert(count_true("T|T&F^T") == 4 && count_true("T^F|F") == 2 && count_true("T") == 1);
    for (const std::string e : {"T|F&T^F", "T&F^T|F&T", "F^F^F^T|T", "T|T|T|T|T|T"})
        assert(count_true(e) == brute(e, 0, static_cast<int>(e.size()) - 1).first);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
