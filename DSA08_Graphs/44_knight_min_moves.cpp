/**
 * @file 44_knight_min_moves.cpp
 * @brief Thuật toán 8.44 - Số nước đi ít nhất của quân Mã trên bàn cờ N x N (BFS 8 hướng).
 *
 * Đề bài    : Quân Mã đi hình chữ L. Từ ô (sr, sc) tới (tr, tc) cần ít nhất bao nhiêu nước?
 * Ý tưởng   : BFS với 8 hướng di chuyển {(±1, ±2), (±2, ±1)}. Mỗi ô là một đỉnh.
 *             Trên bàn cờ VÔ HẠN có công thức O(1), nhưng biên bàn cờ làm công thức phức tạp -> BFS an toàn.
 *             Bàn 8 x 8: Mã tới được mọi ô trong tối đa 6 nước.
 * Độ phức tạp: O(N^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 44_knight_min_moves.cpp -o knight_min_moves
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

std::vector<std::vector<int>> knight_distances(int n, int sr, int sc) {
    std::vector<std::vector<int>> d(n, std::vector<int>(n, -1));
    const int dr[] = {1, 1, -1, -1, 2, 2, -2, -2}, dc[] = {2, -2, 2, -2, 1, -1, 1, -1};
    std::queue<std::pair<int, int>> q;
    d[sr][sc] = 0;
    q.push({sr, sc});
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 8; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= n || nc < 0 || nc >= n || d[nr][nc] != -1) continue;
            d[nr][nc] = d[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return d;
}

int main() {
    auto d = knight_distances(8, 0, 0);
    std::cout << "Ma tu a1, so nuoc toi moi o:\n";
    for (int r = 7; r >= 0; --r) {
        std::cout << "  ";
        for (int c = 0; c < 8; ++c) std::cout << d[r][c] << ' ';
        std::cout << '\n';
    }
    int worst = 0;
    for (auto &row : d) worst = std::max(worst, *std::max_element(row.begin(), row.end()));
    assert(worst == 6 && d[7][7] == 6 && d[1][1] == 4 && d[1][2] == 1);
    assert(knight_distances(3, 0, 0)[1][1] == -1); // Bàn 3x3: Mã không bao giờ tới ô giữa
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
