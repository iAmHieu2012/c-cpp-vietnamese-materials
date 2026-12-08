/**
 * @file 41_cheapest_flights_k_stops.cpp
 * @brief Thuật toán 8.41 - Chuyến bay rẻ nhất với tối đa K điểm dừng (Bellman-Ford giới hạn số cạnh).
 *
 * Đề bài    : Các chuyến bay (u, v, giá). Tìm giá rẻ nhất từ src tới dst dùng tối đa K điểm dừng (<= K + 1 chuyến).
 * Ý tưởng   : Dijkstra thường SAI vì đường rẻ nhất có thể dùng quá nhiều chặng.
 *             Bellman-Ford chạy đúng K + 1 lượt: sau lượt i, dist[v] = giá rẻ nhất dùng tối đa i chặng.
 *             Bẫy: phải relax từ BẢN SAO dist của lượt trước, nếu không trong cùng một lượt có thể nối nhiều chặng.
 * Độ phức tạp: O(K * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 41_cheapest_flights_k_stops.cpp -o cheapest_flights
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

int cheapest(int n, const std::vector<std::array<int, 3>> &flights, int src, int dst, int k) {
    const int INF = INT_MAX / 2;
    std::vector<int> dist(n, INF);
    dist[src] = 0;
    for (int i = 0; i <= k; ++i) {
        std::vector<int> next = dist; // Bản sao: chỉ mở rộng thêm đúng 1 chặng mỗi lượt
        for (auto [u, v, w] : flights)
            if (dist[u] < INF) next[v] = std::min(next[v], dist[u] + w);
        dist = std::move(next);
    }
    return dist[dst] >= INF ? -1 : dist[dst];
}

int main() {
    std::vector<std::array<int, 3>> f = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}};
    std::cout << "0 -> 3, toi da 1 diem dung: " << cheapest(4, f, 0, 3, 1) << '\n';
    assert(cheapest(4, f, 0, 3, 1) == 700 && cheapest(4, f, 0, 3, 2) == 400 && cheapest(4, f, 0, 3, 0) == -1);

    std::mt19937 rng(241);
    for (int t = 0; t < 300; ++t) {
        int n = 2 + static_cast<int>(rng() % 6), k = static_cast<int>(rng() % 4);
        std::vector<std::array<int, 3>> fl(rng() % 15);
        for (auto &x : fl) x = {static_cast<int>(rng() % n), static_cast<int>(rng() % n), 1 + static_cast<int>(rng() % 50)};
        int best = INT_MAX; // Vét cạn mọi đường đi tối đa k + 1 chặng (DFS)
        auto dfs = [&](auto &&self, int u, int legs, int cost) -> void {
            if (u == n - 1) best = std::min(best, cost);
            if (legs == k + 1) return;
            for (auto [a, b, w] : fl) if (a == u) self(self, b, legs + 1, cost + w);
        };
        dfs(dfs, 0, 0, 0);
        assert(cheapest(n, fl, 0, n - 1, k) == (best == INT_MAX ? -1 : best));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
