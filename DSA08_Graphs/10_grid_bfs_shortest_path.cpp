/**
 * @file 10_grid_bfs_shortest_path.cpp
 * @brief Thuật toán 8.10 - Đường đi ngắn nhất trong mê cung lưới bằng BFS, in đường đi lên bản đồ.
 *
 * Đề bài    : Lưới gồm '.', '#' (tường), 'S' (bắt đầu), 'E' (đích). Đi 4 hướng, mỗi bước 1 ô.
 *             Tìm số bước ít nhất và vẽ đường đi bằng '*'.
 * Ý tưởng   : Lưới là đồ thị ẩn: mỗi ô là một đỉnh, nối với tối đa 4 ô kề. Không cần dựng danh sách kề;
 *             dùng mảng dr/dc để sinh ô kề. BFS từ S; lưu ô cha để truy vết.
 *             Mã hóa ô (r, c) thành số r * C + c để lưu vào mảng 1 chiều.
 * Độ phức tạp: O(R * C)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_grid_bfs_shortest_path.cpp -o grid_bfs
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

int shortest_path(std::vector<std::string> &grid) {
    const int R = static_cast<int>(grid.size()), C = static_cast<int>(grid[0].size());
    int start = -1, goal = -1;
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == 'S') start = r * C + c;
            if (grid[r][c] == 'E') goal = r * C + c;
        }
    std::vector<int> dist(R * C, -1), parent(R * C, -1);
    std::queue<int> q;
    dist[start] = 0;
    q.push(start);
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        if (cur == goal) break;
        int r = cur / C, c = cur % C;
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C || grid[nr][nc] == '#') continue;
            int nxt = nr * C + nc;
            if (dist[nxt] != -1) continue;
            dist[nxt] = dist[cur] + 1;
            parent[nxt] = cur;
            q.push(nxt);
        }
    }
    if (dist[goal] == -1) return -1;
    for (int v = parent[goal]; v != start; v = parent[v]) grid[v / C][v % C] = '*';
    return dist[goal];
}

int main() {
    std::vector<std::string> maze = {
        "S.#.....",
        ".##.###.",
        "....#...",
        ".##...#E",
    };
    int steps = shortest_path(maze);
    std::cout << "So buoc ngan nhat = " << steps << "\n";
    for (auto &row : maze) std::cout << "  " << row << '\n';
    assert(steps == 12); // S xuống, sang phải, vòng xuống dưới tường rồi lên hàng 2 tới E

    std::vector<std::string> blocked = {"S#", "#E"};
    assert(shortest_path(blocked) == -1);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
