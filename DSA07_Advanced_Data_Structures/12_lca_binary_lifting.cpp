/**
 * @file 12_lca_binary_lifting.cpp
 * @brief Thuật toán 7.12 - LCA bằng Binary Lifting: tổ tiên thứ K và khoảng cách giữa hai đỉnh trong O(log N).
 *
 * Đề bài    : Cây N đỉnh, Q truy vấn: LCA(u, v), tổ tiên thứ k của u, khoảng cách (số cạnh) giữa u và v.
 * Ý tưởng   : up[j][v] = tổ tiên thứ 2^j của v. up[j][v] = up[j-1][ up[j-1][v] ] (nhảy 2^(j-1) hai lần).
 *             - Tổ tiên thứ k: phân tích k thành nhị phân, nhảy theo từng bit 1.
 *             - LCA(u, v): đưa đỉnh sâu hơn lên cùng độ sâu; nếu trùng thì xong. Ngược lại, với j từ lớn tới nhỏ,
 *               nếu up[j][u] != up[j][v] thì cùng nhảy lên. Cuối cùng cha của u là LCA.
 *             - dist(u, v) = depth[u] + depth[v] - 2 * depth[LCA].
 * Độ phức tạp: Tiền xử lý O(N log N) | mỗi truy vấn O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_lca_binary_lifting.cpp -o lca_binary_lifting
 */

#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

class LCA {
public:
    LCA(const std::vector<std::vector<int>> &adj, int root) : n_(static_cast<int>(adj.size())), depth_(n_, 0) {
        LOG_ = 1;
        while ((1 << LOG_) < n_) ++LOG_;
        up_.assign(LOG_ + 1, std::vector<int>(n_, root));
        // DFS bằng stack để không tràn stack với cây sâu
        std::vector<int> st = {root};
        std::vector<bool> seen(n_, false);
        seen[root] = true;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (seen[v]) continue;
                seen[v] = true;
                depth_[v] = depth_[u] + 1;
                up_[0][v] = u;
                st.push_back(v);
            }
        }
        for (int j = 1; j <= LOG_; ++j)
            for (int v = 0; v < n_; ++v) up_[j][v] = up_[j - 1][up_[j - 1][v]];
    }
    int kth_ancestor(int u, int k) const { // -1 nếu không tồn tại
        if (k > depth_[u]) return -1;
        for (int j = 0; k; ++j, k >>= 1)
            if (k & 1) u = up_[j][u];
        return u;
    }
    int lca(int u, int v) const {
        if (depth_[u] < depth_[v]) std::swap(u, v);
        u = kth_ancestor(u, depth_[u] - depth_[v]);
        if (u == v) return u;
        for (int j = LOG_; j >= 0; --j)
            if (up_[j][u] != up_[j][v]) { u = up_[j][u]; v = up_[j][v]; }
        return up_[0][u];
    }
    int dist(int u, int v) const { return depth_[u] + depth_[v] - 2 * depth_[lca(u, v)]; }

private:
    int n_, LOG_;
    std::vector<int> depth_;
    std::vector<std::vector<int>> up_;
};

int main() {
    //        0
    //      /   |
    //     1    2
    //    / |   |
    //   3  4   5
    //      |
    //      6
    std::vector<std::vector<int>> adj = {{1, 2}, {0, 3, 4}, {0, 5}, {1}, {1, 6}, {2}, {4}};
    LCA l(adj, 0);
    std::cout << "LCA(6, 3) = " << l.lca(6, 3) << ", LCA(6, 5) = " << l.lca(6, 5)
              << ", dist(6, 5) = " << l.dist(6, 5) << '\n';
    assert(l.lca(6, 3) == 1 && l.lca(6, 5) == 0 && l.dist(6, 5) == 5 && l.kth_ancestor(6, 2) == 1);
    assert(l.kth_ancestor(6, 4) == -1);

    std::mt19937 rng(182);
    for (int t = 0; t < 30; ++t) {
        int n = 1 + static_cast<int>(rng() % 300);
        std::vector<std::vector<int>> g(n);
        std::vector<int> par(n, -1);
        for (int v = 1; v < n; ++v) {
            par[v] = (rng() % 3 == 0) ? v - 1 : static_cast<int>(rng() % v); // Trộn cây sâu và cây rộng
            g[v].push_back(par[v]);
            g[par[v]].push_back(v);
        }
        LCA lc(g, 0);
        for (int q = 0; q < 200; ++q) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            std::vector<bool> anc(n, false);
            for (int x = u; x != -1; x = par[x]) anc[x] = true;
            int w = v;
            while (!anc[w]) w = par[w];
            assert(lc.lca(u, v) == w);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
