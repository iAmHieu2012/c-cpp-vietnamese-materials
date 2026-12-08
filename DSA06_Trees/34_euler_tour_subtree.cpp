/**
 * @file 34_euler_tour_subtree.cpp
 * @brief Thuật toán 6.34 - Euler Tour (thời điểm vào/ra DFS): kiểm tra tổ tiên O(1) và biến cây con thành đoạn mảng.
 *
 * Đề bài    : Cây tổng quát N đỉnh (gốc 0). Trả lời nhanh:
 *             (a) u có phải tổ tiên của v không?  (b) tổng giá trị trên cây con gốc u?
 * Ý tưởng   : DFS gán tin[u] lúc vào và tout[u] lúc ra (sau khi thăm hết con).
 *             - u là tổ tiên của v  <=>  tin[u] <= tin[v] && tout[v] <= tout[u].
 *             - Các đỉnh của cây con gốc u chiếm ĐOẠN LIÊN TIẾP [tin[u], tout[u]] trong thứ tự thăm
 *               -> tổng cây con = tổng đoạn trên mảng phẳng (Prefix Sum, hoặc Fenwick nếu có cập nhật).
 *             Kỹ thuật này biến bài toán trên cây thành bài toán trên mảng.
 * Độ phức tạp: Tiền xử lý O(N) | mỗi truy vấn O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 34_euler_tour_subtree.cpp -o euler_tour_subtree
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class EulerTour {
public:
    EulerTour(const std::vector<std::vector<int>> &children, const std::vector<long long> &value)
        : tin_(children.size()), tout_(children.size()), prefix_(children.size() + 1, 0) {
        std::vector<long long> flat;
        dfs(0, children, value, flat);
        for (size_t i = 0; i < flat.size(); ++i) prefix_[i + 1] = prefix_[i] + flat[i];
    }
    bool is_ancestor(int u, int v) const { return tin_[u] <= tin_[v] && tout_[v] <= tout_[u]; }
    long long subtree_sum(int u) const { return prefix_[tout_[u] + 1] - prefix_[tin_[u]]; }

private:
    void dfs(int u, const std::vector<std::vector<int>> &ch, const std::vector<long long> &val,
             std::vector<long long> &flat) {
        tin_[u] = static_cast<int>(flat.size());
        flat.push_back(val[u]);
        for (int c : ch[u]) dfs(c, ch, val, flat);
        tout_[u] = static_cast<int>(flat.size()) - 1; // Chỉ số cuối cùng thuộc cây con u
    }
    std::vector<int> tin_, tout_;
    std::vector<long long> prefix_;
};

int main() {
    /*        0
            / | \
           1  2  3
          / \     \
         4   5     6      */
    std::vector<std::vector<int>> ch = {{1, 2, 3}, {4, 5}, {}, {6}, {}, {}, {}};
    std::vector<long long> val = {1, 2, 3, 4, 5, 6, 7};
    EulerTour et(ch, val);
    std::cout << "Tong cay con goc 1 = " << et.subtree_sum(1) << ", 0 la to tien cua 6? " << et.is_ancestor(0, 6) << '\n';
    assert(et.subtree_sum(1) == 13 && et.subtree_sum(0) == 28 && et.subtree_sum(3) == 11);
    assert(et.is_ancestor(0, 6) && et.is_ancestor(1, 5) && !et.is_ancestor(1, 6) && et.is_ancestor(2, 2));

    std::mt19937 rng(164);
    for (int t = 0; t < 50; ++t) {
        int n = 1 + static_cast<int>(rng() % 60);
        std::vector<std::vector<int>> c(n);
        std::vector<int> par(n, -1);
        std::vector<long long> v(n);
        for (int i = 1; i < n; ++i) { par[i] = static_cast<int>(rng() % i); c[par[i]].push_back(i); }
        for (auto &x : v) x = static_cast<long long>(rng() % 100);
        EulerTour e(c, v);
        for (int u = 0; u < n; ++u) {
            long long s = 0;
            for (int w = 0; w < n; ++w) {
                bool anc = false;
                for (int x = w; x != -1; x = par[x]) if (x == u) anc = true;
                if (anc) s += v[w];
                assert(e.is_ancestor(u, w) == anc);
            }
            assert(e.subtree_sum(u) == s);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
