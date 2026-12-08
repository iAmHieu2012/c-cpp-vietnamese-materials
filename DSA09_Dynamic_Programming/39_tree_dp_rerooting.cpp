/**
 * @file 39_tree_dp_rerooting.cpp
 * @brief Thuật toán 9.39 - DP đổi gốc (Rerooting): tổng khoảng cách từ MỖI đỉnh tới mọi đỉnh khác trong O(N).
 *
 * Đề bài    : Cây N đỉnh. Với mỗi đỉnh u, tính ans[u] = Σ dist(u, v) với mọi v. (LeetCode 834)
 *             Làm BFS từ mọi đỉnh tốn O(N^2).
 * Ý tưởng   : Lượt 1 (từ dưới lên, gốc 0): sz[u] = số đỉnh trong cây con u; down[u] = Σ khoảng cách từ u tới cây con của nó.
 *             ans[0] = down[0].
 *             Lượt 2 (từ trên xuống): khi chuyển gốc từ cha p sang con c, sz[c] đỉnh lại GẦN hơn 1 bước,
 *             N - sz[c] đỉnh còn lại XA thêm 1 bước -> ans[c] = ans[p] - sz[c] + (N - sz[c]).
 *             Khuôn mẫu đổi gốc: tính cho một gốc, rồi "chuyển" đáp án sang đỉnh kề trong O(1).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 39_tree_dp_rerooting.cpp -o tree_dp_rerooting
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

std::vector<long long> sum_of_distances(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<int>> adj(n);
    for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }
    std::vector<int> order = {0}, parent(n, -1);
    std::vector<bool> seen(n, false);
    seen[0] = true;
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : adj[order[i]])
            if (!seen[v]) { seen[v] = true; parent[v] = order[i]; order.push_back(v); }
    std::vector<long long> sz(n, 1), down(n, 0), ans(n, 0);
    for (auto it = order.rbegin(); it != order.rend(); ++it) { // Lượt 1: từ lá lên gốc
        int u = *it;
        if (parent[u] >= 0) { sz[parent[u]] += sz[u]; down[parent[u]] += down[u] + sz[u]; }
    }
    ans[0] = down[0];
    for (int u : order) // Lượt 2: từ gốc xuống
        if (parent[u] >= 0) ans[u] = ans[parent[u]] - sz[u] + (n - sz[u]);
    return ans;
}

int main() {
    auto r = sum_of_distances(6, {{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}});
    std::cout << "Tong khoang cach tu moi dinh:";
    for (long long x : r) std::cout << ' ' << x;
    std::cout << '\n';
    assert(r == std::vector<long long>({8, 12, 6, 10, 10, 10}));

    std::mt19937 rng(339);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 40);
        std::vector<std::pair<int, int>> e;
        for (int v = 1; v < n; ++v) e.push_back({static_cast<int>(rng() % v), v});
        auto got = sum_of_distances(n, e);
        std::vector<std::vector<int>> adj(n);
        for (auto [u, v] : e) { adj[u].push_back(v); adj[v].push_back(u); }
        for (int s = 0; s < n; ++s) {
            std::vector<int> d(n, -1);
            std::queue<int> q;
            q.push(s);
            d[s] = 0;
            long long total = 0;
            while (!q.empty()) { int u = q.front(); q.pop(); total += d[u]; for (int v : adj[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
            assert(got[s] == total);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
