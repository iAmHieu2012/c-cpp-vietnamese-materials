/**
 * @file 19_prim_mst.cpp
 * @brief Thuật toán 8.19 - Cây khung nhỏ nhất (MST) bằng thuật toán Prim với priority_queue.
 *
 * Đề bài    : Đồ thị vô hướng liên thông có trọng số. Chọn N - 1 cạnh nối mọi đỉnh với tổng trọng số nhỏ nhất.
 *             Ví dụ: kéo cáp quang nối N tòa nhà với chi phí ít nhất.
 * Ý tưởng   : Mọc cây từ một đỉnh. Mỗi bước thêm cạnh RẺ NHẤT nối cây hiện tại với một đỉnh ngoài cây.
 *             Đúng nhờ "tính chất lát cắt": cạnh nhẹ nhất băng qua một lát cắt bất kỳ luôn thuộc một MST nào đó.
 *             Cài đặt giống Dijkstra, chỉ khác khóa của heap là TRỌNG SỐ CẠNH (không phải tổng đường đi).
 * Độ phức tạp: O(M log N). Hợp với đồ thị dày hơn Kruskal (bản O(N^2) không heap còn tốt hơn khi M ~ N^2).
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_prim_mst.cpp -o prim_mst
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <functional>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <utility>
#include <vector>

// Trả về tổng trọng số MST; -1 nếu đồ thị không liên thông
long long prim(int n, const std::vector<std::vector<std::pair<int, int>>> &adj, std::vector<std::array<int, 3>> &chosen) {
    std::vector<bool> in_tree(n, false);
    using Item = std::array<int, 3>; // {trọng số, đỉnh mới, đỉnh trong cây}
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    pq.push({0, 0, -1});
    long long total = 0;
    chosen.clear();
    while (!pq.empty()) {
        auto [w, v, from] = pq.top();
        pq.pop();
        if (in_tree[v]) continue;
        in_tree[v] = true;
        total += w;
        if (from != -1) chosen.push_back({from, v, w});
        for (auto [to, wt] : adj[v])
            if (!in_tree[to]) pq.push({wt, to, v});
    }
    return static_cast<int>(chosen.size()) == n - 1 ? total : -1;
}

// Kruskal ngắn gọn để đối chiếu tổng trọng số
static long long kruskal(int n, std::vector<std::array<int, 3>> e) {
    std::sort(e.begin(), e.end(), [](auto &a, auto &b) { return a[2] < b[2]; });
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    auto find = [&](int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; };
    long long total = 0;
    int used = 0;
    for (auto [u, v, w] : e) if (find(u) != find(v)) { p[find(u)] = find(v); total += w; ++used; }
    return used == n - 1 ? total : -1;
}

int main() {
    int n = 5;
    std::vector<std::array<int, 3>> edges = {{0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}};
    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (auto [u, v, w] : edges) { adj[u].push_back({v, w}); adj[v].push_back({u, w}); }
    std::vector<std::array<int, 3>> chosen;
    long long total = prim(n, adj, chosen);
    std::cout << "MST tong trong so = " << total << ", cac canh: ";
    for (auto [u, v, w] : chosen) std::cout << u << '-' << v << '(' << w << ") ";
    std::cout << '\n';
    assert(total == 16 && chosen.size() == 4);

    std::mt19937 rng(219);
    for (int t = 0; t < 300; ++t) {
        int m = 1 + static_cast<int>(rng() % 12);
        std::vector<std::array<int, 3>> e(rng() % 30);
        std::vector<std::vector<std::pair<int, int>>> g(m);
        for (auto &x : e) {
            x = {static_cast<int>(rng() % m), static_cast<int>(rng() % m), static_cast<int>(rng() % 50)};
            g[x[0]].push_back({x[1], x[2]});
            g[x[1]].push_back({x[0], x[2]});
        }
        std::vector<std::array<int, 3>> ch;
        assert(prim(m, g, ch) == kruskal(m, e));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
