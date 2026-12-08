/**
 * @file 35_tree_diameter_center.cpp
 * @brief Thuật toán 8.35 - Đường kính và tâm của cây tổng quát (hai lần BFS), cây có trọng số.
 *
 * Đề bài    : Cây N đỉnh có trọng số cạnh dương. (a) Đường đi dài nhất giữa hai đỉnh (đường kính).
 *             (b) Tâm: đỉnh có khoảng cách xa nhất tới các đỉnh khác là NHỎ NHẤT (vị trí đặt trạm cứu hỏa tốt nhất).
 * Ý tưởng   : Hai lần duyệt: từ đỉnh bất kỳ tìm đỉnh xa nhất A; từ A tìm đỉnh xa nhất B -> A-B là đường kính.
 *             (Chứng minh: đỉnh xa nhất từ một đỉnh bất kỳ luôn là một đầu mút của đường kính nào đó.)
 *             Tâm nằm trên đường kính: chọn đỉnh trên đường A-B có max(d(A, v), d(v, B)) nhỏ nhất.
 *             Chỉ đúng với CÂY (đồ thị tổng quát thì đường kính là bài toán khó hơn nhiều).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 35_tree_diameter_center.cpp -o tree_diameter_center
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

using Tree = std::vector<std::vector<std::pair<int, long long>>>;

static void farthest(const Tree &t, int s, std::vector<long long> &dist, std::vector<int> &parent) {
    int n = static_cast<int>(t.size());
    dist.assign(n, -1);
    parent.assign(n, -1);
    std::vector<int> st = {s};
    dist[s] = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (auto [v, w] : t[u])
            if (dist[v] < 0) { dist[v] = dist[u] + w; parent[v] = u; st.push_back(v); }
    }
}

struct DiameterInfo {
    long long length;
    int a, b, center;
    long long radius;
};

DiameterInfo diameter_and_center(const Tree &t) {
    std::vector<long long> d;
    std::vector<int> par;
    farthest(t, 0, d, par);
    int a = static_cast<int>(std::max_element(d.begin(), d.end()) - d.begin());
    farthest(t, a, d, par);
    int b = static_cast<int>(std::max_element(d.begin(), d.end()) - d.begin());
    DiameterInfo info{d[b], a, b, a, LLONG_MAX};
    for (int v = b; v != -1; v = par[v]) {
        long long ecc = std::max(d[v], d[b] - d[v]); // max(khoảng cách tới a, tới b)
        if (ecc < info.radius) { info.radius = ecc; info.center = v; }
    }
    return info;
}

int main() {
    //  0 -2- 1 -3- 2 -4- 3
    //        |
    //        5
    //        4
    Tree t(5);
    auto edge = [&](int u, int v, long long w) { t[u].push_back({v, w}); t[v].push_back({u, w}); };
    edge(0, 1, 2); edge(1, 2, 3); edge(2, 3, 4); edge(1, 4, 5);
    auto info = diameter_and_center(t);
    std::cout << "Duong kinh = " << info.length << " (giua " << info.a << " va " << info.b << "), tam = " << info.center
              << ", ban kinh = " << info.radius << '\n';
    assert(info.length == 12 && info.center == 1 && info.radius == 7); // Đường kính 4-1-2-3 (5+3+4); từ 1: xa nhất là 3 (7)

    std::mt19937 rng(235);
    for (int k = 0; k < 200; ++k) {
        int n = 1 + static_cast<int>(rng() % 30);
        Tree g(n);
        for (int v = 1; v < n; ++v) {
            int u = static_cast<int>(rng() % v);
            long long w = 1 + static_cast<long long>(rng() % 10);
            g[u].push_back({v, w});
            g[v].push_back({u, w});
        }
        long long best_diam = 0, best_radius = LLONG_MAX;
        for (int s = 0; s < n; ++s) {
            std::vector<long long> d;
            std::vector<int> p;
            farthest(g, s, d, p);
            long long ecc = *std::max_element(d.begin(), d.end());
            best_diam = std::max(best_diam, ecc);
            best_radius = std::min(best_radius, ecc);
        }
        auto r = diameter_and_center(g);
        assert(r.length == best_diam && r.radius == best_radius);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
