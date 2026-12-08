/**
 * @file 04_virtual_tree.cpp
 * @brief Thuật toán 15.4 - Cây ảo (Virtual Tree / Auxiliary Tree): trả lời truy vấn trên K đỉnh "quan trọng" trong O(K log N).
 *
 * Đề bài    : Cây N đỉnh có trọng số cạnh. Mỗi truy vấn cho tập K đỉnh; tính tổng trọng số nhỏ nhất của cây con nối tất cả
 *             K đỉnh này (cây Steiner trên cây). Tổng K của mọi truy vấn <= 10^5, nên không thể duyệt cả cây mỗi lần.
 * Ý tưởng   : Cây ảo chỉ giữ các đỉnh quan trọng + LCA của các cặp kề nhau theo thứ tự DFS (tin). Tối đa 2K - 1 đỉnh,
 *             cạnh của cây ảo là đường đi nén trong cây gốc (trọng số = hiệu độ sâu có trọng số).
 *             Dựng: sắp K đỉnh theo tin, thêm LCA các cặp kề, sắp lại và khử trùng; cha của mỗi đỉnh (trừ đầu) trong
 *             cây ảo là LCA(đỉnh trước, đỉnh hiện tại).
 *             Cây Steiner = tổng mọi cạnh của cây ảo (các đỉnh lá của cây ảo đều là đỉnh quan trọng).
 * Độ phức tạp: O(K log N) mỗi truy vấn (sau tiền xử lý LCA O(N log N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 04_virtual_tree.cpp -o virtual_tree
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

class VirtualTree {
public:
    explicit VirtualTree(const std::vector<std::vector<std::pair<int, long long>>> &adj)
        : n_(static_cast<int>(adj.size())), tin_(n_), depth_(n_, 0), wdepth_(n_, 0) {
        LOG_ = 1;
        while ((1 << LOG_) < n_) ++LOG_;
        up_.assign(LOG_ + 1, std::vector<int>(n_, 0));
        // DFS lặp gán tin theo thứ tự trước (preorder)
        std::vector<int> st = {0};
        std::vector<bool> seen(n_, false);
        seen[0] = true;
        int timer = 0;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            tin_[u] = timer++;
            for (auto [v, w] : adj[u])
                if (!seen[v]) {
                    seen[v] = true;
                    up_[0][v] = u;
                    depth_[v] = depth_[u] + 1;
                    wdepth_[v] = wdepth_[u] + w;
                    st.push_back(v);
                }
        }
        for (int j = 1; j <= LOG_; ++j)
            for (int v = 0; v < n_; ++v) up_[j][v] = up_[j - 1][up_[j - 1][v]];
    }

    int lca(int a, int b) const {
        if (depth_[a] < depth_[b]) std::swap(a, b);
        for (int j = LOG_; j >= 0; --j) if (depth_[a] - (1 << j) >= depth_[b]) a = up_[j][a];
        if (a == b) return a;
        for (int j = LOG_; j >= 0; --j) if (up_[j][a] != up_[j][b]) { a = up_[j][a]; b = up_[j][b]; }
        return up_[0][a];
    }

    long long steiner_weight(std::vector<int> key) const {
        if (key.size() <= 1) return 0;
        auto by_tin = [&](int a, int b) { return tin_[a] < tin_[b]; };
        std::sort(key.begin(), key.end(), by_tin);
        size_t k = key.size();
        for (size_t i = 0; i + 1 < k; ++i) key.push_back(lca(key[i], key[i + 1]));
        std::sort(key.begin(), key.end(), by_tin);
        key.erase(std::unique(key.begin(), key.end()), key.end());
        long long total = 0;
        for (size_t i = 1; i < key.size(); ++i) {
            int p = lca(key[i - 1], key[i]); // Cha trong cây ảo
            total += wdepth_[key[i]] - wdepth_[p];
        }
        return total;
    }

private:
    int n_, LOG_;
    std::vector<int> tin_, depth_;
    std::vector<long long> wdepth_;
    std::vector<std::vector<int>> up_;
};

int main() {
    std::mt19937 rng(1504);
    for (int t = 0; t < 40; ++t) {
        int n = 1 + static_cast<int>(rng() % 120);
        std::vector<std::vector<std::pair<int, long long>>> adj(n);
        std::vector<int> par(n, -1);
        std::vector<long long> pw(n, 0);
        for (int v = 1; v < n; ++v) {
            par[v] = static_cast<int>(rng() % v);
            pw[v] = 1 + static_cast<long long>(rng() % 20);
            adj[v].push_back({par[v], pw[v]});
            adj[par[v]].push_back({v, pw[v]});
        }
        VirtualTree vt(adj);
        for (int q = 0; q < 100; ++q) {
            std::vector<int> key(1 + rng() % std::min(n, 8));
            for (int &x : key) x = static_cast<int>(rng() % n);
            // Vét cạn: cạnh (v, par[v]) thuộc cây Steiner <=> cây con của v chứa một số nhưng không phải tất cả đỉnh khóa
            std::vector<int> cnt(n, 0);
            std::vector<bool> is_key(n, false);
            for (int x : key) is_key[x] = true;
            int total_keys = 0;
            for (int v = 0; v < n; ++v) total_keys += is_key[v];
            for (int v = 0; v < n; ++v)
                if (is_key[v]) for (int x = v; x != -1; x = par[x]) ++cnt[x];
            long long expected = 0;
            for (int v = 1; v < n; ++v) if (cnt[v] > 0 && cnt[v] < total_keys) expected += pw[v];
            assert(vt.steiner_weight(key) == expected);
        }
    }
    std::cout << "Cay Steiner qua cay ao: khop vet can tren 4000 truy van\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
