/**
 * @file 43_min_cost_max_flow.cpp
 * @brief Thuật toán 8.43 - Luồng cực đại chi phí nhỏ nhất (Min Cost Max Flow) bằng SPFA tìm đường tăng rẻ nhất.
 *
 * Đề bài    : Mỗi cạnh có sức chứa và chi phí trên mỗi đơn vị luồng. Đẩy luồng cực đại từ s tới t với tổng chi phí nhỏ nhất.
 *             Ứng dụng kinh điển: Bài toán phân công (Assignment) N người N việc, chi phí c[i][j], mỗi người 1 việc.
 * Ý tưởng   : Lặp: tìm đường tăng có TỔNG CHI PHÍ nhỏ nhất trên đồ thị thặng dư rồi đẩy luồng theo nó.
 *             Cạnh ngược có chi phí ÂM (hoàn tác thì được hoàn tiền) -> cần thuật toán chịu được trọng số âm:
 *             SPFA (Bellman-Ford dùng hàng đợi). Đồ thị thặng dư không có chu trình âm nên luôn đúng.
 * Độ phức tạp: O(F * N * M) trong trường hợp xấu (F = giá trị luồng) | bản Dijkstra + potential nhanh hơn
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 43_min_cost_max_flow.cpp -o min_cost_max_flow
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <utility>
#include <vector>

class MinCostFlow {
    struct Edge {
        int to;
        long long cap, cost;
    };

public:
    explicit MinCostFlow(int n) : g_(n) {}
    void add_edge(int u, int v, long long cap, long long cost) {
        g_[u].push_back(static_cast<int>(e_.size()));
        e_.push_back({v, cap, cost});
        g_[v].push_back(static_cast<int>(e_.size()));
        e_.push_back({u, 0, -cost});
    }
    std::pair<long long, long long> solve(int s, int t) { // (luồng, chi phí)
        long long flow = 0, cost = 0;
        const int n = static_cast<int>(g_.size());
        while (true) {
            std::vector<long long> dist(n, LLONG_MAX);
            std::vector<int> in_edge(n, -1);
            std::vector<bool> in_queue(n, false);
            std::queue<int> q;
            dist[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                in_queue[u] = false;
                for (int id : g_[u]) {
                    const Edge &e = e_[id];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        in_edge[e.to] = id;
                        if (!in_queue[e.to]) { in_queue[e.to] = true; q.push(e.to); }
                    }
                }
            }
            if (dist[t] == LLONG_MAX) return {flow, cost};
            long long push = LLONG_MAX;
            for (int v = t; v != s; v = e_[in_edge[v] ^ 1].to) push = std::min(push, e_[in_edge[v]].cap);
            for (int v = t; v != s; v = e_[in_edge[v] ^ 1].to) {
                e_[in_edge[v]].cap -= push;
                e_[in_edge[v] ^ 1].cap += push;
            }
            flow += push;
            cost += push * dist[t];
        }
    }

private:
    std::vector<std::vector<int>> g_;
    std::vector<Edge> e_;
};

// Bài toán phân công: nguồn -> người (cap 1) -> việc (cap 1, chi phí c) -> đích
long long assignment(const std::vector<std::vector<int>> &c) {
    int n = static_cast<int>(c.size()), s = 2 * n, t = 2 * n + 1;
    MinCostFlow mcf(2 * n + 2);
    for (int i = 0; i < n; ++i) {
        mcf.add_edge(s, i, 1, 0);
        mcf.add_edge(n + i, t, 1, 0);
        for (int j = 0; j < n; ++j) mcf.add_edge(i, n + j, 1, c[i][j]);
    }
    return mcf.solve(s, t).second;
}

int main() {
    std::vector<std::vector<int>> cost = {{9, 2, 7, 8}, {6, 4, 3, 7}, {5, 8, 1, 8}, {7, 6, 9, 4}};
    long long best = assignment(cost);
    std::cout << "Phan cong 4 nguoi 4 viec, chi phi nho nhat = " << best << '\n';
    assert(best == 13); // 2 + 6 + 1 + 4

    std::mt19937 rng(243);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 6);
        std::vector<std::vector<int>> c(n, std::vector<int>(n));
        for (auto &row : c) for (int &x : row) x = static_cast<int>(rng() % 20);
        std::vector<int> perm(n);
        std::iota(perm.begin(), perm.end(), 0);
        long long brute = LLONG_MAX;
        do {
            long long s = 0;
            for (int i = 0; i < n; ++i) s += c[i][perm[i]];
            brute = std::min(brute, s);
        } while (std::next_permutation(perm.begin(), perm.end()));
        assert(assignment(c) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
