/**
 * @file 05_dominator_tree.cpp
 * @brief Thuật toán 19.5 - Cây chi phối (Dominator Tree) bằng thuật toán lặp Cooper-Harvey-Kennedy.
 *
 * Đề bài    : Đồ thị có hướng với đỉnh gốc r. Đỉnh d CHI PHỐI v nếu MỌI đường đi từ r tới v đều qua d.
 *             Tìm idom(v) = đỉnh chi phối trực tiếp (gần v nhất, khác v). Các cạnh idom(v) -> v tạo thành cây chi phối.
 *             Ứng dụng: trình biên dịch (dạng SSA, tối ưu vòng lặp), tìm "điểm nghẽn" bắt buộc phải qua trong mạng/luồng điều khiển.
 * Ý tưởng   : Duyệt đỉnh theo thứ tự hậu tố ngược (reverse postorder) từ r. Lặp tới khi ổn định:
 *               idom(v) = giao (intersect) của idom các đỉnh tiền nhiệm đã xử lý của v.
 *             intersect(a, b): leo hai con trỏ lên cây theo số thứ tự hậu tố cho tới khi gặp nhau (giống tìm LCA).
 *             Đơn giản hơn Lengauer-Tarjan O(M α(N)) và trên đồ thị thực tế (luồng điều khiển chương trình) chạy rất nhanh.
 *             Kiểm chứng: d chi phối v <=> xóa d thì v không còn tới được từ r.
 * Độ phức tạp: O(N * M) xấu nhất; thường chỉ vài vòng lặp
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_dominator_tree.cpp -o dominator_tree
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

std::vector<int> dominators(const std::vector<std::vector<int>> &adj, int root) { // idom[v], -1 nếu không tới được; idom[root] = root
    const int n = static_cast<int>(adj.size());
    std::vector<int> post(n, -1), order; // số hậu tố
    std::vector<bool> seen(n, false);
    std::vector<std::pair<int, size_t>> st = {{root, 0}};
    seen[root] = true;
    while (!st.empty()) { // DFS lặp lấy thứ tự hậu tố
        auto &[u, i] = st.back();
        if (i < adj[u].size()) {
            int v = adj[u][i++];
            if (!seen[v]) { seen[v] = true; st.push_back({v, 0}); }
        } else {
            post[u] = static_cast<int>(order.size());
            order.push_back(u);
            st.pop_back();
        }
    }
    std::vector<std::vector<int>> pred(n);
    for (int u = 0; u < n; ++u) if (seen[u]) for (int v : adj[u]) pred[v].push_back(u);
    std::vector<int> idom(n, -1);
    idom[root] = root;
    auto intersect = [&](int a, int b) {
        while (a != b) {
            while (post[a] < post[b]) a = idom[a];
            while (post[b] < post[a]) b = idom[b];
        }
        return a;
    };
    for (bool changed = true; changed;) {
        changed = false;
        for (auto it = order.rbegin(); it != order.rend(); ++it) { // Hậu tố ngược
            int v = *it;
            if (v == root) continue;
            int new_idom = -1;
            for (int p : pred[v]) {
                if (idom[p] == -1) continue; // Chưa xử lý
                new_idom = (new_idom == -1) ? p : intersect(p, new_idom);
            }
            if (new_idom != idom[v]) { idom[v] = new_idom; changed = true; }
        }
    }
    return idom;
}

static bool reachable_without(const std::vector<std::vector<int>> &adj, int root, int banned, int target) {
    if (root == banned) return false;
    std::vector<bool> seen(adj.size(), false);
    std::vector<int> st = {root};
    seen[root] = true;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        if (u == target) return true;
        for (int v : adj[u]) if (v != banned && !seen[v]) { seen[v] = true; st.push_back(v); }
    }
    return false;
}

int main() {
    // 0 -> 1 -> {2, 3} -> 4 -> 5 ; 2 -> 5
    std::vector<std::vector<int>> g = {{1}, {2, 3}, {4, 5}, {4}, {5}, {}};
    auto idom = dominators(g, 0);
    std::cout << "idom:";
    for (int v = 0; v < 6; ++v) std::cout << ' ' << v << "->" << idom[v];
    std::cout << '\n';
    assert(idom[1] == 0 && idom[2] == 1 && idom[3] == 1 && idom[4] == 1 && idom[5] == 1);

    std::mt19937 rng(1905);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 9);
        std::vector<std::vector<int>> a(n);
        for (int e = static_cast<int>(rng() % 18); e > 0; --e) a[rng() % n].push_back(static_cast<int>(rng() % n));
        auto id = dominators(a, 0);
        for (int v = 1; v < n; ++v) {
            if (!reachable_without(a, 0, -1, v)) { assert(id[v] == -1); continue; }
            // Tập chi phối của v (khác v): d mà xóa d thì v không tới được
            std::vector<int> doms;
            for (int d = 0; d < n; ++d) if (d != v && !reachable_without(a, 0, d, v)) doms.push_back(d);
            // idom là phần tử chi phối bị mọi phần tử chi phối khác chi phối (gần v nhất)
            int expected = -1;
            for (int d : doms) {
                bool closest = true;
                for (int e : doms) {
                    bool e_dominates_d = d != 0 && !reachable_without(a, 0, e, d); // Gốc 0 không bị ai chi phối
                    if (e != d && !e_dominates_d) closest = false;
                }
                if (closest) expected = d;
            }
            assert(id[v] == expected);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
