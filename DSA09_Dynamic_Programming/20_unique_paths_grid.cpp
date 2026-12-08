/**
 * @file 20_unique_paths_grid.cpp
 * @brief Thuật toán 9.20 - Đếm số đường đi trên lưới (chỉ sang phải / xuống), có vật cản.
 *
 * Đề bài    : Robot ở góc trên trái lưới R x C, mỗi bước sang phải hoặc xuống. Có bao nhiêu đường tới góc dưới phải?
 *             Ô có vật cản (1) không được đi vào.
 * Ý tưởng   : paths[r][c] = paths[r-1][c] + paths[r][c-1] (tới từ trên hoặc từ trái), ô cản = 0.
 *             Không có vật cản: đáp án = C(R + C - 2, R - 1) (chọn vị trí của R - 1 bước xuống) -> kiểm chứng.
 *             Chỉ cần một hàng: paths[c] += paths[c - 1].
 * Độ phức tạp: O(R * C) thời gian | O(C) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_unique_paths_grid.cpp -o unique_paths
 */

#include <cassert>
#include <iostream>
#include <vector>

long long unique_paths(const std::vector<std::vector<int>> &grid) {
    const size_t C = grid[0].size();
    std::vector<long long> paths(C, 0);
    paths[0] = grid[0][0] == 0 ? 1 : 0;
    for (const auto &row : grid)
        for (size_t c = 0; c < C; ++c) {
            if (row[c] == 1) paths[c] = 0;
            else if (c > 0) paths[c] += paths[c - 1]; // paths[c] cũ = từ trên xuống
        }
    return paths[C - 1];
}

static long long binom(int n, int k) {
    long long r = 1;
    for (int i = 1; i <= k; ++i) r = r * (n - k + i) / i; // Luôn chia hết
    return r;
}

int main() {
    std::vector<std::vector<int>> g = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
    std::cout << "Luoi 3x3 co vat can o giua: " << unique_paths(g) << " duong\n";
    assert(unique_paths(g) == 2);
    for (int R = 1; R <= 15; ++R)
        for (int C = 1; C <= 15; ++C)
            assert(unique_paths(std::vector<std::vector<int>>(R, std::vector<int>(C, 0))) == binom(R + C - 2, R - 1));
    assert(unique_paths({{1}}) == 0 && unique_paths({{0, 1}, {1, 0}}) == 0);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
