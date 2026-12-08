/**
 * @file 09_topological_sort_dfs.cpp
 * @brief Thuật toán 8.9 - Sắp xếp Topo bằng DFS (thứ tự hậu tố đảo ngược) và đếm số thứ tự topo.
 *
 * Đề bài    : (a) Tìm một thứ tự topo bằng DFS. (b) Đếm TẤT CẢ thứ tự topo của DAG nhỏ (N <= 15).
 * Ý tưởng   : (a) Một đỉnh chỉ "hoàn thành" (thoát khỏi DFS) sau khi mọi đỉnh nó trỏ tới đã hoàn thành
 *                 -> thời điểm hoàn thành giảm dần chính là thứ tự topo. Ghi đỉnh vào danh sách lúc thoát
 *                 rồi đảo ngược. Kết hợp tô 3 màu (bài 8.6) để phát hiện chu trình.
 *             (b) DP trên tập con: dp[mask] = số cách sắp các đỉnh trong mask thành tiền tố hợp lệ.
 *                 Đỉnh v được đặt tiếp nếu mọi đỉnh trỏ vào v đều đã nằm trong mask.
 * Độ phức tạp: (a) O(N + M) | (b) O(2^N * N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_topological_sort_dfs.cpp -o topo_dfs
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

static bool dfs(int u, const std::vector<std::vector<int>> &adj, std::vector<int> &color, std::vector<int> &out) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) return false; // Chu trình
        if (color[v] == 0 && !dfs(v, adj, color, out)) return false;
    }
    color[u] = 2;
    out.push_back(u);
    return true;
}

std::vector<int> topo_dfs(const std::vector<std::vector<int>> &adj) {
    std::vector<int> color(adj.size(), 0), out;
    for (int u = 0; u < static_cast<int>(adj.size()); ++u)
        if (color[u] == 0 && !dfs(u, adj, color, out)) return {};
    std::reverse(out.begin(), out.end());
    return out;
}

long long count_topo_orders(const std::vector<std::vector<int>> &adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> need(n, 0); // need[v] = mask các đỉnh phải đứng trước v
    for (int u = 0; u < n; ++u) for (int v : adj[u]) need[v] |= 1 << u;
    std::vector<long long> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (!dp[mask]) continue;
        for (int v = 0; v < n; ++v)
            if (!(mask >> v & 1) && (need[v] & mask) == need[v]) dp[mask | 1 << v] += dp[mask];
    }
    return dp[(1 << n) - 1];
}

int main() {
    std::vector<std::vector<int>> g = {{1, 2}, {3}, {3}, {}}; // 0 -> {1, 2} -> 3
    auto order = topo_dfs(g);
    std::cout << "Thu tu topo (DFS): ";
    for (int v : order) std::cout << v << ' ';
    std::cout << "| so thu tu hop le = " << count_topo_orders(g) << '\n';
    assert(order.front() == 0 && order.back() == 3 && count_topo_orders(g) == 2);
    assert(count_topo_orders(std::vector<std::vector<int>>(4)) == 24); // Không có cạnh: 4! cách
    assert(topo_dfs({{1}, {0}}).empty());

    std::mt19937 rng(209);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 7);
        std::vector<std::vector<int>> a(n);
        for (int u = 0; u < n; ++u)
            for (int v = u + 1; v < n; ++v) if (rng() % 3 == 0) a[u].push_back(v); // Luôn là DAG
        std::vector<int> perm(n);
        std::iota(perm.begin(), perm.end(), 0);
        long long brute = 0;
        do {
            std::vector<int> pos(n);
            for (int i = 0; i < n; ++i) pos[perm[i]] = i;
            bool ok = true;
            for (int u = 0; u < n; ++u) for (int v : a[u]) if (pos[u] > pos[v]) ok = false;
            brute += ok;
        } while (std::next_permutation(perm.begin(), perm.end()));
        assert(count_topo_orders(a) == brute);
        auto ord = topo_dfs(a);
        std::vector<int> pos(n);
        for (int i = 0; i < n; ++i) pos[ord[i]] = i;
        for (int u = 0; u < n; ++u) for (int v : a[u]) assert(pos[u] < pos[v]);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
