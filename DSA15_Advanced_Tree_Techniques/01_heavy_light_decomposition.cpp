/**
 * @file 01_heavy_light_decomposition.cpp
 * @brief Thuật toán 15.1 - Heavy-Light Decomposition (HLD): cập nhật giá trị đỉnh và truy vấn tổng/max trên ĐƯỜNG ĐI u-v trong O(log^2 N).
 *
 * Đề bài    : Cây N đỉnh có giá trị. Thao tác: (1) đổi giá trị đỉnh u; (2) tổng và max giá trị các đỉnh trên đường đi u -> v.
 *             Euler Tour (nhóm 6, bài 34) chỉ xử lý được CÂY CON, không xử lý được ĐƯỜNG ĐI.
 * Ý tưởng   : Với mỗi đỉnh, con có cây con LỚN NHẤT là con "nặng", các con khác "nhẹ". Nối cạnh nặng thành các CHUỖI.
 *             Đi từ một đỉnh lên gốc chỉ qua tối đa O(log N) cạnh nhẹ (mỗi cạnh nhẹ làm kích thước cây con ít nhất gấp đôi)
 *             -> đường đi u-v cắt thành O(log N) đoạn chuỗi.
 *             Đánh số DFS ưu tiên con nặng trước -> mỗi chuỗi là một ĐOẠN LIÊN TIẾP trong mảng -> dùng Segment Tree.
 *             Truy vấn: trong khi u, v khác chuỗi, nhảy đỉnh có đầu chuỗi SÂU hơn lên trên, cộng đoạn của chuỗi đó.
 * Độ phức tạp: O(log^2 N) mỗi truy vấn đường đi | O(log N) cập nhật
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 01_heavy_light_decomposition.cpp -o hld
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

class HLD {
public:
    HLD(const std::vector<std::vector<int>> &adj, const std::vector<long long> &val)
        : n_(static_cast<int>(adj.size())), parent_(n_, -1), depth_(n_, 0), heavy_(n_, -1), head_(n_), pos_(n_),
          sum_(2 * n_, 0), mx_(2 * n_, LLONG_MIN) {
        // Thứ tự BFS để tính kích thước cây con mà không đệ quy
        std::vector<int> order = {0}, sz(n_, 1);
        for (size_t i = 0; i < order.size(); ++i)
            for (int v : adj[order[i]])
                if (v != parent_[order[i]]) { parent_[v] = order[i]; depth_[v] = depth_[order[i]] + 1; order.push_back(v); }
        for (int i = n_ - 1; i > 0; --i) sz[parent_[order[i]]] += sz[order[i]];
        for (int u : order) {
            int best = 0;
            for (int v : adj[u]) if (v != parent_[u] && sz[v] > best) { best = sz[v]; heavy_[u] = v; }
        }
        // Gán head và pos: mỗi chuỗi nặng nằm liên tiếp
        int cur = 0;
        std::vector<int> st = {0};
        while (!st.empty()) {
            int h = st.back();
            st.pop_back();
            for (int u = h; u != -1; u = heavy_[u]) {
                head_[u] = h;
                pos_[u] = cur++;
                for (int v : adj[u]) if (v != parent_[u] && v != heavy_[u]) st.push_back(v); // Đầu chuỗi mới
            }
        }
        for (int u = 0; u < n_; ++u) set(u, val[u]);
    }

    void set(int u, long long value) {
        int i = pos_[u] + n_;
        sum_[i] = mx_[i] = value;
        for (i /= 2; i >= 1; i /= 2) { sum_[i] = sum_[2 * i] + sum_[2 * i + 1]; mx_[i] = std::max(mx_[2 * i], mx_[2 * i + 1]); }
    }

    std::pair<long long, long long> path(int u, int v) const { // (tổng, max) trên đường u-v
        long long s = 0, m = LLONG_MIN;
        auto take = [&](int l, int r) { auto [a, b] = range(l, r); s += a; m = std::max(m, b); };
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] < depth_[head_[v]]) std::swap(u, v);
            take(pos_[head_[u]], pos_[u]);
            u = parent_[head_[u]];
        }
        if (depth_[u] > depth_[v]) std::swap(u, v);
        take(pos_[u], pos_[v]);
        return {s, m};
    }

private:
    std::pair<long long, long long> range(int l, int r) const { // [l, r] trên Segment Tree từ dưới lên
        long long s = 0, m = LLONG_MIN;
        for (l += n_, r += n_ + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) { s += sum_[l]; m = std::max(m, mx_[l]); ++l; }
            if (r & 1) { --r; s += sum_[r]; m = std::max(m, mx_[r]); }
        }
        return {s, m};
    }
    int n_;
    std::vector<int> parent_, depth_, heavy_, head_, pos_;
    std::vector<long long> sum_, mx_;
};

int main() {
    std::mt19937 rng(1501);
    for (int t = 0; t < 40; ++t) {
        int n = 1 + static_cast<int>(rng() % 200);
        std::vector<std::vector<int>> adj(n);
        std::vector<int> par(n, -1);
        for (int v = 1; v < n; ++v) {
            par[v] = (rng() % 3) ? static_cast<int>(rng() % v) : v - 1; // Trộn cây sâu và rộng
            adj[v].push_back(par[v]);
            adj[par[v]].push_back(v);
        }
        std::vector<long long> val(n);
        for (auto &x : val) x = static_cast<long long>(rng() % 201) - 100;
        HLD h(adj, val);
        for (int op = 0; op < 300; ++op) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            if (rng() % 3 == 0) { val[u] = static_cast<long long>(rng() % 201) - 100; h.set(u, val[u]); continue; }
            // Vét cạn: lấy đường đi qua tổ tiên chung
            std::vector<int> pu, pv;
            for (int x = u; x != -1; x = par[x]) pu.push_back(x);
            for (int x = v; x != -1; x = par[x]) pv.push_back(x);
            while (pu.size() > 1 && pv.size() > 1 && pu[pu.size() - 2] == pv[pv.size() - 2]) { pu.pop_back(); pv.pop_back(); }
            long long s = 0, m = LLONG_MIN;
            for (int x : pu) { s += val[x]; m = std::max(m, val[x]); }
            for (size_t i = 0; i + 1 < pv.size(); ++i) { s += val[pv[i]]; m = std::max(m, val[pv[i]]); } // Bỏ LCA lặp lại
            assert(h.path(u, v) == std::make_pair(s, m));
        }
    }
    // Cây dạng đường thẳng 10^5 đỉnh: không đệ quy nên không tràn stack
    int n = 100000;
    std::vector<std::vector<int>> line(n);
    for (int i = 1; i < n; ++i) { line[i].push_back(i - 1); line[i - 1].push_back(i); }
    HLD big(line, std::vector<long long>(n, 1));
    assert(big.path(0, n - 1).first == n);
    std::cout << "Cay duong thang 10^5 dinh: tong duong di 0 -> 99999 = " << big.path(0, n - 1).first << '\n';
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
