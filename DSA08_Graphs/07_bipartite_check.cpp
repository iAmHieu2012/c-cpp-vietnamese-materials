/**
 * @file 07_bipartite_check.cpp
 * @brief Thuật toán 8.7 - Kiểm tra đồ thị hai phía (Bipartite) bằng tô 2 màu BFS.
 *
 * Đề bài    : Có chia được đỉnh thành hai nhóm sao cho mọi cạnh đều nối hai nhóm khác nhau không?
 *             Ví dụ: chia N người thành 2 đội sao cho hai người ghét nhau không chung đội.
 * Ý tưởng   : BFS tô màu xen kẽ 0/1. Gặp cạnh nối hai đỉnh CÙNG màu -> không phải hai phía.
 *             Định lý König: đồ thị là hai phía <=> KHÔNG có chu trình độ dài LẺ.
 *             Nhớ chạy BFS từ mọi thành phần liên thông.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_bipartite_check.cpp -o bipartite_check
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

bool is_bipartite(const std::vector<std::vector<int>> &adj, std::vector<int> &color) {
    const int n = static_cast<int>(adj.size());
    color.assign(n, -1);
    for (int s = 0; s < n; ++s) {
        if (color[s] != -1) continue;
        color[s] = 0;
        std::queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) { color[v] = color[u] ^ 1; q.push(v); }
                else if (color[v] == color[u]) return false;
            }
        }
    }
    return true;
}

int main() {
    auto make = [](int n, std::vector<std::pair<int, int>> e) {
        std::vector<std::vector<int>> g(n);
        for (auto [u, v] : e) { g[u].push_back(v); g[v].push_back(u); }
        return g;
    };
    std::vector<int> col;
    auto square = make(4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}}); // Chu trình chẵn
    auto triangle = make(3, {{0, 1}, {1, 2}, {2, 0}});      // Chu trình lẻ
    std::cout << "Hinh vuong hai phia? " << is_bipartite(square, col) << " | Tam giac? " << is_bipartite(triangle, col) << '\n';
    assert(is_bipartite(square, col) && !is_bipartite(triangle, col));

    std::mt19937 rng(207);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 10);
        std::vector<std::pair<int, int>> e(rng() % 12);
        for (auto &x : e) x = {static_cast<int>(rng() % n), static_cast<int>(rng() % n)};
        auto g = make(n, e);
        bool expected = false; // Vét cạn mọi cách tô 2 màu
        for (int mask = 0; mask < (1 << n) && !expected; ++mask) {
            bool ok = true;
            for (auto [u, v] : e) if (((mask >> u) & 1) == ((mask >> v) & 1)) ok = false;
            expected = ok;
        }
        bool got = is_bipartite(g, col);
        assert(got == expected);
        if (got) for (auto [u, v] : e) assert(col[u] != col[v]);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
