/**
 * @file 45_boruvka_mst.cpp
 * @brief Thuật toán 8.45 - Cây khung nhỏ nhất bằng Borůvka (thuật toán MST lâu đời nhất, 1926, dễ song song hóa).
 *
 * Đề bài    : Tìm MST của đồ thị vô hướng có trọng số.
 * Ý tưởng   : Mỗi pha: với MỌI thành phần hiện tại, tìm cạnh rẻ nhất đi ra khỏi thành phần đó; thêm TẤT CẢ các cạnh
 *             này cùng lúc (DSU để gộp). Mỗi pha số thành phần giảm ít nhất một nửa -> tối đa log N pha.
 *             Cạnh cùng trọng số phải phá hòa nhất quán (so thêm chỉ số cạnh), nếu không có thể tạo chu trình.
 *             Ưu điểm: các thành phần tìm cạnh rẻ nhất độc lập -> chạy song song trên GPU/cụm máy.
 * Độ phức tạp: O(M log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 45_boruvka_mst.cpp -o boruvka_mst
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

struct DSU {
    std::vector<int> p;
    explicit DSU(int n) : p(n) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) { a = find(a); b = find(b); if (a == b) return false; p[a] = b; return true; }
};

using Edge = std::array<int, 3>;

long long boruvka(int n, const std::vector<Edge> &edges, int &phases) {
    DSU d(n);
    long long total = 0;
    int components = n;
    phases = 0;
    auto better = [&](int i, int j) { // Phá hòa bằng chỉ số cạnh
        return j == -1 || edges[i][2] < edges[j][2] || (edges[i][2] == edges[j][2] && i < j);
    };
    while (components > 1) {
        std::vector<int> cheapest(n, -1);
        for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
            int a = d.find(edges[i][0]), b = d.find(edges[i][1]);
            if (a == b) continue;
            if (better(i, cheapest[a])) cheapest[a] = i;
            if (better(i, cheapest[b])) cheapest[b] = i;
        }
        bool merged = false;
        for (int c = 0; c < n; ++c) {
            int i = cheapest[c];
            if (i != -1 && d.unite(edges[i][0], edges[i][1])) { total += edges[i][2]; --components; merged = true; }
        }
        ++phases;
        if (!merged) break; // Đồ thị không liên thông
    }
    return total;
}

static long long kruskal(int n, std::vector<Edge> e) {
    std::sort(e.begin(), e.end(), [](const Edge &a, const Edge &b) { return a[2] < b[2]; });
    DSU d(n);
    long long t = 0;
    for (auto &x : e) if (d.unite(x[0], x[1])) t += x[2];
    return t;
}

int main() {
    std::vector<Edge> e = {{0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}};
    int phases = 0;
    long long total = boruvka(4, e, phases);
    std::cout << "MST (Boruvka) = " << total << " sau " << phases << " pha\n";
    assert(total == 19);

    std::mt19937 rng(245);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 20);
        std::vector<Edge> ed(rng() % 50);
        for (auto &x : ed) x = {static_cast<int>(rng() % n), static_cast<int>(rng() % n), static_cast<int>(rng() % 5)};
        int ph;
        assert(boruvka(n, ed, ph) == kruskal(n, ed)); // Trọng số trùng nhiều -> kiểm tra phá hòa
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
