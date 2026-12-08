/**
 * @file 23_bridges.cpp
 * @brief Thuật toán 8.23 - Tìm cầu (Bridge) trong đồ thị vô hướng: cạnh mà xóa đi làm đồ thị mất liên thông.
 *
 * Đề bài    : Mạng N máy chủ nối bằng M đường cáp. Đường cáp nào là "điểm hỏng đơn" (Critical Connections)?
 * Ý tưởng   : DFS gán tin[u]; low[u] = tin nhỏ nhất tới được từ cây con của u bằng tối đa một cạnh ngược.
 *             Cạnh cây (u, v) là CẦU <=> low[v] > tin[u]: cây con của v không có đường nào vòng lên u hay cao hơn.
 *             Bỏ qua đúng CẠNH về cha (theo chỉ số cạnh) để xử lý đúng cạnh song song.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 23_bridges.cpp -o bridges
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

class Bridges {
public:
    Bridges(int n, const std::vector<std::pair<int, int>> &edges) : adj_(n), tin_(n, -1), low_(n, 0) {
        for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
            adj_[edges[i].first].push_back({edges[i].second, i});
            adj_[edges[i].second].push_back({edges[i].first, i});
        }
        for (int u = 0; u < n; ++u) if (tin_[u] == -1) dfs(u, -1);
        std::sort(bridges_.begin(), bridges_.end());
    }
    const std::vector<int> &bridge_ids() const { return bridges_; }

private:
    void dfs(int u, int parent_edge) {
        tin_[u] = low_[u] = timer_++;
        for (auto [v, id] : adj_[u]) {
            if (id == parent_edge) continue;
            if (tin_[v] != -1) {
                low_[u] = std::min(low_[u], tin_[v]); // Cạnh ngược
            } else {
                dfs(v, id);
                low_[u] = std::min(low_[u], low_[v]);
                if (low_[v] > tin_[u]) bridges_.push_back(id);
            }
        }
    }
    std::vector<std::vector<std::pair<int, int>>> adj_;
    std::vector<int> tin_, low_, bridges_;
    int timer_ = 0;
};

static int components(int n, const std::vector<std::pair<int, int>> &e, int skip) {
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < static_cast<int>(e.size()); ++i)
        if (i != skip) { g[e[i].first].push_back(e[i].second); g[e[i].second].push_back(e[i].first); }
    std::vector<bool> seen(n, false);
    int c = 0;
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        ++c;
        std::queue<int> q;
        q.push(s);
        seen[s] = true;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (!seen[v]) { seen[v] = true; q.push(v); } }
    }
    return c;
}

int main() {
    // Hai tam giác 0-1-2 và 3-4-5 nối nhau bằng cạnh 2-3 (chỉ số 3)
    std::vector<std::pair<int, int>> e = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}};
    Bridges b(6, e);
    std::cout << "So cau = " << b.bridge_ids().size() << ": canh " << e[b.bridge_ids()[0]].first << '-'
              << e[b.bridge_ids()[0]].second << '\n';
    assert(b.bridge_ids() == std::vector<int>({3}));
    assert(Bridges(2, {{0, 1}, {0, 1}}).bridge_ids().empty()); // Cạnh song song không phải cầu

    std::mt19937 rng(223);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 9);
        std::vector<std::pair<int, int>> ed(rng() % 12);
        for (auto &x : ed) { x = {static_cast<int>(rng() % n), static_cast<int>(rng() % n)}; }
        int base = components(n, ed, -1);
        std::vector<int> expected;
        for (int i = 0; i < static_cast<int>(ed.size()); ++i)
            if (components(n, ed, i) > base) expected.push_back(i);
        assert(Bridges(n, ed).bridge_ids() == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
