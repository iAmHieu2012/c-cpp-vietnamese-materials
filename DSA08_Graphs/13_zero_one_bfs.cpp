/**
 * @file 13_zero_one_bfs.cpp
 * @brief Thuật toán 8.13 - 0-1 BFS: đường đi ngắn nhất khi trọng số cạnh chỉ là 0 hoặc 1, dùng deque.
 *
 * Đề bài    : Lưới mũi tên: ô (r, c) chỉ về một hướng; đi theo mũi tên tốn 0, đổi hướng mũi tên tốn 1.
 *             Chi phí nhỏ nhất để đi từ góc trên trái tới góc dưới phải?
 *             (LeetCode 1368 - Minimum Cost to Make at Least One Valid Path in a Grid)
 * Ý tưởng   : Dijkstra chạy được nhưng O(M log N). Với trọng số 0/1: dùng deque, cạnh 0 đẩy vào ĐẦU, cạnh 1 đẩy vào CUỐI.
 *             Deque luôn chỉ chứa hai lớp khoảng cách liền nhau (d và d + 1) theo đúng thứ tự -> như BFS.
 *             Một đỉnh có thể được đẩy nhiều lần; bỏ qua nếu khoảng cách đã tốt hơn.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_zero_one_bfs.cpp -o zero_one_bfs
 */

#include <cassert>
#include <climits>
#include <deque>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

// grid[r][c]: 1 = phải, 2 = trái, 3 = xuống, 4 = lên
int min_cost_path(const std::vector<std::vector<int>> &grid) {
    const int R = static_cast<int>(grid.size()), C = static_cast<int>(grid[0].size());
    const int dr[] = {0, 0, 0, 1, -1}, dc[] = {0, 1, -1, 0, 0};
    std::vector<int> dist(R * C, INT_MAX);
    std::deque<int> dq;
    dist[0] = 0;
    dq.push_back(0);
    while (!dq.empty()) {
        int cur = dq.front();
        dq.pop_front();
        int r = cur / C, c = cur % C;
        for (int dir = 1; dir <= 4; ++dir) {
            int nr = r + dr[dir], nc = c + dc[dir];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int w = (grid[r][c] == dir) ? 0 : 1;
            int nxt = nr * C + nc;
            if (dist[cur] + w < dist[nxt]) {
                dist[nxt] = dist[cur] + w;
                if (w == 0) dq.push_front(nxt);
                else dq.push_back(nxt);
            }
        }
    }
    return dist[R * C - 1];
}

// Dijkstra để đối chiếu
static int dijkstra(const std::vector<std::vector<int>> &grid) {
    const int R = static_cast<int>(grid.size()), C = static_cast<int>(grid[0].size());
    const int dr[] = {0, 0, 0, 1, -1}, dc[] = {0, 1, -1, 0, 0};
    std::vector<int> dist(R * C, INT_MAX);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, cur] = pq.top();
        pq.pop();
        if (d > dist[cur]) continue;
        int r = cur / C, c = cur % C;
        for (int dir = 1; dir <= 4; ++dir) {
            int nr = r + dr[dir], nc = c + dc[dir];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int nd = d + (grid[r][c] == dir ? 0 : 1), nxt = nr * C + nc;
            if (nd < dist[nxt]) { dist[nxt] = nd; pq.push({nd, nxt}); }
        }
    }
    return dist[R * C - 1];
}

int main() {
    std::vector<std::vector<int>> g = {{1, 1, 1, 1}, {2, 2, 2, 2}, {1, 1, 1, 1}, {2, 2, 2, 2}};
    std::cout << "Chi phi nho nhat = " << min_cost_path(g) << '\n';
    assert(min_cost_path(g) == 3);
    assert(min_cost_path({{1, 1, 3}, {3, 2, 2}, {1, 1, 4}}) == 0);

    std::mt19937 rng(213);
    for (int t = 0; t < 300; ++t) {
        int R = 1 + static_cast<int>(rng() % 8), C = 1 + static_cast<int>(rng() % 8);
        std::vector<std::vector<int>> grid(R, std::vector<int>(C));
        for (auto &row : grid) for (int &x : row) x = 1 + static_cast<int>(rng() % 4);
        assert(min_cost_path(grid) == dijkstra(grid));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
