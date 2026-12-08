/**
 * @file 31_min_cut.cpp
 * @brief Thuật toán 8.31 - Lát cắt nhỏ nhất s-t (Min Cut): tìm các cạnh cần cắt, từ kết quả Max Flow.
 *
 * Đề bài    : Cắt bỏ các đường (có chi phí) sao cho không còn đường nào từ s tới t, với tổng chi phí nhỏ nhất.
 *             In ra danh sách cạnh bị cắt. Ví dụ: chặn đường tiếp tế, tách ảnh nền/tiền cảnh (Graph Cut).
 * Ý tưởng   : Định lý Max-Flow Min-Cut: giá trị lát cắt nhỏ nhất = luồng cực đại.
 *             Sau khi chạy Max Flow, tập S = các đỉnh còn tới được từ s trên đồ thị THẶNG DƯ.
 *             Các cạnh gốc đi từ S sang phần còn lại chính là lát cắt nhỏ nhất (đều đã bão hòa).
 * Độ phức tạp: Bằng độ phức tạp của Max Flow + O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 31_min_cut.cpp -o min_cut
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>

// Edmonds-Karp trên ma trận (đủ cho đồ thị nhỏ), trả về luồng và tập S
long long max_flow_min_cut(int n, const std::vector<std::array<long long, 3>> &edges, int s, int t, std::vector<bool> &side) {
    std::vector<std::vector<long long>> cap(n, std::vector<long long>(n, 0));
    for (auto [u, v, c] : edges) cap[u][v] += c;
    long long flow = 0;
    while (true) {
        std::vector<int> par(n, -1);
        par[s] = s;
        std::queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v = 0; v < n; ++v)
                if (par[v] == -1 && cap[u][v] > 0) { par[v] = u; q.push(v); }
        }
        if (par[t] == -1) {
            side.assign(n, false);
            for (int v = 0; v < n; ++v) side[v] = par[v] != -1; // Tới được từ s trên đồ thị thặng dư
            return flow;
        }
        long long push = LLONG_MAX;
        for (int v = t; v != s; v = par[v]) push = std::min(push, cap[par[v]][v]);
        for (int v = t; v != s; v = par[v]) { cap[par[v]][v] -= push; cap[v][par[v]] += push; }
        flow += push;
    }
}

int main() {
    std::vector<std::array<long long, 3>> e = {
        {0, 1, 3}, {0, 2, 2}, {1, 2, 1}, {1, 3, 3}, {2, 4, 2}, {3, 4, 1}, {3, 5, 2}, {4, 5, 3},
    };
    std::vector<bool> S;
    long long flow = max_flow_min_cut(6, e, 0, 5, S);
    long long cut = 0;
    std::cout << "Luong cuc dai = " << flow << ", cac canh can cat:";
    for (auto [u, v, c] : e)
        if (S[u] && !S[v]) { std::cout << ' ' << u << "->" << v << "(" << c << ")"; cut += c; }
    std::cout << '\n';
    assert(flow == cut && flow == 5);
    assert(S[0] && !S[5]);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
