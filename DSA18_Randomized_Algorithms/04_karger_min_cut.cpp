/**
 * @file 04_karger_min_cut.cpp
 * @brief Thuật toán 18.4 - Thuật toán Karger: lát cắt nhỏ nhất TOÀN CỤC của đồ thị vô hướng bằng co cạnh ngẫu nhiên.
 *
 * Đề bài    : Chia đỉnh của đồ thị vô hướng liên thông thành hai nhóm khác rỗng sao cho số cạnh nối hai nhóm là ÍT NHẤT.
 *             (Không có đỉnh nguồn/đích cố định như Min Cut s-t ở nhóm 8.) Ví dụ: tìm điểm yếu nhất của mạng.
 * Ý tưởng   : Lặp: chọn một cạnh NGẪU NHIÊN, "co" hai đầu thành một đỉnh (giữ cạnh song song, bỏ khuyên), tới khi còn 2 đỉnh.
 *             Số cạnh còn lại là một lát cắt. Xác suất ra đúng lát cắt nhỏ nhất >= 2 / (N(N-1)).
 *             Lặp T = N^2 log N lần và lấy min -> xác suất SAI <= 1/N. (Thuật toán Monte Carlo: có thể sai, xác suất rất nhỏ.)
 *             Cài đặt: xáo trộn danh sách cạnh rồi thêm lần lượt bằng DSU (giống Kruskal với trọng số ngẫu nhiên) tới khi
 *             còn 2 thành phần - tương đương co cạnh ngẫu nhiên.
 * Độ phức tạp: O(M α(N)) mỗi lần thử, O(N^2 log N) lần thử
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 04_karger_min_cut.cpp -o karger_min_cut
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using Edges = std::vector<std::pair<int, int>>;

static int find(std::vector<int> &p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

int karger_once(int n, Edges edges, std::mt19937 &rng) {
    std::shuffle(edges.begin(), edges.end(), rng);
    std::vector<int> p(n);
    std::iota(p.begin(), p.end(), 0);
    int components = n;
    for (auto [u, v] : edges) {
        if (components == 2) break;
        int a = find(p, u), b = find(p, v);
        if (a != b) { p[a] = b; --components; } // Co cạnh
    }
    int cut = 0;
    for (auto [u, v] : edges) cut += find(p, u) != find(p, v);
    return cut;
}

int karger_min_cut(int n, const Edges &edges, std::mt19937 &rng) {
    int trials = static_cast<int>(n * n * std::log(n + 1.0)) + 1, best = INT_MAX;
    for (int t = 0; t < trials; ++t) best = std::min(best, karger_once(n, edges, rng));
    return best;
}

static int brute_min_cut(int n, const Edges &edges) {
    int best = INT_MAX;
    for (int mask = 1; mask < (1 << n) - 1; ++mask) {
        int cut = 0;
        for (auto [u, v] : edges) cut += ((mask >> u) & 1) != ((mask >> v) & 1);
        best = std::min(best, cut);
    }
    return best;
}

int main() {
    std::mt19937 rng(1804);
    // Hai đồ thị đầy đủ K5 nối nhau bằng 2 cạnh -> lát cắt nhỏ nhất = 2
    Edges e;
    for (int base : {0, 5})
        for (int i = 0; i < 5; ++i)
            for (int j = i + 1; j < 5; ++j) e.push_back({base + i, base + j});
    e.push_back({0, 5});
    e.push_back({1, 6});
    int c = karger_min_cut(10, e, rng);
    std::cout << "Hai cum K5 noi bang 2 canh: lat cat nho nhat = " << c << '\n';
    assert(c == 2);

    for (int t = 0; t < 150; ++t) {
        int n = 2 + static_cast<int>(rng() % 8);
        Edges ed;
        for (int v = 1; v < n; ++v) ed.push_back({static_cast<int>(rng() % v), v}); // Liên thông
        for (int k = static_cast<int>(rng() % 15); k > 0; --k) {
            int a = static_cast<int>(rng() % n), b = static_cast<int>(rng() % n);
            if (a != b) ed.push_back({a, b});
        }
        assert(karger_min_cut(n, ed, rng) == brute_min_cut(n, ed));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
