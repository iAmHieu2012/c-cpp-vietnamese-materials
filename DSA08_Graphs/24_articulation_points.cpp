/**
 * @file 24_articulation_points.cpp
 * @brief Thuật toán 8.24 - Tìm đỉnh khớp (Articulation Point / Cut Vertex) trong đồ thị vô hướng.
 *
 * Đề bài    : Đỉnh nào mà xóa đi (cùng các cạnh của nó) làm tăng số thành phần liên thông?
 *             Ví dụ: router nào hỏng thì mạng bị chia cắt.
 * Ý tưởng   : Cùng tin/low như bài tìm cầu, nhưng điều kiện khác:
 *             - u KHÔNG phải gốc DFS: u là khớp nếu có con v với low[v] >= tin[u] (dấu >=, không phải >).
 *             - u là GỐC DFS: u là khớp nếu có từ 2 con trở lên trong cây DFS.
 *             Một đỉnh có thể thỏa điều kiện nhiều lần -> dùng mảng bool để không đếm trùng.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 24_articulation_points.cpp -o articulation_points
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <set>
#include <utility>
#include <vector>

class CutVertices {
public:
    explicit CutVertices(const std::vector<std::vector<int>> &adj)
        : adj_(adj), tin_(adj.size(), -1), low_(adj.size(), 0), is_cut_(adj.size(), false) {
        for (int u = 0; u < static_cast<int>(adj.size()); ++u) if (tin_[u] == -1) dfs(u, -1);
    }
    std::vector<int> list() const {
        std::vector<int> out;
        for (int u = 0; u < static_cast<int>(is_cut_.size()); ++u) if (is_cut_[u]) out.push_back(u);
        return out;
    }

private:
    void dfs(int u, int parent) {
        tin_[u] = low_[u] = timer_++;
        int children = 0;
        bool skipped_parent = false;
        for (int v : adj_[u]) {
            if (v == parent && !skipped_parent) { skipped_parent = true; continue; } // Chỉ bỏ MỘT cạnh về cha
            if (tin_[v] != -1) {
                low_[u] = std::min(low_[u], tin_[v]);
            } else {
                dfs(v, u);
                low_[u] = std::min(low_[u], low_[v]);
                if (parent != -1 && low_[v] >= tin_[u]) is_cut_[u] = true;
                ++children;
            }
        }
        if (parent == -1 && children > 1) is_cut_[u] = true;
    }
    const std::vector<std::vector<int>> &adj_;
    std::vector<int> tin_, low_;
    std::vector<bool> is_cut_;
    int timer_ = 0;
};

static int components_without(const std::vector<std::vector<int>> &g, int removed) {
    int n = static_cast<int>(g.size()), c = 0;
    std::vector<bool> seen(n, false);
    if (removed >= 0) seen[removed] = true;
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
    // 0-1-2 tam giác, 1-3, 3-4  => khớp: 1, 3
    std::vector<std::vector<int>> g = {{1, 2}, {0, 2, 3}, {0, 1}, {1, 4}, {3}};
    auto cuts = CutVertices(g).list();
    std::cout << "Dinh khop: ";
    for (int v : cuts) std::cout << v << ' ';
    std::cout << '\n';
    assert(cuts == std::vector<int>({1, 3}));

    std::mt19937 rng(224);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 9);
        std::vector<std::vector<int>> a(n);
        std::set<std::pair<int, int>> used;
        for (int e = static_cast<int>(rng() % 14); e > 0; --e) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            if (u == v || !used.insert({std::min(u, v), std::max(u, v)}).second) continue;
            a[u].push_back(v);
            a[v].push_back(u);
        }
        int base = components_without(a, -1);
        std::vector<int> expected;
        for (int v = 0; v < n; ++v)
            if (components_without(a, v) > base - (a[v].empty() ? 1 : 0)) expected.push_back(v); // Đỉnh cô lập không phải khớp
        assert(CutVertices(a).list() == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
