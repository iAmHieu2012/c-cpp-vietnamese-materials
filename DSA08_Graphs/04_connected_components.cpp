/**
 * @file 04_connected_components.cpp
 * @brief Thuật toán 8.4 - Đếm và gán nhãn thành phần liên thông của đồ thị vô hướng.
 *
 * Đề bài    : Đồ thị vô hướng N đỉnh. Có bao nhiêu thành phần liên thông? Đỉnh nào thuộc thành phần nào?
 * Ý tưởng   : Duyệt lần lượt các đỉnh; gặp đỉnh chưa có nhãn thì BFS/DFS từ đó, gán cùng một nhãn mới cho mọi
 *             đỉnh đến được. Số lần phải bắt đầu duyệt mới = số thành phần.
 *             (Đồ thị thay đổi động, cạnh được thêm dần: dùng DSU, nhóm 7 bài 1.)
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_connected_components.cpp -o connected_components
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

std::vector<int> label_components(const std::vector<std::vector<int>> &adj, int &count) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> comp(n, -1);
    count = 0;
    for (int s = 0; s < n; ++s) {
        if (comp[s] != -1) continue;
        std::queue<int> q;
        q.push(s);
        comp[s] = count;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u])
                if (comp[v] == -1) { comp[v] = count; q.push(v); }
        }
        ++count;
    }
    return comp;
}

int main() {
    std::vector<std::vector<int>> adj(7);
    auto edge = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    edge(0, 1); edge(1, 2); edge(3, 4); // {0,1,2}, {3,4}, {5}, {6}
    int cnt = 0;
    auto comp = label_components(adj, cnt);
    std::cout << "So thanh phan lien thong = " << cnt << '\n';
    assert(cnt == 4 && comp[0] == comp[2] && comp[3] == comp[4] && comp[0] != comp[3] && comp[5] != comp[6]);

    std::mt19937 rng(204);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 30);
        std::vector<std::vector<int>> g(n);
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        auto find = [&](int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; };
        for (int e = static_cast<int>(rng() % n); e > 0; --e) {
            int u = static_cast<int>(rng() % n), v = static_cast<int>(rng() % n);
            g[u].push_back(v);
            g[v].push_back(u);
            p[find(u)] = find(v);
        }
        int c = 0, expected = 0;
        auto lab = label_components(g, c);
        for (int i = 0; i < n; ++i) expected += find(i) == i;
        assert(c == expected);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) assert((lab[i] == lab[j]) == (find(i) == find(j)));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
