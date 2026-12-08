/**
 * @file 01_graph_representation.cpp
 * @brief Thuật toán 8.1 - Ba cách biểu diễn đồ thị: ma trận kề, danh sách kề, danh sách cạnh.
 *
 * Đề bài    : Lưu đồ thị N đỉnh, M cạnh (có hướng / vô hướng, có trọng số) và so sánh chi phí.
 * Ý tưởng   : - Ma trận kề adj[u][v]: hỏi "có cạnh u-v?" O(1), nhưng tốn O(N^2) bộ nhớ và duyệt kề O(N).
 *               Hợp với đồ thị DÀY hoặc N nhỏ (Floyd-Warshall).
 *             - Danh sách kề vector<vector<pair<int,int>>>: O(N + M) bộ nhớ, duyệt kề O(bậc).
 *               Lựa chọn mặc định cho BFS, DFS, Dijkstra.
 *             - Danh sách cạnh vector<{u, v, w}>: đơn giản nhất, hợp với Kruskal, Bellman-Ford.
 *             Đồ thị vô hướng: thêm cạnh CẢ HAI chiều vào danh sách kề.
 * Độ phức tạp: Xem bảng trong README
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_graph_representation.cpp -o graph_representation
 */

#include <array>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

struct Graph {
    int n;
    bool directed;
    std::vector<std::vector<std::pair<int, int>>> adj; // adj[u] = {(v, w), ...}
    std::vector<std::array<int, 3>> edges;              // {u, v, w}

    Graph(int n_, bool directed_) : n(n_), directed(directed_), adj(n_) {}
    void add_edge(int u, int v, int w = 1) {
        adj[u].push_back({v, w});
        if (!directed) adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }
    std::vector<std::vector<int>> to_matrix(int no_edge = 0) const {
        std::vector<std::vector<int>> m(n, std::vector<int>(n, no_edge));
        for (int u = 0; u < n; ++u)
            for (auto [v, w] : adj[u]) m[u][v] = w;
        return m;
    }
    int out_degree(int u) const { return static_cast<int>(adj[u].size()); }
};

int main() {
    Graph g(4, false);
    g.add_edge(0, 1, 5);
    g.add_edge(0, 2, 3);
    g.add_edge(1, 2, 1);
    g.add_edge(2, 3, 7);

    std::cout << "Danh sach ke:\n";
    for (int u = 0; u < g.n; ++u) {
        std::cout << "  " << u << ":";
        for (auto [v, w] : g.adj[u]) std::cout << " ->" << v << "(w=" << w << ")";
        std::cout << '\n';
    }
    auto m = g.to_matrix();
    std::cout << "Ma tran ke:\n";
    for (auto &row : m) {
        std::cout << "  ";
        for (int x : row) std::cout << x << ' ';
        std::cout << '\n';
    }
    assert(m[0][1] == 5 && m[1][0] == 5 && m[3][2] == 7 && m[0][3] == 0);
    assert(g.out_degree(2) == 3 && g.edges.size() == 4);

    // Tổng bậc của đồ thị vô hướng = 2M (Định lý bắt tay)
    int total = 0;
    for (int u = 0; u < g.n; ++u) total += g.out_degree(u);
    assert(total == 2 * static_cast<int>(g.edges.size()));

    Graph d(3, true);
    d.add_edge(0, 1);
    d.add_edge(1, 2);
    assert(d.to_matrix()[1][0] == 0 && d.to_matrix()[0][1] == 1);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
