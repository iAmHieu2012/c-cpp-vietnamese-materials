/**
 * @file 15_dijkstra_path_reconstruction.cpp
 * @brief Thuật toán 8.15 - Dijkstra có truy vết đường đi, trên lưới có trọng số (chi phí địa hình).
 *
 * Đề bài    : Bản đồ lưới, mỗi ô có chi phí đi vào (1 = đường nhựa, 5 = bùn, 9 = rừng). Tìm đường từ góc
 *             trên trái tới góc dưới phải có TỔNG chi phí nhỏ nhất và in đường đi.
 * Ý tưởng   : Dijkstra trên đồ thị lưới, lưu parent[v] khi cải thiện dist[v].
 *             Truy vết từ đích ngược về nguồn rồi đảo lại. Chi phí ô xuất phát cũng được tính.
 *             Khác BFS ở bài 8.10: các ô có chi phí khác nhau nên đường ít bước nhất chưa chắc rẻ nhất.
 * Độ phức tạp: O(R * C * log(R * C))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_dijkstra_path_reconstruction.cpp -o dijkstra_path
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct PathResult {
    int cost;
    std::vector<std::pair<int, int>> path;
};

PathResult cheapest_path(const std::vector<std::vector<int>> &cost) {
    const int R = static_cast<int>(cost.size()), C = static_cast<int>(cost[0].size());
    std::vector<int> dist(R * C, INT_MAX), parent(R * C, -1);
    using Item = std::pair<int, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    dist[0] = cost[0][0];
    pq.push({dist[0], 0});
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!pq.empty()) {
        auto [d, cur] = pq.top();
        pq.pop();
        if (d > dist[cur]) continue;
        int r = cur / C, c = cur % C;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int nxt = nr * C + nc, nd = d + cost[nr][nc];
            if (nd < dist[nxt]) {
                dist[nxt] = nd;
                parent[nxt] = cur;
                pq.push({nd, nxt});
            }
        }
    }
    PathResult res{dist[R * C - 1], {}};
    for (int v = R * C - 1; v != -1; v = parent[v]) res.path.push_back({v / C, v % C});
    std::reverse(res.path.begin(), res.path.end());
    return res;
}

int main() {
    std::vector<std::vector<int>> terrain = {
        {1, 9, 1, 1, 1},
        {1, 9, 1, 9, 1},
        {1, 1, 1, 9, 1},
        {9, 9, 9, 9, 1},
    };
    auto r = cheapest_path(terrain);
    std::cout << "Chi phi nho nhat = " << r.cost << ", duong di: ";
    for (auto [y, x] : r.path) std::cout << '(' << y << ',' << x << ") ";
    std::cout << '\n';
    assert(r.cost == 12 && r.path.size() == 12); // Toàn ô giá 1: vòng qua hai bức tường rừng thay vì đi xuyên qua
    int check = 0;
    for (auto [y, x] : r.path) check += terrain[y][x];
    assert(check == r.cost);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
