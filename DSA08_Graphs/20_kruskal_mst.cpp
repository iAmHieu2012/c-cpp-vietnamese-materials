/**
 * @file 20_kruskal_mst.cpp
 * @brief Thuật toán 8.20 - Cây khung nhỏ nhất bằng Kruskal (sắp xếp cạnh + DSU) và cây khung LỚN nhất.
 *
 * Đề bài    : (a) MST của đồ thị vô hướng. (b) Đếm số "rừng" khi không liên thông (Minimum Spanning Forest).
 *             (c) Bài toán phân cụm: chia N điểm thành K cụm sao cho khoảng cách nhỏ nhất giữa hai cụm là lớn nhất.
 * Ý tưởng   : Sắp cạnh tăng dần theo trọng số; lần lượt nhận cạnh nếu nó nối hai thành phần KHÁC nhau (DSU),
 *             bỏ qua nếu tạo chu trình. Đúng nhờ "tính chất chu trình": cạnh nặng nhất trên một chu trình
 *             không cần thiết cho MST.
 *             (c) Chạy Kruskal nhưng DỪNG khi còn K thành phần; cạnh tiếp theo sẽ nối hai cụm là đáp án.
 * Độ phức tạp: O(M log M) (chủ yếu do sắp xếp)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_kruskal_mst.cpp -o kruskal_mst
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

struct DSU {
    std::vector<int> p;
    int comps;
    explicit DSU(int n) : p(n), comps(n) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b;
        --comps;
        return true;
    }
};

using Edge = std::array<int, 3>; // u, v, w

long long kruskal(int n, std::vector<Edge> edges, std::vector<Edge> &chosen, int &forest_count) {
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a[2] < b[2]; });
    DSU d(n);
    long long total = 0;
    chosen.clear();
    for (const Edge &e : edges)
        if (d.unite(e[0], e[1])) { total += e[2]; chosen.push_back(e); }
    forest_count = d.comps;
    return total;
}

// Khoảng cách lớn nhất có thể giữa các cụm khi chia thành k cụm
int max_spacing_k_clusters(int n, std::vector<Edge> edges, int k) {
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a[2] < b[2]; });
    DSU d(n);
    for (const Edge &e : edges) {
        if (d.find(e[0]) == d.find(e[1])) continue;
        if (d.comps == k) return e[2]; // Cạnh rẻ nhất còn nối hai cụm khác nhau
        d.unite(e[0], e[1]);
    }
    return -1;
}

int main() {
    std::vector<Edge> e = {{0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}};
    std::vector<Edge> chosen;
    int forests = 0;
    long long total = kruskal(4, e, chosen, forests);
    std::cout << "MST = " << total << ": ";
    for (auto &x : chosen) std::cout << x[0] << '-' << x[1] << '(' << x[2] << ") ";
    std::cout << '\n';
    assert(total == 19 && chosen.size() == 3 && forests == 1);

    kruskal(5, {{0, 1, 1}, {2, 3, 1}}, chosen, forests);
    assert(forests == 3); // {0,1}, {2,3}, {4}

    // 6 điểm trên trục số: 0, 1, 2, 10, 11, 30 -> chia 3 cụm: {0,1,2} {10,11} {30}, khoảng cách = 8
    std::vector<int> x = {0, 1, 2, 10, 11, 30};
    std::vector<Edge> all;
    for (int i = 0; i < 6; ++i)
        for (int j = i + 1; j < 6; ++j) all.push_back({i, j, std::abs(x[i] - x[j])});
    int spacing = max_spacing_k_clusters(6, all, 3);
    std::cout << "Chia 3 cum, khoang cach giua cac cum = " << spacing << '\n';
    assert(spacing == 8);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
