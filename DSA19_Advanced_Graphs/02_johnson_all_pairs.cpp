/**
 * @file 02_johnson_all_pairs.cpp
 * @brief Thuật toán 19.2 - Thuật toán Johnson: đường đi ngắn nhất mọi cặp trên đồ thị THƯA có trọng số ÂM.
 *
 * Đề bài    : Đồ thị N đỉnh, M cạnh (M ~ N), trọng số có thể âm, không có chu trình âm. Tính dist[u][v] mọi cặp.
 *             Floyd-Warshall O(N^3) chậm với N lớn; Dijkstra từ mọi đỉnh nhanh hơn nhưng không chạy được với cạnh âm.
 * Ý tưởng   : "Đánh lại trọng số" để mọi cạnh không âm mà KHÔNG đổi đường đi ngắn nhất:
 *             1) Thêm đỉnh ảo q nối tới mọi đỉnh bằng cạnh 0; Bellman-Ford từ q cho h[v] (thế vị). Phát hiện chu trình âm.
 *             2) w'(u, v) = w(u, v) + h[u] - h[v] >= 0 (do bất đẳng thức tam giác h[v] <= h[u] + w).
 *                Mọi đường đi từ s tới t đều bị cộng CÙNG hằng số h[s] - h[t] -> đường ngắn nhất không đổi.
 *             3) Dijkstra từ mọi đỉnh với w', rồi đổi lại: dist = dist' - h[s] + h[t].
 *             Cùng ý tưởng "thế vị" với Min Cost Flow và thuật toán Hungary.
 * Độ phức tạp: O(N M log N) (tốt hơn O(N^3) khi đồ thị thưa)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 02_johnson_all_pairs.cpp -o johnson
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <functional>
#include <iostream>
#include <optional>
#include <queue>
#include <random>
#include <utility>
#include <vector>

constexpr long long INF = 1LL << 60;
using Edge = std::array<long long, 3>;

std::optional<std::vector<std::vector<long long>>> johnson(int n, const std::vector<Edge> &edges) {
    std::vector<long long> h(n, 0); // Bellman-Ford từ đỉnh ảo (khởi tạo 0 cho mọi đỉnh = cạnh 0 từ q)
    for (int it = 0; it < n; ++it) {
        bool changed = false;
        for (auto [u, v, w] : edges) if (h[u] + w < h[v]) { h[v] = h[u] + w; changed = true; }
        if (!changed) break;
        if (it == n - 1) return std::nullopt; // Vẫn còn giảm sau n lượt: có chu trình âm
    }
    std::vector<std::vector<std::pair<int, long long>>> adj(n);
    for (auto [u, v, w] : edges) adj[u].push_back({static_cast<int>(v), w + h[u] - h[v]}); // w' >= 0
    std::vector<std::vector<long long>> dist(n, std::vector<long long>(n, INF));
    for (int s = 0; s < n; ++s) {
        auto &d = dist[s];
        using Item = std::pair<long long, int>;
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
        d[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (du > d[u]) continue;
            for (auto [v, w] : adj[u]) if (du + w < d[v]) { d[v] = du + w; pq.push({d[v], v}); }
        }
        for (int t = 0; t < n; ++t) if (d[t] < INF) d[t] = d[t] - h[s] + h[t];
    }
    return dist;
}

int main() {
    std::vector<Edge> e = {{0, 1, -2}, {1, 2, -1}, {2, 0, 4}, {2, 3, 2}, {0, 3, 5}};
    auto d = johnson(4, e);
    std::cout << "dist(0, 3) = " << (*d)[0][3] << " (0 -> 1 -> 2 -> 3)\n";
    assert(d && (*d)[0][3] == -1 && (*d)[2][1] == 2);
    assert(!johnson(3, {{0, 1, 1}, {1, 2, -3}, {2, 0, 1}})); // Chu trình âm

    std::mt19937 rng(1902);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 9);
        std::vector<Edge> ed(rng() % 20);
        for (auto &x : ed) x = {static_cast<long long>(rng() % n), static_cast<long long>(rng() % n), static_cast<long long>(rng() % 15) - 3};
        std::vector<std::vector<long long>> fw(n, std::vector<long long>(n, INF));
        for (int i = 0; i < n; ++i) fw[i][i] = 0;
        for (auto [u, v, w] : ed) fw[u][v] = std::min(fw[u][v], w);
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (fw[i][k] < INF && fw[k][j] < INF) fw[i][j] = std::min(fw[i][j], fw[i][k] + fw[k][j]);
        bool neg = false;
        for (int i = 0; i < n; ++i) neg |= fw[i][i] < 0;
        auto got = johnson(n, ed);
        assert(neg == !got.has_value());
        if (got) assert(*got == fw);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
