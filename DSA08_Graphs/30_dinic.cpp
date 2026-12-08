/**
 * @file 30_dinic.cpp
 * @brief Thuật toán 8.30 - Luồng cực đại bằng Dinic (đồ thị phân tầng + luồng chặn), nhanh hơn Edmonds-Karp.
 *
 * Đề bài    : Max Flow trên đồ thị lớn (N ~ 10^4, M ~ 10^5).
 * Ý tưởng   : Mỗi pha: (1) BFS từ s gán level cho đỉnh trên đồ thị thặng dư.
 *             (2) DFS chỉ đi theo cạnh từ level L sang L + 1, đẩy luồng tới khi không còn đường (luồng chặn).
 *             Con trỏ it[u] nhớ cạnh đang xét dở của u để không thử lại cạnh đã bão hòa trong cùng pha.
 *             Sau mỗi pha, khoảng cách s -> t tăng ít nhất 1 -> tối đa N pha.
 *             Cạnh lưu dạng mảng, cạnh ngược của cạnh e là e ^ 1 (thêm theo cặp).
 * Độ phức tạp: O(N^2 * M) tổng quát; O(M * sqrt(N)) trên đồ thị ghép cặp hai phía (sức chứa 1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 30_dinic.cpp -o dinic
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

class Dinic {
    struct Edge {
        int to;
        long long cap;
    };

public:
    explicit Dinic(int n) : g_(n), level_(n), it_(n) {}
    void add_edge(int u, int v, long long cap) {
        g_[u].push_back(static_cast<int>(e_.size()));
        e_.push_back({v, cap});
        g_[v].push_back(static_cast<int>(e_.size()));
        e_.push_back({u, 0}); // Cạnh ngược, chỉ số = chỉ số cạnh xuôi ^ 1
    }
    long long max_flow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            std::fill(it_.begin(), it_.end(), 0);
            while (long long pushed = dfs(s, t, LLONG_MAX)) flow += pushed;
        }
        return flow;
    }
    // Sau khi chạy max_flow: đỉnh nào còn tới được từ s trên đồ thị thặng dư (dùng cho Min Cut)
    std::vector<bool> reachable_from(int s) {
        bfs(s, -1);
        std::vector<bool> r(g_.size());
        for (size_t i = 0; i < g_.size(); ++i) r[i] = level_[i] >= 0;
        return r;
    }

private:
    bool bfs(int s, int t) {
        std::fill(level_.begin(), level_.end(), -1);
        level_[s] = 0;
        std::queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : g_[u])
                if (e_[id].cap > 0 && level_[e_[id].to] < 0) { level_[e_[id].to] = level_[u] + 1; q.push(e_[id].to); }
        }
        return t >= 0 && level_[t] >= 0;
    }
    long long dfs(int u, int t, long long limit) {
        if (u == t) return limit;
        for (size_t &i = it_[u]; i < g_[u].size(); ++i) {
            int id = g_[u][i];
            Edge &e = e_[id];
            if (e.cap <= 0 || level_[e.to] != level_[u] + 1) continue;
            if (long long pushed = dfs(e.to, t, std::min(limit, e.cap))) {
                e_[id].cap -= pushed;
                e_[id ^ 1].cap += pushed;
                return pushed;
            }
        }
        return 0;
    }
    std::vector<std::vector<int>> g_;
    std::vector<Edge> e_;
    std::vector<int> level_;
    std::vector<size_t> it_;
};

int main() {
    Dinic d(6);
    d.add_edge(0, 1, 16); d.add_edge(0, 2, 13); d.add_edge(1, 2, 10); d.add_edge(2, 1, 4);
    d.add_edge(1, 3, 12); d.add_edge(3, 2, 9); d.add_edge(2, 4, 14); d.add_edge(4, 3, 7);
    d.add_edge(3, 5, 20); d.add_edge(4, 5, 4);
    std::cout << "Luong cuc dai (Dinic) = " << d.max_flow(0, 5) << '\n';

    // Đối chiếu: luồng cực đại = lát cắt nhỏ nhất, vét cạn mọi lát cắt trên đồ thị nhỏ
    std::mt19937 rng(230);
    for (int t = 0; t < 300; ++t) {
        int n = 2 + static_cast<int>(rng() % 7);
        std::vector<std::vector<long long>> cap(n, std::vector<long long>(n, 0));
        Dinic g(n);
        for (int e = static_cast<int>(rng() % 15); e > 0; --e) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            long long c = static_cast<long long>(rng() % 10);
            if (u == v) continue;
            g.add_edge(u, v, c);
            cap[u][v] += c;
        }
        long long min_cut = LLONG_MAX;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (!(mask & 1) || (mask >> (n - 1) & 1)) continue; // s = 0 bên trái, t = n-1 bên phải
            long long c = 0;
            for (int u = 0; u < n; ++u)
                for (int v = 0; v < n; ++v)
                    if ((mask >> u & 1) && !(mask >> v & 1)) c += cap[u][v];
            min_cut = std::min(min_cut, c);
        }
        assert(g.max_flow(0, n - 1) == min_cut);
    }
    std::cout << "Max Flow = Min Cut tren 300 do thi ngau nhien\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
