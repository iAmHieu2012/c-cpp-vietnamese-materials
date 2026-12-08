/**
 * @file 12_multi_source_bfs.cpp
 * @brief Thuật toán 8.12 - BFS nhiều nguồn: "Cam thối" và khoảng cách tới ô 0 gần nhất.
 *
 * Đề bài    : (a) Rotting Oranges: 2 = cam thối, 1 = cam tươi, 0 = trống. Mỗi phút cam thối làm thối cam kề.
 *                 Sau bao nhiêu phút mọi quả đều thối (-1 nếu không thể)?
 *             (b) 01 Matrix: với mỗi ô, khoảng cách tới ô có giá trị 0 GẦN NHẤT.
 * Ý tưởng   : Đưa TẤT CẢ nguồn vào hàng đợi ngay từ đầu với khoảng cách 0, rồi BFS như thường.
 *             Tương đương thêm một "siêu nguồn" nối tới mọi nguồn bằng cạnh 0.
 *             Làm từng BFS riêng cho mỗi nguồn sẽ tốn O(K * R * C).
 * Độ phức tạp: O(R * C)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_multi_source_bfs.cpp -o multi_source_bfs
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

using Grid = std::vector<std::vector<int>>;
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

Grid multi_source_dist(const Grid &g, int source_value, int passable_value) {
    const int R = static_cast<int>(g.size()), C = static_cast<int>(g[0].size());
    Grid dist(R, std::vector<int>(C, -1));
    std::queue<std::pair<int, int>> q;
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
            if (g[r][c] == source_value) { dist[r][c] = 0; q.push({r, c}); }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C || dist[nr][nc] != -1) continue;
            if (passable_value >= 0 && g[nr][nc] != passable_value) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return dist;
}

int oranges_rotting(const Grid &g) {
    Grid d = multi_source_dist(g, 2, 1); // Chỉ lan qua ô có cam tươi
    int minutes = 0;
    for (size_t r = 0; r < g.size(); ++r)
        for (size_t c = 0; c < g[r].size(); ++c) {
            if (g[r][c] == 1 && d[r][c] == -1) return -1;
            minutes = std::max(minutes, d[r][c]);
        }
    return minutes;
}

int main() {
    std::cout << "Cam thoi het sau " << oranges_rotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) << " phut\n";
    assert(oranges_rotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) == 4);
    assert(oranges_rotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) == -1);
    assert(oranges_rotting({{0, 2}}) == 0);

    std::mt19937 rng(212);
    for (int t = 0; t < 100; ++t) {
        int R = 1 + static_cast<int>(rng() % 8), C = 1 + static_cast<int>(rng() % 8);
        Grid g(R, std::vector<int>(C));
        for (auto &row : g) for (int &x : row) x = (rng() % 4 == 0) ? 0 : 1;
        g[rng() % R][rng() % C] = 0;
        Grid d = multi_source_dist(g, 0, -1); // 01 Matrix: đi qua mọi ô
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                int best = INT_MAX; // Không có vật cản -> khoảng cách Manhattan tới ô 0 gần nhất
                for (int i = 0; i < R; ++i)
                    for (int j = 0; j < C; ++j)
                        if (g[i][j] == 0) best = std::min(best, std::abs(i - r) + std::abs(j - c));
                assert(d[r][c] == best);
            }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
