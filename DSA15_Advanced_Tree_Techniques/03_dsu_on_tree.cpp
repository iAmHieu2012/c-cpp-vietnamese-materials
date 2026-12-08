/**
 * @file 03_dsu_on_tree.cpp
 * @brief Thuật toán 15.3 - DSU on Tree (Small-to-Large / Sack): đếm số màu KHÁC NHAU trong mọi cây con, O(N log N).
 *
 * Đề bài    : Cây N đỉnh, đỉnh u có màu c[u]. Với MỌI đỉnh u, có bao nhiêu màu khác nhau trong cây con gốc u?
 *             Làm DFS riêng cho từng cây con tốn O(N^2).
 * Ý tưởng   : Mỗi đỉnh giữ một std::set màu của cây con. Khi gộp con vào cha, luôn đổ set NHỎ vào set LỚN
 *             (swap con trỏ để giữ set lớn, không chép). Mỗi màu bị chuyển sang set mới thì set chứa nó ít nhất gấp đôi
 *             -> mỗi phần tử bị chuyển tối đa log N lần -> tổng O(N log N) thao tác set (O(N log^2 N) thời gian).
 *             Bản "sack" kinh điển dùng con nặng như HLD để đạt O(N log N) với mảng đếm; bản set này dễ hiểu và đủ nhanh.
 * Độ phức tạp: O(N log^2 N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 03_dsu_on_tree.cpp -o dsu_on_tree
 */

#include <cassert>
#include <iostream>
#include <memory>
#include <random>
#include <set>
#include <utility>
#include <vector>

std::vector<int> distinct_colors_in_subtrees(const std::vector<std::vector<int>> &adj, const std::vector<int> &color) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> parent(n, -1), order = {0};
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : adj[order[i]]) if (v != parent[order[i]]) { parent[v] = order[i]; order.push_back(v); }
    std::vector<std::unique_ptr<std::set<int>>> bag(n);
    std::vector<int> answer(n);
    for (int i = n - 1; i >= 0; --i) { // Con xử lý trước cha
        int u = order[i];
        if (!bag[u]) bag[u] = std::make_unique<std::set<int>>();
        bag[u]->insert(color[u]);
        answer[u] = static_cast<int>(bag[u]->size());
        int p = parent[u];
        if (p < 0) continue;
        if (!bag[p]) { bag[p] = std::move(bag[u]); continue; }
        if (bag[p]->size() < bag[u]->size()) std::swap(bag[p], bag[u]); // Small-to-large
        bag[p]->insert(bag[u]->begin(), bag[u]->end());
        bag[u].reset();
    }
    return answer;
}

int main() {
    /*      0(1)
           /    \
         1(2)   2(1)
         /  \
       3(2) 4(3)        (số trong ngoặc là màu)   */
    std::vector<std::vector<int>> adj = {{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
    auto r = distinct_colors_in_subtrees(adj, {1, 2, 1, 2, 3});
    std::cout << "So mau khac nhau trong cay con:";
    for (int x : r) std::cout << ' ' << x;
    std::cout << '\n';
    assert(r == std::vector<int>({3, 2, 1, 1, 1}));

    std::mt19937 rng(1503);
    for (int t = 0; t < 50; ++t) {
        int n = 1 + static_cast<int>(rng() % 200);
        std::vector<std::vector<int>> a(n);
        std::vector<int> par(n, -1), col(n);
        for (int v = 1; v < n; ++v) { par[v] = static_cast<int>(rng() % v); a[v].push_back(par[v]); a[par[v]].push_back(v); }
        for (int &c : col) c = static_cast<int>(rng() % 10);
        auto got = distinct_colors_in_subtrees(a, col);
        for (int u = 0; u < n; ++u) {
            std::set<int> s;
            for (int w = 0; w < n; ++w) {
                bool in_sub = false;
                for (int x = w; x != -1; x = par[x]) if (x == u) in_sub = true;
                if (in_sub) s.insert(col[w]);
            }
            assert(got[u] == static_cast<int>(s.size()));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
