/**
 * @file 23_max_rectangle_binary_matrix.cpp
 * @brief Thuật toán 9.23 - Hình chữ nhật lớn nhất toàn số 1 (Maximal Rectangle) = DP chiều cao + Monotonic Stack.
 *
 * Đề bài    : Ma trận nhị phân R x C, tìm diện tích hình chữ nhật lớn nhất chỉ chứa '1'.
 * Ý tưởng   : Coi mỗi hàng là ĐÁY của một biểu đồ cột: height[c] = số '1' liên tiếp kéo dài lên trên tính từ hàng hiện tại
 *             (DP: height[c] = ô là '1' ? height[c] + 1 : 0).
 *             Với mỗi hàng, giải "hình chữ nhật lớn nhất trong biểu đồ cột" bằng stack đơn điệu O(C) (nhóm 3, bài 18).
 *             Kết hợp hai kỹ thuật: DP để dựng dữ liệu, stack để trả lời từng hàng.
 * Độ phức tạp: O(R * C)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 23_max_rectangle_binary_matrix.cpp -o maximal_rectangle
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <stack>
#include <string>
#include <vector>

static int largest_in_histogram(const std::vector<int> &h) {
    std::stack<int> st;
    int best = 0, n = static_cast<int>(h.size());
    for (int i = 0; i <= n; ++i) {
        int cur = i == n ? 0 : h[i];
        while (!st.empty() && h[st.top()] >= cur) {
            int height = h[st.top()];
            st.pop();
            int left = st.empty() ? -1 : st.top();
            best = std::max(best, height * (i - left - 1));
        }
        st.push(i);
    }
    return best;
}

int maximal_rectangle(const std::vector<std::string> &m) {
    std::vector<int> height(m[0].size(), 0);
    int best = 0;
    for (const auto &row : m) {
        for (size_t c = 0; c < row.size(); ++c) height[c] = row[c] == '1' ? height[c] + 1 : 0;
        best = std::max(best, largest_in_histogram(height));
    }
    return best;
}

int main() {
    std::vector<std::string> m = {"10100", "10111", "11111", "10010"};
    std::cout << "Hinh chu nhat lon nhat toan 1: dien tich " << maximal_rectangle(m) << '\n';
    assert(maximal_rectangle(m) == 6);

    std::mt19937 rng(323);
    for (int t = 0; t < 300; ++t) {
        int R = 1 + static_cast<int>(rng() % 6), C = 1 + static_cast<int>(rng() % 6);
        std::vector<std::string> g(R, std::string(C, '0'));
        for (auto &row : g) for (char &ch : row) ch = (rng() % 4) ? '1' : '0';
        int best = 0;
        for (int r1 = 0; r1 < R; ++r1)
            for (int c1 = 0; c1 < C; ++c1)
                for (int r2 = r1; r2 < R; ++r2)
                    for (int c2 = c1; c2 < C; ++c2) {
                        bool all = true;
                        for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) all &= g[i][j] == '1';
                        if (all) best = std::max(best, (r2 - r1 + 1) * (c2 - c1 + 1));
                    }
        assert(maximal_rectangle(g) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
