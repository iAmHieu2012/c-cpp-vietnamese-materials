/**
 * @file 03_dfs.cpp
 * @brief Thuật toán 8.3 - Duyệt theo chiều sâu (DFS): bản đệ quy, bản dùng stack, và thứ tự vào/ra.
 *
 * Đề bài    : Liệt kê các đỉnh đến được từ s theo thứ tự DFS; ghi lại thời điểm vào (tin) và ra (tout).
 * Ý tưởng   : Đi sâu nhất có thể theo một nhánh rồi mới quay lui.
 *             - Đệ quy: gọn, nhưng đồ thị dạng đường dài 10^6 đỉnh sẽ TRÀN call stack (~8 MB mặc định).
 *             - Stack tự quản lý: an toàn. Để giữ ĐÚNG thứ tự giống bản đệ quy, lưu (đỉnh, chỉ số cạnh kế tiếp).
 *             tin/tout dùng cho: phân loại cạnh, tìm chu trình, sắp xếp topo, cầu/khớp (các bài sau).
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_dfs.cpp -o dfs
 */

#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

void dfs_recursive(const std::vector<std::vector<int>> &adj, int u, std::vector<bool> &seen, std::vector<int> &order) {
    seen[u] = true;
    order.push_back(u);
    for (int v : adj[u])
        if (!seen[v]) dfs_recursive(adj, v, seen, order);
}

// Bản lặp cho ra CÙNG thứ tự với bản đệ quy, kèm thời điểm vào/ra
std::vector<int> dfs_iterative(const std::vector<std::vector<int>> &adj, int s, std::vector<int> &tin, std::vector<int> &tout) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> order;
    std::vector<size_t> next_edge(n, 0);
    std::vector<bool> seen(n, false);
    tin.assign(n, -1);
    tout.assign(n, -1);
    int timer = 0;
    std::vector<int> st = {s};
    seen[s] = true;
    tin[s] = timer++;
    order.push_back(s);
    while (!st.empty()) {
        int u = st.back();
        if (next_edge[u] < adj[u].size()) {
            int v = adj[u][next_edge[u]++];
            if (!seen[v]) {
                seen[v] = true;
                tin[v] = timer++;
                order.push_back(v);
                st.push_back(v);
            }
        } else {
            tout[u] = timer++;
            st.pop_back();
        }
    }
    return order;
}

int main() {
    std::vector<std::vector<int>> adj = {{1, 2}, {3}, {4}, {}, {3}};
    std::vector<bool> seen(5, false);
    std::vector<int> rec, tin, tout;
    dfs_recursive(adj, 0, seen, rec);
    auto it = dfs_iterative(adj, 0, tin, tout);
    std::cout << "Thu tu DFS: ";
    for (int v : it) std::cout << v << ' ';
    std::cout << '\n';
    assert(rec == std::vector<int>({0, 1, 3, 2, 4}) && it == rec);
    assert(tin[0] < tin[3] && tout[3] < tout[0]); // 3 nằm trong cây DFS của 0

    std::mt19937 rng(203);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 20);
        std::vector<std::vector<int>> g(n);
        for (int e = static_cast<int>(rng() % (3 * n)); e > 0; --e) g[rng() % n].push_back(static_cast<int>(rng() % n));
        std::vector<bool> s2(n, false);
        std::vector<int> a, ti, to;
        dfs_recursive(g, 0, s2, a);
        assert(dfs_iterative(g, 0, ti, to) == a);
    }
    // Đường dài 10^6 đỉnh: bản lặp chạy tốt
    const int N = 1000000;
    std::vector<std::vector<int>> path(N);
    for (int i = 0; i + 1 < N; ++i) path[i].push_back(i + 1);
    std::vector<int> ti, to;
    assert(dfs_iterative(path, 0, ti, to).size() == static_cast<size_t>(N));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
