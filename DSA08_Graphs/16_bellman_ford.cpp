/**
 * @file 16_bellman_ford.cpp
 * @brief Thuật toán 8.16 - Bellman-Ford: đường đi ngắn nhất với trọng số ÂM và phát hiện chu trình âm.
 *
 * Đề bài    : Đồ thị có hướng, trọng số có thể âm. Tìm khoảng cách từ s; đỉnh nào bị ảnh hưởng bởi chu trình âm
 *             (khoảng cách = -vô cực) thì đánh dấu.
 * Ý tưởng   : Đường đi ngắn nhất đơn có tối đa N - 1 cạnh. "Nới lỏng" (relax) TẤT CẢ cạnh N - 1 lượt:
 *             sau lượt i, mọi đường ngắn nhất dùng <= i cạnh đều đã đúng.
 *             Lượt thứ N mà vẫn còn cạnh nới lỏng được -> có chu trình âm đến được từ s.
 *             Để tìm MỌI đỉnh bị ảnh hưởng: chạy thêm N lượt nữa, đỉnh nào còn giảm được thì gán -vô cực
 *             (lan truyền tới mọi đỉnh mà chu trình âm đi tới được).
 * Độ phức tạp: O(N * M) (chậm hơn Dijkstra nhưng xử lý được trọng số âm)
 * Ứng dụng  : Phát hiện cơ hội kinh doanh chênh lệch tỷ giá (arbitrage): trọng số = -log(tỷ giá).
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_bellman_ford.cpp -o bellman_ford
 */

#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

constexpr long long INF = 1LL << 60;
constexpr long long NEG_INF = -(1LL << 60);

std::vector<long long> bellman_ford(int n, const std::vector<std::array<long long, 3>> &edges, int s) {
    std::vector<long long> dist(n, INF);
    dist[s] = 0;
    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (auto [u, v, w] : edges) {
            if (dist[u] < INF && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; changed = true; }
        }
        if (!changed) break; // Dừng sớm khi đã hội tụ
    }
    for (int i = 0; i < n; ++i) // Lan truyền -vô cực
        for (auto [u, v, w] : edges)
            if (dist[u] < INF && (dist[u] == NEG_INF || dist[u] + w < dist[v])) dist[v] = NEG_INF;
    return dist;
}

int main() {
    std::vector<std::array<long long, 3>> e = {{0, 1, 4}, {0, 2, 5}, {1, 2, -3}, {2, 3, 2}, {3, 4, 1}};
    auto d = bellman_ford(5, e, 0);
    std::cout << "Khoang cach (co canh am): ";
    for (long long x : d) std::cout << x << ' ';
    std::cout << '\n';
    assert(d[2] == 1 && d[3] == 3 && d[4] == 4);

    // Chu trình âm 1 -> 2 -> 3 -> 1 (tổng -1); đỉnh 4 đi ra từ chu trình; đỉnh 5 không tới được
    std::vector<std::array<long long, 3>> neg = {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 1, -4}, {3, 4, 2}};
    auto dn = bellman_ford(6, neg, 0);
    assert(dn[0] == 0 && dn[1] == NEG_INF && dn[2] == NEG_INF && dn[4] == NEG_INF && dn[5] == INF);
    std::cout << "Do thi co chu trinh am: dinh 1..4 = -vo cuc, dinh 5 khong toi duoc\n";

    // Arbitrage: USD -> EUR -> JPY -> USD với tích tỷ giá > 1
    double rate[3][3] = {{1, 0.9, 0}, {0, 1, 160}, {0.0075, 0, 1}}; // 0.9 * 160 * 0.0075 = 1.08
    std::vector<std::array<long long, 3>> fx;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (i != j && rate[i][j] > 0) fx.push_back({i, j, static_cast<long long>(std::llround(-std::log(rate[i][j]) * 1e6))});
    auto dfx = bellman_ford(3, fx, 0);
    assert(dfx[0] == NEG_INF);
    std::cout << "Phat hien chenh lech ty gia: loi 8% moi vong\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
