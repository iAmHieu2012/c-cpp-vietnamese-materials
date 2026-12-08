/**
 * @file 39_graph_coloring_greedy.cpp
 * @brief Thuật toán 8.39 - Tô màu đồ thị tham lam (Welsh-Powell) và so với số màu tối ưu (vét cạn).
 *
 * Đề bài    : Tô màu đỉnh sao cho hai đỉnh kề nhau khác màu, dùng ít màu nhất có thể.
 *             Ví dụ: xếp lịch thi (đỉnh = môn, cạnh = có sinh viên học cả hai môn, màu = ca thi).
 * Ý tưởng   : Tìm số màu tối thiểu (sắc số) là NP-khó. Thuật toán tham lam: duyệt đỉnh theo thứ tự BẬC GIẢM DẦN
 *             (Welsh-Powell), gán cho mỗi đỉnh màu nhỏ nhất chưa bị hàng xóm dùng.
 *             Bảo đảm: dùng tối đa (bậc lớn nhất + 1) màu. Không bảo đảm tối ưu (xem ví dụ trong test).
 *             Vét cạn cho đồ thị nhỏ: thử k = 1, 2, ... với quay lui (xem thêm nhóm 11, M-Coloring).
 * Độ phức tạp: Tham lam O(N log N + M) | vét cạn O(k^N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 39_graph_coloring_greedy.cpp -o graph_coloring_greedy
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

std::vector<int> greedy_coloring(const std::vector<std::vector<int>> &adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> order(n), color(n, -1);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return adj[a].size() > adj[b].size(); });
    for (int u : order) {
        std::vector<bool> used(n + 1, false);
        for (int v : adj[u]) if (color[v] >= 0) used[color[v]] = true;
        int c = 0;
        while (used[c]) ++c;
        color[u] = c;
    }
    return color;
}

static bool try_color(const std::vector<std::vector<int>> &adj, std::vector<int> &col, int u, int k) {
    if (u == static_cast<int>(adj.size())) return true;
    for (int c = 0; c < k; ++c) {
        bool ok = true;
        for (int v : adj[u]) if (col[v] == c) ok = false;
        if (!ok) continue;
        col[u] = c;
        if (try_color(adj, col, u + 1, k)) return true;
        col[u] = -1;
    }
    return false;
}
int chromatic_number(const std::vector<std::vector<int>> &adj) {
    for (int k = 1;; ++k) {
        std::vector<int> col(adj.size(), -1);
        if (adj.empty() || try_color(adj, col, 0, k)) return adj.empty() ? 0 : k;
    }
}

int main() {
    // Chu trình 5 đỉnh (lẻ) cần 3 màu
    std::vector<std::vector<int>> c5 = {{1, 4}, {0, 2}, {1, 3}, {2, 4}, {3, 0}};
    auto col = greedy_coloring(c5);
    int used = *std::max_element(col.begin(), col.end()) + 1;
    std::cout << "C5: tham lam dung " << used << " mau, toi uu = " << chromatic_number(c5) << '\n';
    assert(used == 3 && chromatic_number(c5) == 3);

    std::mt19937 rng(239);
    int worse = 0;
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 8);
        std::vector<std::vector<int>> g(n);
        for (int u = 0; u < n; ++u)
            for (int v = u + 1; v < n; ++v)
                if (rng() % 2) { g[u].push_back(v); g[v].push_back(u); }
        auto cl = greedy_coloring(g);
        size_t max_deg = 0;
        for (int u = 0; u < n; ++u) {
            max_deg = std::max(max_deg, g[u].size());
            for (int v : g[u]) assert(cl[u] != cl[v]); // Hợp lệ
        }
        int k = *std::max_element(cl.begin(), cl.end()) + 1;
        assert(k <= static_cast<int>(max_deg) + 1 && k >= chromatic_number(g));
        worse += k > chromatic_number(g);
    }
    std::cout << "Trong 300 do thi ngau nhien, tham lam khong toi uu " << worse << " lan\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
