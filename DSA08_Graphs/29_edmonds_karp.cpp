/**
 * @file 29_edmonds_karp.cpp
 * @brief Thuật toán 8.29 - Luồng cực đại (Max Flow) bằng Edmonds-Karp (Ford-Fulkerson + BFS).
 *
 * Đề bài    : Mạng ống nước có hướng, mỗi ống có sức chứa (capacity). Tối đa bao nhiêu nước chảy được từ s tới t?
 * Ý tưởng   : Lặp: tìm một đường tăng luồng (augmenting path) từ s tới t trên ĐỒ THỊ THẶNG DƯ (residual),
 *             đẩy thêm lượng = sức chứa còn lại nhỏ nhất trên đường. Mỗi cạnh u->v có cạnh ngược v->u
 *             với sức chứa bằng lượng đã đẩy -> cho phép "hoàn tác" luồng đã chọn sai.
 *             Edmonds-Karp chọn đường tăng NGẮN NHẤT (BFS) -> số lần tăng O(N * M), không phụ thuộc giá trị sức chứa.
 *             (DFS bất kỳ có thể chạy rất lâu với sức chứa lớn.)
 * Độ phức tạp: O(N * M^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 29_edmonds_karp.cpp -o edmonds_karp
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>

class EdmondsKarp {
public:
    explicit EdmondsKarp(int n) : n_(n), cap_(n, std::vector<long long>(n, 0)), adj_(n) {}
    void add_edge(int u, int v, long long c) {
        if (cap_[u][v] == 0 && cap_[v][u] == 0) { adj_[u].push_back(v); adj_[v].push_back(u); }
        cap_[u][v] += c; // Cạnh song song cộng dồn sức chứa
    }
    long long max_flow(int s, int t) {
        long long flow = 0;
        while (true) {
            std::vector<int> parent(n_, -1);
            parent[s] = s;
            std::queue<int> q;
            q.push(s);
            while (!q.empty() && parent[t] == -1) {
                int u = q.front();
                q.pop();
                for (int v : adj_[u])
                    if (parent[v] == -1 && cap_[u][v] > 0) { parent[v] = u; q.push(v); }
            }
            if (parent[t] == -1) return flow; // Không còn đường tăng
            long long push = LLONG_MAX;
            for (int v = t; v != s; v = parent[v]) push = std::min(push, cap_[parent[v]][v]);
            for (int v = t; v != s; v = parent[v]) {
                cap_[parent[v]][v] -= push;
                cap_[v][parent[v]] += push; // Cạnh ngược
            }
            flow += push;
        }
    }

private:
    int n_;
    std::vector<std::vector<long long>> cap_;
    std::vector<std::vector<int>> adj_;
};

int main() {
    // Ví dụ CLRS: luồng cực đại = 23
    EdmondsKarp g(6);
    g.add_edge(0, 1, 16); g.add_edge(0, 2, 13); g.add_edge(1, 2, 10); g.add_edge(2, 1, 4);
    g.add_edge(1, 3, 12); g.add_edge(3, 2, 9); g.add_edge(2, 4, 14); g.add_edge(4, 3, 7);
    g.add_edge(3, 5, 20); g.add_edge(4, 5, 4);
    long long f = g.max_flow(0, 5);
    std::cout << "Luong cuc dai = " << f << '\n';
    assert(f == 23);

    EdmondsKarp h(4); // Bẫy kinh điển cho DFS: cần "hoàn tác" luồng qua cạnh giữa
    h.add_edge(0, 1, 1000000000); h.add_edge(0, 2, 1000000000); h.add_edge(1, 2, 1);
    h.add_edge(1, 3, 1000000000); h.add_edge(2, 3, 1000000000);
    assert(h.max_flow(0, 3) == 2000000000LL);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
