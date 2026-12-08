/**
 * @file 03_push_relabel_max_flow.cpp
 * @brief Thuật toán 19.3 - Luồng cực đại Push-Relabel (Goldberg-Tarjan) với chọn đỉnh cao nhất, O(V^2 sqrt E).
 *
 * Đề bài    : Max Flow (như nhóm 8 bài 29, 30) nhưng bằng tư duy KHÁC: không tìm đường tăng.
 * Ý tưởng   : Cho phép đỉnh tạm thời "ứ" luồng (excess > 0: vào nhiều hơn ra). Mỗi đỉnh có độ cao h.
 *             - Khởi tạo: h[s] = V, đẩy bão hòa mọi cạnh ra khỏi s.
 *             - PUSH: đỉnh ứ u đẩy luồng sang v nếu cạnh còn sức chứa và h[u] = h[v] + 1 (nước chảy xuống dốc đúng 1 bậc).
 *             - RELABEL: đỉnh ứ không đẩy được đâu thì nâng h[u] = 1 + min h[v] của các cạnh còn sức chứa.
 *             Khi không còn đỉnh ứ (trừ s, t), luồng vào t là cực đại. Luồng thừa không tới được t sẽ tự chảy ngược về s.
 *             Chọn đỉnh ứ CAO NHẤT để xử lý trước cho độ phức tạp O(V^2 sqrt E); thường nhanh hơn Dinic trên đồ thị dày.
 * Độ phức tạp: O(V^2 sqrt E) với cài đặt đầy đủ (thêm heuristic "gap"); bản minh họa này giữ code ngắn gọn
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 03_push_relabel_max_flow.cpp -o push_relabel
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

class PushRelabel {
    struct Edge {
        int to;
        long long cap;
    };

public:
    explicit PushRelabel(int n) : n_(n), g_(n) {}
    void add_edge(int u, int v, long long c) {
        g_[u].push_back(static_cast<int>(e_.size()));
        e_.push_back({v, c});
        g_[v].push_back(static_cast<int>(e_.size()));
        e_.push_back({u, 0});
    }
    long long max_flow(int s, int t) {
        if (s == t) return 0;
        std::vector<long long> excess(n_, 0);
        std::vector<int> h(n_, 0), it(n_, 0);
        std::vector<std::vector<int>> bucket(2 * n_ + 1); // đỉnh ứ theo độ cao
        int highest = 0;
        auto push_active = [&](int v) { if (v != s && v != t) { bucket[h[v]].push_back(v); highest = std::max(highest, h[v]); } };
        h[s] = n_;
        for (int id : g_[s]) {
            long long f = e_[id].cap;
            if (!f) continue;
            e_[id].cap -= f;
            e_[id ^ 1].cap += f;
            int v = e_[id].to;
            if (excess[v] == 0) push_active(v);
            excess[v] += f;
            excess[s] -= f;
        }
        while (highest >= 0) {
            if (bucket[highest].empty()) { --highest; continue; }
            int u = bucket[highest].back();
            bucket[highest].pop_back();
            if (h[u] != highest || excess[u] == 0) continue; // Bản ghi cũ
            while (excess[u] > 0) { // Xả hết luồng ứ của u
                if (it[u] == static_cast<int>(g_[u].size())) { // Relabel
                    int mn = INT_MAX;
                    for (int id : g_[u]) if (e_[id].cap > 0) mn = std::min(mn, h[e_[id].to]);
                    h[u] = mn + 1;
                    it[u] = 0;
                    if (h[u] > 2 * n_) break;
                    continue;
                }
                int id = g_[u][it[u]];
                int v = e_[id].to;
                if (e_[id].cap > 0 && h[u] == h[v] + 1) { // Push
                    long long f = std::min(excess[u], e_[id].cap);
                    e_[id].cap -= f;
                    e_[id ^ 1].cap += f;
                    if (excess[v] == 0) push_active(v);
                    excess[v] += f;
                    excess[u] -= f;
                } else ++it[u];
            }
            highest = std::max(highest, 0);
            for (int k = 2 * n_; k > highest; --k) if (!bucket[k].empty()) { highest = k; break; }
        }
        return excess[t];
    }

private:
    int n_;
    std::vector<std::vector<int>> g_;
    std::vector<Edge> e_;
};

// Edmonds-Karp để đối chiếu
static long long edmonds_karp(int n, std::vector<std::vector<long long>> cap, int s, int t) {
    long long flow = 0;
    while (true) {
        std::vector<int> par(n, -1);
        par[s] = s;
        std::queue<int> q;
        q.push(s);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v = 0; v < n; ++v) if (par[v] < 0 && cap[u][v] > 0) { par[v] = u; q.push(v); } }
        if (par[t] < 0) return flow;
        long long f = LLONG_MAX;
        for (int v = t; v != s; v = par[v]) f = std::min(f, cap[par[v]][v]);
        for (int v = t; v != s; v = par[v]) { cap[par[v]][v] -= f; cap[v][par[v]] += f; }
        flow += f;
    }
}

int main() {
    PushRelabel pr(6);
    int ed[][3] = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}};
    for (auto &x : ed) pr.add_edge(x[0], x[1], x[2]);
    long long f = pr.max_flow(0, 5);
    std::cout << "Luong cuc dai (Push-Relabel) = " << f << '\n';
    assert(f == 23);

    std::mt19937 rng(1903);
    for (int t = 0; t < 500; ++t) {
        int n = 2 + static_cast<int>(rng() % 8);
        PushRelabel g(n);
        std::vector<std::vector<long long>> cap(n, std::vector<long long>(n, 0));
        for (int k = static_cast<int>(rng() % 25); k > 0; --k) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            long long c = static_cast<long long>(rng() % 20);
            if (u == v) continue;
            g.add_edge(u, v, c);
            cap[u][v] += c;
        }
        assert(g.max_flow(0, n - 1) == edmonds_karp(n, cap, 0, n - 1));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
