/**
 * @file 21_tarjan_scc.cpp
 * @brief Thuật toán 8.21 - Thành phần liên thông mạnh (SCC) bằng thuật toán Tarjan (một lần DFS).
 *
 * Đề bài    : Trong đồ thị có hướng, SCC là tập đỉnh lớn nhất mà từ mọi đỉnh đi được tới mọi đỉnh khác.
 *             Tìm tất cả SCC. Ví dụ: nhóm trang web liên kết vòng qua lại, nhóm tài khoản chuyển tiền vòng tròn.
 * Ý tưởng   : DFS gán tin[u] (thứ tự thăm) và low[u] = tin nhỏ nhất đến được từ cây con của u bằng tối đa
 *             MỘT cạnh ngược tới đỉnh còn đang trong stack.
 *             Đỉnh vào stack khi thăm. Nếu low[u] == tin[u] thì u là "gốc" của một SCC: pop stack tới u.
 *             Chỉ cập nhật low qua đỉnh CÒN TRONG STACK (đỉnh đã thuộc SCC khác thì bỏ qua).
 *             Thứ tự Tarjan tìm ra SCC là thứ tự topo NGƯỢC của đồ thị nén (condensation DAG).
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 21_tarjan_scc.cpp -o tarjan_scc
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class TarjanSCC {
public:
    explicit TarjanSCC(const std::vector<std::vector<int>> &adj)
        : adj_(adj), tin_(adj.size(), -1), low_(adj.size(), 0), on_stack_(adj.size(), false), comp_(adj.size(), -1) {
        for (int u = 0; u < static_cast<int>(adj.size()); ++u)
            if (tin_[u] == -1) dfs(u);
    }
    int count() const { return count_; }
    int component(int u) const { return comp_[u]; }

private:
    void dfs(int u) {
        tin_[u] = low_[u] = timer_++;
        st_.push_back(u);
        on_stack_[u] = true;
        for (int v : adj_[u]) {
            if (tin_[v] == -1) {
                dfs(v);
                low_[u] = std::min(low_[u], low_[v]);
            } else if (on_stack_[v]) {
                low_[u] = std::min(low_[u], tin_[v]);
            }
        }
        if (low_[u] == tin_[u]) { // u là gốc của một SCC
            while (true) {
                int v = st_.back();
                st_.pop_back();
                on_stack_[v] = false;
                comp_[v] = count_;
                if (v == u) break;
            }
            ++count_;
        }
    }
    const std::vector<std::vector<int>> &adj_;
    std::vector<int> tin_, low_;
    std::vector<bool> on_stack_;
    std::vector<int> comp_, st_;
    int timer_ = 0, count_ = 0;
};

int main() {
    // SCC: {0, 1, 2}, {3, 4}, {5}
    std::vector<std::vector<int>> g = {{1}, {2}, {0, 3}, {4}, {3, 5}, {}};
    TarjanSCC t(g);
    std::cout << "So SCC = " << t.count() << '\n';
    assert(t.count() == 3);
    assert(t.component(0) == t.component(2) && t.component(3) == t.component(4) && t.component(0) != t.component(3));

    std::mt19937 rng(221);
    for (int k = 0; k < 300; ++k) {
        int n = 1 + static_cast<int>(rng() % 10);
        std::vector<std::vector<int>> a(n);
        for (int e = static_cast<int>(rng() % 20); e > 0; --e) a[rng() % n].push_back(static_cast<int>(rng() % n));
        std::vector<std::vector<bool>> reach(n, std::vector<bool>(n, false)); // Bao đóng bắc cầu
        for (int i = 0; i < n; ++i) { reach[i][i] = true; for (int j : a[i]) reach[i][j] = true; }
        for (int m = 0; m < n; ++m)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) if (reach[i][m] && reach[m][j]) reach[i][j] = true;
        TarjanSCC s(a);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                assert((s.component(i) == s.component(j)) == (reach[i][j] && reach[j][i]));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
