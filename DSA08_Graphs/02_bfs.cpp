/**
 * @file 02_bfs.cpp
 * @brief Thuật toán 8.2 - Duyệt theo chiều rộng (BFS): đường đi ngắn nhất trên đồ thị KHÔNG trọng số và truy vết.
 *
 * Đề bài    : Từ đỉnh s, tìm số cạnh ít nhất tới mọi đỉnh và in một đường đi ngắn nhất tới t.
 * Ý tưởng   : Hàng đợi FIFO xử lý đỉnh theo từng "lớp" khoảng cách 0, 1, 2, ...
 *             Đỉnh được gán khoảng cách ngay khi ĐƯA VÀO hàng đợi (không phải khi lấy ra), nếu không một đỉnh
 *             có thể bị đưa vào nhiều lần. Lưu parent[v] để truy ngược đường đi từ t về s.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_bfs.cpp -o bfs
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

struct BFSResult {
    std::vector<int> dist, parent;
};

BFSResult bfs(const std::vector<std::vector<int>> &adj, int s) {
    const int n = static_cast<int>(adj.size());
    BFSResult r{std::vector<int>(n, -1), std::vector<int>(n, -1)};
    std::queue<int> q;
    r.dist[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (r.dist[v] != -1) continue;
            r.dist[v] = r.dist[u] + 1;
            r.parent[v] = u;
            q.push(v);
        }
    }
    return r;
}

std::vector<int> get_path(const BFSResult &r, int t) {
    if (r.dist[t] == -1) return {};
    std::vector<int> path;
    for (int v = t; v != -1; v = r.parent[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

int main() {
    std::vector<std::vector<int>> adj = {{1, 2}, {0, 3}, {0, 3, 4}, {1, 2, 5}, {2, 5}, {3, 4}, {}};
    auto r = bfs(adj, 0);
    auto p = get_path(r, 5);
    std::cout << "Duong ngan nhat 0 -> 5 (" << r.dist[5] << " canh): ";
    for (int v : p) std::cout << v << ' ';
    std::cout << '\n';
    assert(r.dist[5] == 3 && p.size() == 4 && p.front() == 0 && p.back() == 5);
    assert(r.dist[6] == -1 && get_path(r, 6).empty()); // Đỉnh 6 không tới được

    // Đối chiếu với Floyd-Warshall trên đồ thị ngẫu nhiên
    std::mt19937 rng(201);
    for (int t = 0; t < 100; ++t) {
        int n = 1 + static_cast<int>(rng() % 15);
        std::vector<std::vector<int>> g(n);
        std::vector<std::vector<int>> d(n, std::vector<int>(n, 1 << 20));
        for (int i = 0; i < n; ++i) d[i][i] = 0;
        for (int e = static_cast<int>(rng() % (2 * n)); e > 0; --e) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            g[u].push_back(v);
            d[u][v] = std::min(d[u][v], 1);
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
        auto res = bfs(g, 0);
        for (int v = 0; v < n; ++v) {
            assert(res.dist[v] == (d[0][v] >= (1 << 20) ? -1 : d[0][v]));
            if (res.dist[v] >= 0) assert(static_cast<int>(get_path(res, v).size()) == res.dist[v] + 1);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
