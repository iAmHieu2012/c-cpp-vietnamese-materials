/**
 * @file 04_min_mean_cycle.cpp
 * @brief Thuật toán 19.4 - Chu trình có TRUNG BÌNH trọng số nhỏ nhất (Karp, 1978), kết quả là phân số chính xác.
 *
 * Đề bài    : Đồ thị có hướng có trọng số. Trong mọi chu trình, tìm chu trình có (tổng trọng số / số cạnh) nhỏ nhất.
 *             Ứng dụng: tỉ lệ chi phí/thời gian tốt nhất của một quy trình lặp, phân tích hiệu năng mạch đồng bộ.
 * Ý tưởng   : D[k][v] = trọng số nhỏ nhất của đường đi ĐÚNG k cạnh tới v (xuất phát từ bất kỳ đỉnh nào: D[0][v] = 0).
 *             Định lý Karp: mean* = min_v max_{0 <= k < n} (D[n][v] - D[k][v]) / (n - k)
 *             (chỉ xét v có D[n][v] hữu hạn).
 *             So sánh phân số bằng phép nhân chéo để kết quả chính xác (không dùng double).
 *             Cách khác: Binary Search trên trung bình mu + kiểm tra chu trình âm với trọng số w - mu.
 * Độ phức tạp: O(N * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_min_mean_cycle.cpp -o min_mean_cycle
 */

#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>

struct Fraction {
    long long num, den; // den > 0
    bool operator<(const Fraction &o) const { return static_cast<__int128>(num) * o.den < static_cast<__int128>(o.num) * den; }
    bool operator==(const Fraction &o) const { return static_cast<__int128>(num) * o.den == static_cast<__int128>(o.num) * den; }
};

using Edge = std::array<long long, 3>;

std::optional<Fraction> min_mean_cycle(int n, const std::vector<Edge> &edges) {
    const long long INF = LLONG_MAX / 4;
    std::vector<std::vector<long long>> D(n + 1, std::vector<long long>(n, INF));
    for (int v = 0; v < n; ++v) D[0][v] = 0;
    for (int k = 1; k <= n; ++k)
        for (auto [u, v, w] : edges)
            if (D[k - 1][u] < INF) D[k][v] = std::min(D[k][v], D[k - 1][u] + w);
    std::optional<Fraction> best;
    for (int v = 0; v < n; ++v) {
        if (D[n][v] >= INF) continue;
        std::optional<Fraction> worst; // max theo k
        for (int k = 0; k < n; ++k) {
            if (D[k][v] >= INF) continue;
            Fraction f{D[n][v] - D[k][v], n - k};
            if (!worst || worst->operator<(f)) worst = f;
        }
        if (worst && (!best || *worst < *best)) best = worst;
    }
    return best;
}

// Vét cạn: liệt kê mọi chu trình đơn bằng DFS (đồ thị nhỏ)
static void dfs(int start, int u, long long sum, int len, std::vector<bool> &on, const std::vector<std::vector<std::pair<int, long long>>> &adj, std::optional<Fraction> &best) {
    for (auto [v, w] : adj[u]) {
        if (v == start) {
            Fraction f{sum + w, len + 1};
            if (!best || f < *best) best = f;
        } else if (v > start && !on[v]) { // Chỉ đi tới đỉnh lớn hơn start để mỗi chu trình đếm một lần
            on[v] = true;
            dfs(start, v, sum + w, len + 1, on, adj, best);
            on[v] = false;
        }
    }
}

int main() {
    // Chu trình 0->1->0 trung bình (2 + 4)/2 = 3; chu trình 1->2->3->1 trung bình (1 + 1 + 1)/3 = 1
    std::vector<Edge> e = {{0, 1, 2}, {1, 0, 4}, {1, 2, 1}, {2, 3, 1}, {3, 1, 1}};
    auto r = min_mean_cycle(4, e);
    std::cout << "Trung binh nho nhat = " << r->num << "/" << r->den << '\n';
    assert(r && *r == (Fraction{1, 1}));
    assert(!min_mean_cycle(3, {{0, 1, 5}, {1, 2, 5}})); // Không có chu trình

    std::mt19937 rng(1904);
    for (int t = 0; t < 400; ++t) {
        int n = 1 + static_cast<int>(rng() % 6);
        std::vector<Edge> ed(rng() % 12);
        std::vector<std::vector<std::pair<int, long long>>> adj(n);
        for (auto &x : ed) {
            x = {static_cast<long long>(rng() % n), static_cast<long long>(rng() % n), static_cast<long long>(rng() % 21) - 10};
            adj[x[0]].push_back({static_cast<int>(x[1]), x[2]});
        }
        std::optional<Fraction> brute;
        std::vector<bool> on(n, false);
        for (int s = 0; s < n; ++s) { on[s] = true; dfs(s, s, 0, 0, on, adj, brute); on[s] = false; }
        auto got = min_mean_cycle(n, ed);
        assert(got.has_value() == brute.has_value());
        if (got) assert(*got == *brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
