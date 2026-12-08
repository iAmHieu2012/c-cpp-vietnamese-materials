/**
 * @file 05_cycle_detection_undirected.cpp
 * @brief Thuật toán 8.5 - Phát hiện chu trình trong đồ thị VÔ HƯỚNG (DFS bỏ qua cạnh về cha, và DSU).
 *
 * Đề bài    : Đồ thị vô hướng có chu trình không? (Không có chu trình + liên thông = cây.)
 * Ý tưởng   : - DFS: gặp đỉnh kề ĐÃ THĂM mà không phải cha trực tiếp -> có chu trình.
 *               Bẫy: phải bỏ qua đúng CẠNH về cha (theo chỉ số cạnh), không phải bỏ qua mọi cạnh tới đỉnh cha,
 *               nếu không sẽ bỏ sót chu trình độ dài 2 tạo bởi CẠNH SONG SONG (multi-edge).
 *             - DSU: thêm từng cạnh; nếu hai đầu đã cùng tập -> cạnh này đóng chu trình.
 *             Khuyên dùng: đồ thị vô hướng N đỉnh có M >= N cạnh thì CHẮC CHẮN có chu trình.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_cycle_detection_undirected.cpp -o cycle_undirected
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using Edges = std::vector<std::pair<int, int>>;

static bool dfs(int u, int parent_edge, const std::vector<std::vector<std::pair<int, int>>> &adj, std::vector<bool> &seen) {
    seen[u] = true;
    for (auto [v, id] : adj[u]) {
        if (id == parent_edge) continue; // Bỏ qua đúng cạnh vừa đi tới
        if (seen[v] || dfs(v, id, adj, seen)) return true;
    }
    return false;
}

bool has_cycle_dfs(int n, const Edges &edges) {
    std::vector<std::vector<std::pair<int, int>>> adj(n); // (đỉnh kề, chỉ số cạnh)
    for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
        adj[edges[i].first].push_back({edges[i].second, i});
        adj[edges[i].second].push_back({edges[i].first, i});
    }
    std::vector<bool> seen(n, false);
    for (int s = 0; s < n; ++s)
        if (!seen[s] && dfs(s, -1, adj, seen)) return true;
    return false;
}

bool has_cycle_dsu(int n, const Edges &edges) {
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    auto find = [&](int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; };
    for (auto [u, v] : edges) {
        int a = find(u), b = find(v);
        if (a == b) return true;
        p[a] = b;
    }
    return false;
}

int main() {
    Edges tree = {{0, 1}, {1, 2}, {1, 3}}, cyc = {{0, 1}, {1, 2}, {2, 0}}, multi = {{0, 1}, {0, 1}};
    std::cout << "Cay co chu trinh? " << has_cycle_dfs(4, tree) << " | Tam giac? " << has_cycle_dfs(3, cyc)
              << " | Hai canh song song? " << has_cycle_dfs(2, multi) << '\n';
    assert(!has_cycle_dfs(4, tree) && has_cycle_dfs(3, cyc) && has_cycle_dfs(2, multi));
    assert(has_cycle_dfs(1, {{0, 0}})); // Khuyên

    std::mt19937 rng(205);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + static_cast<int>(rng() % 10);
        Edges e(rng() % 10);
        for (auto &x : e) x = {static_cast<int>(rng() % n), static_cast<int>(rng() % n)};
        assert(has_cycle_dfs(n, e) == has_cycle_dsu(n, e));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
