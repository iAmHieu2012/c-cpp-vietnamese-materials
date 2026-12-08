/**
 * @file 02_centroid_decomposition.cpp
 * @brief Thuật toán 15.2 - Centroid Decomposition: tô đỏ đỉnh và hỏi khoảng cách tới đỉnh đỏ gần nhất (Xenia and Tree).
 *
 * Đề bài    : Cây N đỉnh, ban đầu chỉ đỉnh 0 màu đỏ. Thao tác: (1) tô đỏ đỉnh u; (2) khoảng cách từ u tới đỉnh đỏ gần nhất.
 * Ý tưởng   : Centroid của cây = đỉnh mà khi xóa đi, mọi cây con còn lại có <= N/2 đỉnh (luôn tồn tại).
 *             Chọn centroid làm gốc, xóa nó, đệ quy cho từng phần -> "cây centroid" cao O(log N).
 *             Tính chất then chốt: đường đi giữa u và v trong cây gốc luôn đi qua tổ tiên chung c (trong cây centroid)
 *             của u và v -> dist(u, v) = dist(u, c) + dist(c, v).
 *             Lưu best[c] = khoảng cách nhỏ nhất từ c tới một đỉnh đỏ trong "vùng" của c.
 *             Tô đỏ u: duyệt mọi tổ tiên c của u trong cây centroid, best[c] = min(best[c], dist(u, c)).
 *             Truy vấn u: min over tổ tiên c của best[c] + dist(u, c). Mỗi thao tác O(log N) tổ tiên.
 *             Khoảng cách dist(u, c) tính trước cho mọi tổ tiên (O(N log N) bộ nhớ).
 * Độ phức tạp: Xây dựng O(N log N) | mỗi thao tác O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 02_centroid_decomposition.cpp -o centroid_decomposition
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

class CentroidDecomposition {
public:
    explicit CentroidDecomposition(const std::vector<std::vector<int>> &adj)
        : adj_(adj), n_(static_cast<int>(adj.size())), removed_(n_, false), sz_(n_), anc_(n_), best_(n_, INT_MAX / 2) {
        build(0);
    }
    void paint(int u) {
        for (auto [c, d] : anc_[u]) best_[c] = std::min(best_[c], d);
    }
    int nearest(int u) const {
        int res = INT_MAX / 2;
        for (auto [c, d] : anc_[u]) res = std::min(res, best_[c] + d);
        return res;
    }

private:
    int calc_size(int root) { // BFS tính kích thước trong phần chưa xóa, trả về số đỉnh
        std::vector<int> order = {root}, par = {-1};
        for (size_t i = 0; i < order.size(); ++i)
            for (int v : adj_[order[i]])
                if (!removed_[v] && v != par[i]) { order.push_back(v); par.push_back(order[i]); }
        for (size_t i = order.size(); i-- > 0;) {
            sz_[order[i]] = 1;
            for (int v : adj_[order[i]]) if (!removed_[v] && v != par[i]) sz_[order[i]] += sz_[v];
        }
        // Lưu tạm cha để tìm centroid
        tmp_par_.clear();
        for (size_t i = 0; i < order.size(); ++i) tmp_par_.push_back({order[i], par[i]});
        return static_cast<int>(order.size());
    }
    int find_centroid(int root) {
        int total = calc_size(root);
        for (auto [u, p] : tmp_par_) {
            int biggest = total - sz_[u]; // phần phía cha
            for (int v : adj_[u]) if (!removed_[v] && v != p) biggest = std::max(biggest, sz_[v]);
            if (biggest <= total / 2) return u;
        }
        return root;
    }
    void build(int start) {
        std::vector<int> todo = {start};
        mark_.assign(n_, false);
        while (!todo.empty()) {
            int c = find_centroid(todo.back());
            todo.pop_back();
            // BFS từ c trong vùng chưa xóa: ghi (c, khoảng cách) vào danh sách tổ tiên của từng đỉnh
            std::vector<std::pair<int, int>> bfs = {{c, 0}};
            mark_[c] = true;
            for (size_t i = 0; i < bfs.size(); ++i) {
                auto [u, d] = bfs[i];
                anc_[u].push_back({c, d});
                for (int v : adj_[u])
                    if (!removed_[v] && !mark_[v]) { mark_[v] = true; bfs.push_back({v, d + 1}); }
            }
            for (auto &x : bfs) mark_[x.first] = false; // Xóa đánh dấu chỉ trong vùng vừa duyệt
            removed_[c] = true;
            for (int v : adj_[c]) if (!removed_[v]) todo.push_back(v);
        }
    }
    const std::vector<std::vector<int>> &adj_;
    int n_;
    std::vector<bool> removed_, mark_;
    std::vector<int> sz_;
    std::vector<std::pair<int, int>> tmp_par_;
    std::vector<std::vector<std::pair<int, int>>> anc_; // anc_[u] = (tổ tiên centroid, khoảng cách)
    std::vector<int> best_;
};

int main() {
    std::mt19937 rng(1502);
    for (int t = 0; t < 40; ++t) {
        int n = 1 + static_cast<int>(rng() % 150);
        std::vector<std::vector<int>> adj(n);
        for (int v = 1; v < n; ++v) {
            int p = (rng() % 3) ? static_cast<int>(rng() % v) : v - 1;
            adj[v].push_back(p);
            adj[p].push_back(v);
        }
        CentroidDecomposition cd(adj);
        std::vector<bool> red(n, false);
        red[0] = true;
        cd.paint(0);
        for (int op = 0; op < 300; ++op) {
            int u = static_cast<int>(rng() % n);
            if (rng() % 3 == 0) { red[u] = true; cd.paint(u); continue; }
            std::vector<int> d(n, -1); // BFS vét cạn
            std::queue<int> q;
            q.push(u);
            d[u] = 0;
            int ans = -1;
            while (!q.empty() && ans < 0) {
                int x = q.front();
                q.pop();
                if (red[x]) ans = d[x];
                for (int y : adj[x]) if (d[y] < 0) { d[y] = d[x] + 1; q.push(y); }
            }
            assert(cd.nearest(u) == ans);
        }
    }
    std::cout << "Xenia and Tree: khop BFS vet can tren 40 cay ngau nhien\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
