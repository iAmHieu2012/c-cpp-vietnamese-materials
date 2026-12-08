/**
 * @file 37_count_shortest_paths.cpp
 * @brief Thuật toán 8.37 - Đếm SỐ đường đi ngắn nhất (Dijkstra + đếm), lấy modulo 10^9 + 7.
 *
 * Đề bài    : Đồ thị vô hướng có trọng số dương. Có bao nhiêu đường đi ngắn nhất khác nhau từ 0 tới N - 1?
 *             (LeetCode 1976 - Number of Ways to Arrive at Destination)
 * Ý tưởng   : Chạy Dijkstra, kèm ways[v]:
 *             - Tìm được đường NGẮN HƠN tới v: dist[v] = mới, ways[v] = ways[u].
 *             - Tìm được đường BẰNG: ways[v] += ways[u].
 *             Đúng vì Dijkstra chốt u (dist[u] cuối cùng, ways[u] đầy đủ) trước khi dùng u để cập nhật v.
 *             Số đường có thể tăng theo cấp số mũ -> lấy modulo.
 * Độ phức tạp: O((N + M) log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 37_count_shortest_paths.cpp -o count_shortest_paths
 */

#include <array>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

constexpr long long MOD = 1000000007LL;

long long count_paths(int n, const std::vector<std::array<int, 3>> &roads) {
    std::vector<std::vector<std::pair<int, long long>>> adj(n);
    for (auto [u, v, w] : roads) { adj[u].push_back({v, w}); adj[v].push_back({u, w}); }
    std::vector<long long> dist(n, 1LL << 60), ways(n, 0);
    using Item = std::pair<long long, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    dist[0] = 0;
    ways[0] = 1;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                ways[v] = ways[u];
                pq.push({dist[v], v});
            } else if (d + w == dist[v]) {
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }
    return ways[n - 1];
}

int main() {
    std::vector<std::array<int, 3>> roads = {{0, 6, 7}, {0, 1, 2}, {1, 2, 3}, {1, 3, 3}, {6, 3, 3},
                                             {3, 5, 1}, {6, 5, 1}, {2, 5, 1}, {0, 4, 5}, {4, 6, 2}};
    long long w = count_paths(7, roads);
    std::cout << "So duong di ngan nhat 0 -> 6 = " << w << '\n';
    assert(w == 4);

    // Lưới "bậc thang" 31 tầng hình kim cương: mỗi tầng 2 lựa chọn -> 2^30 đường bằng nhau
    std::vector<std::array<int, 3>> ladder;
    int n = 1;
    for (int i = 0; i < 30; ++i) { // đỉnh tầng i là n - 1; hai đỉnh giữa; đỉnh tầng i+1
        int top = n - 1, a = n, b = n + 1, bottom = n + 2;
        ladder.push_back({top, a, 1}); ladder.push_back({top, b, 1});
        ladder.push_back({a, bottom, 1}); ladder.push_back({b, bottom, 1});
        n += 3;
    }
    assert(count_paths(n, ladder) == (1LL << 30) % MOD);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
