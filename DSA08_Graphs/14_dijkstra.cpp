/**
 * @file 14_dijkstra.cpp
 * @brief Thuật toán 8.14 - Dijkstra với priority_queue: đường đi ngắn nhất một nguồn, trọng số KHÔNG ÂM.
 *
 * Đề bài    : Đồ thị có hướng, trọng số >= 0. Tìm khoảng cách ngắn nhất từ s tới mọi đỉnh.
 * Ý tưởng   : Tham lam: đỉnh chưa chốt có khoảng cách tạm thời NHỎ NHẤT chắc chắn đã đúng (vì mọi đường khác
 *             phải đi qua một đỉnh chưa chốt có khoảng cách >= nó, cộng thêm cạnh không âm).
 *             Min-heap chứa (dist, đỉnh). Thay vì "giảm khóa" (decrease-key), cứ push bản mới và BỎ QUA bản cũ
 *             khi lấy ra (lazy deletion: if d > dist[u] continue). Heap có tối đa M phần tử.
 * Bẫy       : Trọng số ÂM làm Dijkstra SAI (đỉnh đã chốt có thể được cải thiện sau) -> dùng Bellman-Ford.
 *             Dùng long long cho khoảng cách; INF không nên là LLONG_MAX (cộng thêm sẽ tràn).
 * Độ phức tạp: O((N + M) log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_dijkstra.cpp -o dijkstra
 */

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

constexpr long long INF = 1LL << 60;
using AdjList = std::vector<std::vector<std::pair<int, long long>>>;

std::vector<long long> dijkstra(const AdjList &adj, int s) {
    std::vector<long long> dist(adj.size(), INF);
    using Item = std::pair<long long, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue; // Bản cũ đã lỗi thời
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    AdjList adj(5);
    auto edge = [&](int u, int v, long long w) { adj[u].push_back({v, w}); };
    edge(0, 1, 4); edge(0, 2, 1); edge(2, 1, 2); edge(1, 3, 1); edge(2, 3, 5); edge(3, 4, 3);
    auto d = dijkstra(adj, 0);
    std::cout << "Khoang cach tu 0: ";
    for (long long x : d) std::cout << x << ' ';
    std::cout << '\n';
    assert(d == std::vector<long long>({0, 3, 1, 4, 7}));

    std::mt19937 rng(214);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 15);
        AdjList g(n);
        std::vector<std::vector<long long>> fw(n, std::vector<long long>(n, INF));
        for (int i = 0; i < n; ++i) fw[i][i] = 0;
        for (int e = static_cast<int>(rng() % (3 * n)); e > 0; --e) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            long long w = static_cast<long long>(rng() % 20);
            g[u].push_back({v, w});
            fw[u][v] = std::min(fw[u][v], w);
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (fw[i][k] < INF && fw[k][j] < INF) fw[i][j] = std::min(fw[i][j], fw[i][k] + fw[k][j]);
        auto dd = dijkstra(g, 0);
        for (int v = 0; v < n; ++v) assert(dd[v] == fw[0][v]);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
