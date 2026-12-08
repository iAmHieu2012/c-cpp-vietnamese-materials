/**
 * @file 19_dsu_offline_queries.cpp
 * @brief Thuật toán 7.19 - DSU xử lý truy vấn OFFLINE: "u và v có đi tới nhau được chỉ bằng cạnh có trọng số < limit?".
 *
 * Đề bài    : Đồ thị N đỉnh, M cạnh có trọng số. Q truy vấn (u, v, limit). Trả lời từng truy vấn.
 *             (LeetCode 1697 - Checking Existence of Edge Length Limited Paths)
 * Ý tưởng   : Làm từng truy vấn riêng bằng BFS tốn O(Q * (N + M)).
 *             Offline: sắp CẠNH theo trọng số tăng dần, sắp TRUY VẤN theo limit tăng dần.
 *             Với mỗi truy vấn, thêm (unite) mọi cạnh có trọng số < limit chưa được thêm, rồi hỏi same(u, v).
 *             Con trỏ cạnh chỉ tiến về phía trước -> mỗi cạnh được thêm đúng một lần.
 *             Nhớ lưu chỉ số gốc của truy vấn để trả lời đúng thứ tự.
 * Độ phức tạp: O(M log M + Q log Q + (M + Q) α(N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_dsu_offline_queries.cpp -o dsu_offline_queries
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

struct DSU {
    std::vector<int> p;
    explicit DSU(int n) : p(n) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) { p[find(a)] = find(b); }
};

using Edge = std::array<int, 3>;  // u, v, w
using Query = std::array<int, 3>; // u, v, limit

std::vector<bool> limited_paths(int n, std::vector<Edge> edges, const std::vector<Query> &queries) {
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a[2] < b[2]; });
    std::vector<int> order(queries.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return queries[a][2] < queries[b][2]; });
    DSU d(n);
    std::vector<bool> ans(queries.size());
    size_t e = 0;
    for (int qi : order) {
        while (e < edges.size() && edges[e][2] < queries[qi][2]) { d.unite(edges[e][0], edges[e][1]); ++e; }
        ans[qi] = d.find(queries[qi][0]) == d.find(queries[qi][1]);
    }
    return ans;
}

static bool bfs(int n, const std::vector<Edge> &edges, int s, int t, int limit) {
    std::vector<std::vector<int>> g(n);
    for (auto &e : edges) if (e[2] < limit) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    std::vector<bool> seen(n, false);
    std::queue<int> q;
    q.push(s);
    seen[s] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) if (!seen[v]) { seen[v] = true; q.push(v); }
    }
    return seen[t];
}

int main() {
    auto r = limited_paths(3, {{0, 1, 2}, {1, 2, 4}, {2, 0, 8}, {1, 0, 16}}, {{0, 1, 2}, {0, 2, 5}});
    std::cout << "Truy van 1: " << r[0] << ", truy van 2: " << r[1] << '\n';
    assert(!r[0] && r[1]);

    std::mt19937 rng(189);
    for (int t = 0; t < 50; ++t) {
        int n = 2 + static_cast<int>(rng() % 15);
        std::vector<Edge> edges(rng() % 30);
        for (auto &e : edges) e = {static_cast<int>(rng() % n), static_cast<int>(rng() % n), static_cast<int>(rng() % 20)};
        std::vector<Query> qs(50);
        for (auto &q : qs) q = {static_cast<int>(rng() % n), static_cast<int>(rng() % n), static_cast<int>(rng() % 22)};
        auto got = limited_paths(n, edges, qs);
        for (size_t i = 0; i < qs.size(); ++i) assert(got[i] == bfs(n, edges, qs[i][0], qs[i][1], qs[i][2]));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
