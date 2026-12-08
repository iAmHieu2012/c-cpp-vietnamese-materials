/**
 * @file 40_transitive_closure.cpp
 * @brief Thuật toán 8.40 - Bao đóng bắc cầu (Transitive Closure): Warshall dùng std::bitset, tăng tốc ~64 lần.
 *
 * Đề bài    : Với mọi cặp (i, j), từ i có đi tới j được không? N tới 2000.
 * Ý tưởng   : Warshall: reach[i][j] |= reach[i][k] && reach[k][j] (giống Floyd, với phép OR/AND).
 *             Mỗi HÀNG lưu dạng bitset: nếu reach[i][k] thì reach[i] |= reach[k] -> một lệnh OR xử lý 64 cột
 *             cùng lúc. O(N^3 / 64): N = 2000 chỉ ~1.25 * 10^8 phép trên word.
 *             Cách khác: BFS từ mỗi đỉnh O(N * (N + M)) - tốt hơn khi đồ thị thưa.
 * Độ phức tạp: O(N^3 / w), w = 64
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 40_transitive_closure.cpp -o transitive_closure
 */

#include <bitset>
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

constexpr int MAXN = 2000;
using Row = std::bitset<MAXN>;

std::vector<Row> transitive_closure(const std::vector<std::vector<int>> &adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<Row> reach(n);
    for (int i = 0; i < n; ++i) {
        reach[i][i] = true;
        for (int j : adj[i]) reach[i][j] = true;
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            if (reach[i][k]) reach[i] |= reach[k];
    return reach;
}

int main() {
    std::vector<std::vector<int>> g = {{1}, {2}, {}, {0}};
    auto r = transitive_closure(g);
    std::cout << "3 toi duoc 2? " << r[3][2] << ", 2 toi duoc 0? " << r[2][0] << '\n';
    assert(r[3][2] && !r[2][0] && r[0][2]);

    std::mt19937 rng(240);
    for (int t = 0; t < 30; ++t) {
        int n = 1 + static_cast<int>(rng() % 60);
        std::vector<std::vector<int>> a(n);
        for (int e = static_cast<int>(rng() % (2 * n)); e > 0; --e) a[rng() % n].push_back(static_cast<int>(rng() % n));
        auto rr = transitive_closure(a);
        for (int s = 0; s < n; ++s) {
            std::vector<bool> seen(n, false);
            std::queue<int> q;
            q.push(s);
            seen[s] = true;
            while (!q.empty()) { int u = q.front(); q.pop(); for (int v : a[u]) if (!seen[v]) { seen[v] = true; q.push(v); } }
            for (int v = 0; v < n; ++v) assert(rr[s][v] == seen[v]);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
