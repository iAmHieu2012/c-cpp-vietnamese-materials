/**
 * @file 22_kosaraju_scc.cpp
 * @brief Thuật toán 8.22 - SCC bằng Kosaraju (hai lần DFS) và dựng đồ thị nén (Condensation DAG).
 *
 * Đề bài    : Tìm các SCC, rồi gộp mỗi SCC thành một đỉnh để được DAG.
 *             Ứng dụng: "cần thêm ít nhất bao nhiêu cạnh để đồ thị liên thông mạnh?"
 *             = max(số đỉnh nén có bậc vào 0, số đỉnh nén có bậc ra 0) (khi có hơn 1 SCC).
 * Ý tưởng   : Lần 1: DFS trên đồ thị gốc, ghi đỉnh theo thứ tự HOÀN THÀNH.
 *             Lần 2: DFS trên đồ thị ĐẢO CHIỀU, lấy đỉnh theo thứ tự hoàn thành GIẢM dần; mỗi lần DFS mới
 *             thu đúng một SCC. Lý do: đỉnh hoàn thành muộn nhất thuộc SCC "nguồn"; trên đồ thị đảo,
 *             SCC nguồn trở thành SCC "đích" nên DFS không tràn sang SCC khác.
 *             Dễ hiểu hơn Tarjan; cùng độ phức tạp nhưng cần lưu thêm đồ thị đảo.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 22_kosaraju_scc.cpp -o kosaraju_scc
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <set>
#include <utility>
#include <vector>

struct SCCResult {
    int count;
    std::vector<int> comp;
};

SCCResult kosaraju(const std::vector<std::vector<int>> &adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<std::vector<int>> radj(n);
    for (int u = 0; u < n; ++u) for (int v : adj[u]) radj[v].push_back(u);

    std::vector<int> order;
    std::vector<bool> seen(n, false);
    // Lần 1 (bản lặp): thứ tự hoàn thành
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        std::vector<std::pair<int, size_t>> st = {{s, 0}};
        seen[s] = true;
        while (!st.empty()) {
            auto &[u, i] = st.back();
            if (i < adj[u].size()) {
                int v = adj[u][i++];
                if (!seen[v]) { seen[v] = true; st.push_back({v, 0}); }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }
    // Lần 2: trên đồ thị đảo, theo thứ tự hoàn thành giảm dần
    SCCResult r{0, std::vector<int>(n, -1)};
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        if (r.comp[*it] != -1) continue;
        std::vector<int> st = {*it};
        r.comp[*it] = r.count;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : radj[u]) if (r.comp[v] == -1) { r.comp[v] = r.count; st.push_back(v); }
        }
        ++r.count;
    }
    return r;
}

int edges_to_make_strongly_connected(const std::vector<std::vector<int>> &adj) {
    SCCResult r = kosaraju(adj);
    if (r.count == 1) return 0;
    std::vector<int> in(r.count, 0), out(r.count, 0);
    for (int u = 0; u < static_cast<int>(adj.size()); ++u)
        for (int v : adj[u])
            if (r.comp[u] != r.comp[v]) { ++out[r.comp[u]]; ++in[r.comp[v]]; }
    int sources = 0, sinks = 0;
    for (int c = 0; c < r.count; ++c) { sources += in[c] == 0; sinks += out[c] == 0; }
    return std::max(sources, sinks);
}

int main() {
    std::vector<std::vector<int>> g = {{1}, {2}, {0, 3}, {4}, {3, 5}, {}};
    auto r = kosaraju(g);
    std::cout << "So SCC = " << r.count << ", can them " << edges_to_make_strongly_connected(g)
              << " canh de lien thong manh\n";
    assert(r.count == 3 && r.comp[0] == r.comp[1] && r.comp[3] == r.comp[4] && r.comp[5] != r.comp[3]);
    assert(edges_to_make_strongly_connected(g) == 1); // Thêm 5 -> 0
    assert(edges_to_make_strongly_connected({{1}, {2}, {0}}) == 0);
    assert(edges_to_make_strongly_connected({{}, {}, {}}) == 3); // 3 đỉnh rời: cần chu trình 3 cạnh
    // SCC theo Kosaraju được đánh số theo thứ tự topo của đồ thị nén
    for (int u = 0; u < 6; ++u) for (int v : g[u]) assert(r.comp[u] <= r.comp[v]);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
