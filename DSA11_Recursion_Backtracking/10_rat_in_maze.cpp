/**
 * @file 10_rat_in_maze.cpp
 * @brief Thuật toán 11.10 - Chuột trong mê cung: liệt kê MỌI đường đi (quay lui) từ góc trên trái tới góc dưới phải.
 *
 * Đề bài    : Lưới 0/1 (1 = đi được). Chuột đi 4 hướng U/D/L/R, không đi lại ô đã qua trên cùng đường.
 *             Liệt kê mọi đường đi theo thứ tự từ điển (chuỗi hướng).
 * Ý tưởng   : DFS quay lui: đánh dấu ô đang trên đường, thử 4 hướng theo thứ tự D, L, R, U (thứ tự từ điển),
 *             đi hết thì BỎ đánh dấu để các đường khác còn đi qua được ô này.
 *             Khác BFS tìm đường NGẮN NHẤT (nhóm 8): ở đây cần MỌI đường nên phải quay lui (số đường có thể hàm mũ).
 * Độ phức tạp: O(4^(R*C)) xấu nhất
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_rat_in_maze.cpp -o rat_in_maze
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using Grid = std::vector<std::vector<int>>;

static void explore(Grid &g, int r, int c, std::string &path, std::vector<std::string> &out) {
    const int n = static_cast<int>(g.size()), m = static_cast<int>(g[0].size());
    if (r == n - 1 && c == m - 1) { out.push_back(path); return; }
    static const int dr[] = {1, 0, 0, -1}, dc[] = {0, -1, 1, 0};
    static const char dir[] = {'D', 'L', 'R', 'U'};
    g[r][c] = 2; // Đang nằm trên đường đi
    for (int k = 0; k < 4; ++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (nr < 0 || nr >= n || nc < 0 || nc >= m || g[nr][nc] != 1) continue;
        path.push_back(dir[k]);
        explore(g, nr, nc, path, out);
        path.pop_back();
    }
    g[r][c] = 1; // Quay lui: trả lại ô
}

std::vector<std::string> all_paths(Grid g) {
    std::vector<std::string> out;
    if (g[0][0] == 0 || g.back().back() == 0) return out;
    std::string path;
    explore(g, 0, 0, path, out);
    return out;
}

int main() {
    Grid maze = {{1, 0, 0, 0}, {1, 1, 0, 1}, {1, 1, 0, 0}, {0, 1, 1, 1}};
    auto p = all_paths(maze);
    std::cout << "Cac duong di:";
    for (auto &s : p) std::cout << ' ' << s;
    std::cout << '\n';
    assert(p == std::vector<std::string>({"DDRDRR", "DRDDRR"}));
    assert(all_paths({{1, 0}, {0, 1}}).empty());
    // Lưới 3x3 toàn 1: số đường đi tự tránh từ góc tới góc là 12 (OEIS A007764)
    assert(all_paths(Grid(3, std::vector<int>(3, 1))).size() == 12);
    assert(all_paths(Grid(4, std::vector<int>(4, 1))).size() == 184);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
