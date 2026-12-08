/**
 * @file 38_tree_dp_independent_set.cpp
 * @brief Thuật toán 9.38 - DP trên cây: Tập độc lập có trọng số lớn nhất (House Robber III / tiệc công ty).
 *
 * Đề bài    : Công ty có cây quản lý; nhân viên i có độ vui fun[i]. Mời người dự tiệc sao cho không ai đi cùng
 *             SẾP TRỰC TIẾP của mình. Tổng độ vui lớn nhất? (Trên đồ thị tổng quát bài này là NP-khó.)
 * Ý tưởng   : Mỗi đỉnh hai trạng thái:
 *               take[u] = fun[u] + Σ skip[c]            (mời u -> các con không được mời)
 *               skip[u] = Σ max(take[c], skip[c])        (không mời u -> con tùy ý)
 *             Tính theo thứ tự hậu tố (con trước cha). Đáp án max(take[gốc], skip[gốc]).
 *             Duyệt bằng thứ tự BFS ngược để không đệ quy sâu.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 38_tree_dp_independent_set.cpp -o tree_dp_mis
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long max_party_fun(const std::vector<int> &parent, const std::vector<int> &fun) { // parent[gốc] = -1
    const int n = static_cast<int>(parent.size());
    std::vector<std::vector<int>> children(n);
    int root = 0;
    for (int v = 0; v < n; ++v) {
        if (parent[v] == -1) root = v;
        else children[parent[v]].push_back(v);
    }
    std::vector<int> order = {root}; // Thứ tự BFS
    for (size_t i = 0; i < order.size(); ++i)
        for (int c : children[order[i]]) order.push_back(c);
    std::vector<long long> take(n), skip(n);
    for (auto it = order.rbegin(); it != order.rend(); ++it) { // Con được xử lý trước cha
        int u = *it;
        take[u] = fun[u];
        skip[u] = 0;
        for (int c : children[u]) {
            take[u] += skip[c];
            skip[u] += std::max(take[c], skip[c]);
        }
    }
    return std::max(take[root], skip[root]);
}

int main() {
    /*        0(5)
             /    \
           1(10)  2(1)
           / \      \
         3(1) 4(1)  5(7)     */
    std::vector<int> par = {-1, 0, 0, 1, 1, 2}, fun = {5, 10, 1, 1, 1, 7};
    long long best = max_party_fun(par, fun);
    std::cout << "Tong do vui lon nhat = " << best << " (moi 1 va 5)\n";
    assert(best == 17);

    std::mt19937 rng(338);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 14);
        std::vector<int> p(n, -1), f(n);
        for (int v = 1; v < n; ++v) p[v] = static_cast<int>(rng() % v);
        for (int &x : f) x = static_cast<int>(rng() % 20);
        long long brute = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool ok = true;
            long long s = 0;
            for (int v = 0; v < n && ok; ++v)
                if (mask >> v & 1) { s += f[v]; if (p[v] >= 0 && (mask >> p[v] & 1)) ok = false; }
            if (ok) brute = std::max(brute, s);
        }
        assert(max_party_fun(p, f) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
