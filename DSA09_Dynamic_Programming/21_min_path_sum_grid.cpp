/**
 * @file 21_min_path_sum_grid.cpp
 * @brief Thuật toán 9.21 - Tổng nhỏ nhất trên lưới (phải/xuống) có truy vết, và bài "Dungeon Game" (DP ngược).
 *
 * Đề bài    : (a) Đi từ góc trên trái tới góc dưới phải (chỉ phải/xuống), tổng các ô nhỏ nhất?
 *             (b) Dungeon Game: ô âm trừ máu, ô dương cộng máu; máu phải luôn >= 1. Máu ban đầu ít nhất là bao nhiêu?
 * Ý tưởng   : (a) dp[r][c] = grid[r][c] + min(dp[r-1][c], dp[r][c-1]).
 *             (b) DP XUÔI không được vì "máu tối thiểu" phụ thuộc vào TƯƠNG LAI. Làm ngược từ đích:
 *                 need[r][c] = max(1, min(need[r+1][c], need[r][c+1]) - grid[r][c]).
 *                 Chọn hướng tính DP (xuôi hay ngược) đúng là kỹ năng quan trọng.
 * Độ phức tạp: O(R * C)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 21_min_path_sum_grid.cpp -o min_path_sum
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

using Grid = std::vector<std::vector<int>>;

int min_path_sum(const Grid &g, std::vector<char> &moves) {
    const int R = static_cast<int>(g.size()), C = static_cast<int>(g[0].size());
    Grid dp(R, std::vector<int>(C));
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) {
            int best = (r == 0 && c == 0) ? 0 : INT_MAX;
            if (r > 0) best = std::min(best, dp[r - 1][c]);
            if (c > 0) best = std::min(best, dp[r][c - 1]);
            dp[r][c] = g[r][c] + best;
        }
    moves.clear();
    for (int r = R - 1, c = C - 1; r > 0 || c > 0;) {
        if (r > 0 && (c == 0 || dp[r - 1][c] <= dp[r][c - 1])) { moves.push_back('D'); --r; }
        else { moves.push_back('R'); --c; }
    }
    std::reverse(moves.begin(), moves.end());
    return dp[R - 1][C - 1];
}

int dungeon_min_hp(const Grid &g) {
    const int R = static_cast<int>(g.size()), C = static_cast<int>(g[0].size());
    Grid need(R + 1, std::vector<int>(C + 1, INT_MAX));
    need[R][C - 1] = need[R - 1][C] = 1; // "Ô ảo" sau đích
    for (int r = R - 1; r >= 0; --r)
        for (int c = C - 1; c >= 0; --c)
            need[r][c] = std::max(1, std::min(need[r + 1][c], need[r][c + 1]) - g[r][c]);
    return need[0][0];
}

int main() {
    std::vector<char> mv;
    int s = min_path_sum({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}, mv);
    std::cout << "Tong nho nhat = " << s << ", duong di: " << std::string(mv.begin(), mv.end()) << '\n';
    assert(s == 7 && std::string(mv.begin(), mv.end()) == "RRDD");
    int hp = dungeon_min_hp({{-2, -3, 3}, {-5, -10, 1}, {10, 30, -5}});
    std::cout << "Dungeon: mau ban dau it nhat = " << hp << '\n';
    assert(hp == 7);

    std::mt19937 rng(321);
    for (int t = 0; t < 300; ++t) {
        int R = 1 + static_cast<int>(rng() % 5), C = 1 + static_cast<int>(rng() % 5);
        Grid g(R, std::vector<int>(C));
        for (auto &row : g) for (int &x : row) x = static_cast<int>(rng() % 21) - 10;
        // Vét cạn mọi đường đi (tối đa C(8, 4) = 70 đường)
        int best_sum = INT_MAX, best_hp = INT_MAX;
        auto rec = [&](auto &&self, int r, int c, int sum, int low) -> void {
            sum += g[r][c];
            low = std::min(low, sum);
            if (r == R - 1 && c == C - 1) {
                best_sum = std::min(best_sum, sum);
                best_hp = std::min(best_hp, std::max(1, 1 - low));
                return;
            }
            if (r + 1 < R) self(self, r + 1, c, sum, low);
            if (c + 1 < C) self(self, r, c + 1, sum, low);
        };
        rec(rec, 0, 0, 0, INT_MAX);
        std::vector<char> m2;
        assert(min_path_sum(g, m2) == best_sum && dungeon_min_hp(g) == best_hp);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
