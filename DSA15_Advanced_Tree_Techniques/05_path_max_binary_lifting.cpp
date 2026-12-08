/**
 * @file 05_path_max_binary_lifting.cpp
 * @brief Thuật toán 15.5 - Binary Lifting mang thông tin: cạnh NẶNG NHẤT trên đường đi, ứng dụng cây khung nhỏ thứ hai.
 *
 * Đề bài    : (a) Cây có trọng số cạnh, nhiều truy vấn: cạnh nặng nhất trên đường u-v?
 *             (b) Với mỗi cạnh (u, v, w) KHÔNG thuộc MST: nếu BẮT BUỘC dùng cạnh này thì MST nhỏ nhất nặng bao nhiêu?
 *                 (= MST + w - cạnh nặng nhất trên đường u-v trong MST). Lấy min trên mọi cạnh -> MST nhỏ thứ hai.
 * Ý tưởng   : Ngoài up[j][v] (tổ tiên thứ 2^j), lưu mx[j][v] = cạnh nặng nhất trên đoạn nhảy đó:
 *             mx[j][v] = max(mx[j-1][v], mx[j-1][up[j-1][v]]). Khi nhảy để tìm LCA, gom max của các đoạn đã nhảy.
 *             Cùng cách làm với min, tổng, gcd... (mọi phép kết hợp được).
 * Độ phức tạp: Tiền xử lý O(N log N) | mỗi truy vấn O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 05_path_max_binary_lifting.cpp -o path_max
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

class PathMax {
public:
    explicit PathMax(const std::vector<std::vector<std::pair<int, int>>> &adj) : n_(static_cast<int>(adj.size())), depth_(n_, 0) {
        LOG_ = 1;
        while ((1 << LOG_) < n_) ++LOG_;
        up_.assign(LOG_ + 1, std::vector<int>(n_, 0));
        mx_.assign(LOG_ + 1, std::vector<int>(n_, INT_MIN));
        std::vector<int> order = {0};
        std::vector<bool> seen(n_, false);
        seen[0] = true;
        for (size_t i = 0; i < order.size(); ++i)
            for (auto [v, w] : adj[order[i]])
                if (!seen[v]) { seen[v] = true; up_[0][v] = order[i]; mx_[0][v] = w; depth_[v] = depth_[order[i]] + 1; order.push_back(v); }
        for (int j = 1; j <= LOG_; ++j)
            for (int v = 0; v < n_; ++v) {
                up_[j][v] = up_[j - 1][up_[j - 1][v]];
                mx_[j][v] = std::max(mx_[j - 1][v], mx_[j - 1][up_[j - 1][v]]);
            }
    }
    int query(int a, int b) const { // cạnh nặng nhất trên đường a-b (INT_MIN nếu a == b)
        int best = INT_MIN;
        if (depth_[a] < depth_[b]) std::swap(a, b);
        for (int j = LOG_; j >= 0; --j)
            if (depth_[a] - (1 << j) >= depth_[b]) { best = std::max(best, mx_[j][a]); a = up_[j][a]; }
        if (a == b) return best;
        for (int j = LOG_; j >= 0; --j)
            if (up_[j][a] != up_[j][b]) {
                best = std::max({best, mx_[j][a], mx_[j][b]});
                a = up_[j][a];
                b = up_[j][b];
            }
        return std::max({best, mx_[0][a], mx_[0][b]});
    }

private:
    int n_, LOG_;
    std::vector<int> depth_;
    std::vector<std::vector<int>> up_, mx_;
};

using Edge = std::array<int, 3>;

static int find(std::vector<int> &p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

// Trả về (MST, MST nhỏ thứ hai không bằng chính nó nếu có; -1 nếu không có cây khung thứ hai)
std::pair<long long, long long> second_best_mst(int n, std::vector<Edge> e) {
    std::sort(e.begin(), e.end(), [](const Edge &a, const Edge &b) { return a[2] < b[2]; });
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    std::vector<std::vector<std::pair<int, int>>> tree(n);
    std::vector<bool> used(e.size(), false);
    long long mst = 0;
    for (size_t i = 0; i < e.size(); ++i) {
        int a = find(p, e[i][0]), b = find(p, e[i][1]);
        if (a == b) continue;
        p[a] = b;
        used[i] = true;
        mst += e[i][2];
        tree[e[i][0]].push_back({e[i][1], e[i][2]});
        tree[e[i][1]].push_back({e[i][0], e[i][2]});
    }
    PathMax pm(tree);
    long long second = -1;
    for (size_t i = 0; i < e.size(); ++i) {
        if (used[i] || e[i][0] == e[i][1]) continue;
        long long cand = mst + e[i][2] - pm.query(e[i][0], e[i][1]);
        if (second < 0 || cand < second) second = cand;
    }
    return {mst, second};
}

int main() {
    std::vector<Edge> e = {{0, 1, 1}, {1, 2, 2}, {0, 2, 3}, {2, 3, 4}, {1, 3, 5}};
    auto [m1, m2] = second_best_mst(4, e);
    std::cout << "MST = " << m1 << ", MST nho thu hai = " << m2 << '\n';
    assert(m1 == 7 && m2 == 8);

    std::mt19937 rng(1505);
    for (int t = 0; t < 300; ++t) {
        int n = 2 + static_cast<int>(rng() % 7);
        std::vector<Edge> ed;
        for (int v = 1; v < n; ++v) ed.push_back({static_cast<int>(rng() % v), v, static_cast<int>(rng() % 20)}); // Bảo đảm liên thông
        for (int k = static_cast<int>(rng() % 6); k > 0; --k) {
            int a = static_cast<int>(rng() % n), b = static_cast<int>(rng() % n);
            if (a != b) ed.push_back({a, b, static_cast<int>(rng() % 20)});
        }
        // Vét cạn mọi tập n-1 cạnh tạo thành cây khung, lấy hai giá trị nhỏ nhất (theo tập cạnh khác nhau)
        int m = static_cast<int>(ed.size());
        std::vector<long long> weights;
        for (int mask = 0; mask < (1 << m); ++mask) {
            if (__builtin_popcount(mask) != n - 1) continue;
            std::vector<int> p(n);
            std::iota(p.begin(), p.end(), 0);
            bool ok = true;
            long long w = 0;
            for (int i = 0; i < m && ok; ++i)
                if (mask >> i & 1) { int a = find(p, ed[i][0]), b = find(p, ed[i][1]); if (a == b) ok = false; else { p[a] = b; w += ed[i][2]; } }
            if (ok) weights.push_back(w);
        }
        std::sort(weights.begin(), weights.end());
        auto [x, y] = second_best_mst(n, ed);
        assert(x == weights[0] && y == (weights.size() > 1 ? weights[1] : -1));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
