/**
 * @file 34_two_sat.cpp
 * @brief Thuật toán 8.34 - Bài toán 2-SAT bằng SCC: thỏa mãn hội các mệnh đề dạng (a OR b).
 *
 * Đề bài    : N biến logic, M mệnh đề, mỗi mệnh đề là (x_i hoặc NOT x_i) OR (x_j hoặc NOT x_j).
 *             Có cách gán True/False thỏa mọi mệnh đề không? Nếu có, in một cách gán.
 *             Ví dụ: xếp lịch mỗi môn thi vào buổi sáng hoặc chiều với các ràng buộc "A hoặc B phải buổi sáng".
 * Ý tưởng   : (a OR b) tương đương hai phép kéo theo: NOT a -> b và NOT b -> a. Dựng đồ thị kéo theo 2N đỉnh.
 *             Vô nghiệm <=> có biến x mà x và NOT x nằm cùng một SCC (x -> ... -> NOT x -> ... -> x).
 *             Gán: x = True nếu SCC của x đứng SAU SCC của NOT x theo thứ tự topo
 *             (với Tarjan: comp[x] < comp[NOT x] vì Tarjan đánh số theo thứ tự topo ngược).
 *             3-SAT thì NP-đầy đủ, không có thuật toán đa thức đã biết.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 34_two_sat.cpp -o two_sat
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class TwoSat {
public:
    explicit TwoSat(int n) : n_(n), adj_(2 * n) {}
    // Thêm mệnh đề (x_a == va) OR (x_b == vb)
    void add_clause(int a, bool va, int b, bool vb) {
        adj_[node(a, !va)].push_back(node(b, vb)); // a sai -> b phải đúng
        adj_[node(b, !vb)].push_back(node(a, va));
    }
    bool solve(std::vector<bool> &assignment) {
        tarjan();
        assignment.assign(n_, false);
        for (int i = 0; i < n_; ++i) {
            if (comp_[node(i, true)] == comp_[node(i, false)]) return false;
            assignment[i] = comp_[node(i, true)] < comp_[node(i, false)];
        }
        return true;
    }

private:
    int node(int var, bool value) const { return 2 * var + (value ? 0 : 1); }
    void tarjan() {
        int N = 2 * n_, timer = 0, count = 0;
        std::vector<int> tin(N, -1), low(N), st;
        std::vector<bool> on(N, false);
        comp_.assign(N, -1);
        auto dfs = [&](auto &&self, int u) -> void {
            tin[u] = low[u] = timer++;
            st.push_back(u);
            on[u] = true;
            for (int v : adj_[u]) {
                if (tin[v] == -1) { self(self, v); low[u] = std::min(low[u], low[v]); }
                else if (on[v]) low[u] = std::min(low[u], tin[v]);
            }
            if (low[u] == tin[u]) {
                while (true) {
                    int v = st.back();
                    st.pop_back();
                    on[v] = false;
                    comp_[v] = count;
                    if (v == u) break;
                }
                ++count;
            }
        };
        for (int u = 0; u < N; ++u) if (tin[u] == -1) dfs(dfs, u);
    }
    int n_;
    std::vector<std::vector<int>> adj_;
    std::vector<int> comp_;
};

int main() {
    // (x0 OR x1) AND (NOT x0 OR x2) AND (NOT x1 OR NOT x2) AND (x0 OR NOT x2)
    TwoSat ts(3);
    ts.add_clause(0, true, 1, true);
    ts.add_clause(0, false, 2, true);
    ts.add_clause(1, false, 2, false);
    ts.add_clause(0, true, 2, false);
    std::vector<bool> a;
    bool ok = ts.solve(a);
    std::cout << "Co nghiem? " << ok << ": x0=" << a[0] << " x1=" << a[1] << " x2=" << a[2] << '\n';
    assert(ok && (a[0] || a[1]) && (!a[0] || a[2]) && (!a[1] || !a[2]) && (a[0] || !a[2]));

    TwoSat bad(1); // x0 AND NOT x0
    bad.add_clause(0, true, 0, true);
    bad.add_clause(0, false, 0, false);
    assert(!bad.solve(a));

    std::mt19937 rng(234);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 6), m = static_cast<int>(rng() % 12);
        TwoSat s(n);
        std::vector<std::array<int, 4>> cl(m);
        for (auto &c : cl) {
            c = {static_cast<int>(rng() % n), static_cast<int>(rng() % 2), static_cast<int>(rng() % n), static_cast<int>(rng() % 2)};
            s.add_clause(c[0], c[1], c[2], c[3]);
        }
        auto check = [&](int mask) {
            for (auto &c : cl)
                if (((mask >> c[0] & 1) != c[1]) && ((mask >> c[2] & 1) != c[3])) return false;
            return true;
        };
        bool brute = false;
        for (int mask = 0; mask < (1 << n) && !brute; ++mask) brute = check(mask);
        std::vector<bool> asg;
        bool got = s.solve(asg);
        assert(got == brute);
        if (got) {
            int mask = 0;
            for (int i = 0; i < n; ++i) mask |= asg[i] << i;
            assert(check(mask));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
