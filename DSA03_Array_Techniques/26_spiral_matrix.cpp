/**
 * @file 26_spiral_matrix.cpp
 * @brief Thuật toán 3.26 - Duyệt ma trận xoắn ốc (Spiral Order) và sinh ma trận xoắn ốc.
 *
 * Đề bài    : (a) In các phần tử của ma trận R x C theo chiều kim đồng hồ từ ngoài vào trong.
 *             (b) Sinh ma trận N x N điền các số 1..N^2 theo hình xoắn ốc.
 * Ý tưởng   : Giữ 4 biên top, bottom, left, right. Mỗi vòng đi: trái->phải trên hàng top (rồi top++),
 *             trên->dưới cột right (right--), phải->trái hàng bottom (bottom--), dưới->trên cột left (left++).
 *             Kiểm tra lại top <= bottom và left <= right trước hai cạnh cuối để không lặp với ma trận dẹt.
 * Độ phức tạp: O(R * C)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 26_spiral_matrix.cpp -o spiral_matrix
 */

#include <cassert>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<int>>;

std::vector<int> spiral_order(const Matrix &m) {
    std::vector<int> res;
    if (m.empty()) return res;
    int top = 0, bottom = static_cast<int>(m.size()) - 1, left = 0, right = static_cast<int>(m[0].size()) - 1;
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; ++j) res.push_back(m[top][j]);
        ++top;
        for (int i = top; i <= bottom; ++i) res.push_back(m[i][right]);
        --right;
        if (top <= bottom) {
            for (int j = right; j >= left; --j) res.push_back(m[bottom][j]);
            --bottom;
        }
        if (left <= right) {
            for (int i = bottom; i >= top; --i) res.push_back(m[i][left]);
            ++left;
        }
    }
    return res;
}

Matrix generate_spiral(int n) {
    Matrix m(n, std::vector<int>(n));
    const int dr[] = {0, 1, 0, -1}, dc[] = {1, 0, -1, 0}; // phải, xuống, trái, lên
    int r = 0, c = 0, dir = 0;
    for (int v = 1; v <= n * n; ++v) {
        m[r][c] = v;
        int nr = r + dr[dir], nc = c + dc[dir];
        if (nr < 0 || nr >= n || nc < 0 || nc >= n || m[nr][nc] != 0) { // Gặp biên hoặc ô đã điền -> rẽ phải
            dir = (dir + 1) % 4;
            nr = r + dr[dir];
            nc = c + dc[dir];
        }
        r = nr;
        c = nc;
    }
    return m;
}

int main() {
    Matrix m = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    auto s = spiral_order(m);
    std::cout << "Xoan oc: ";
    for (int x : s) std::cout << x << ' ';
    std::cout << '\n';
    assert(s == std::vector<int>({1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7}));
    assert(spiral_order({{1}, {2}, {3}}) == std::vector<int>({1, 2, 3}));
    assert(spiral_order({{1, 2, 3}}) == std::vector<int>({1, 2, 3}));

    assert(generate_spiral(3) == Matrix({{1, 2, 3}, {8, 9, 4}, {7, 6, 5}}));
    for (int n = 1; n <= 8; ++n) { // Duyệt xoắn ốc ma trận xoắn ốc phải ra 1, 2, ..., n^2
        auto order = spiral_order(generate_spiral(n));
        for (int i = 0; i < n * n; ++i) assert(order[i] == i + 1);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
