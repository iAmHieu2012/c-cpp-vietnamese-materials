/**
 * @file 36_find_negative_cycle.cpp
 * @brief Thuật toán 8.36 - Tìm và IN RA một chu trình âm bằng Bellman-Ford (nguồn ảo tới mọi đỉnh).
 *
 * Đề bài    : Đồ thị có hướng có trọng số. Nếu có chu trình tổng âm (ở BẤT KỲ đâu) thì in ra các đỉnh của nó.
 * Ý tưởng   : Khởi tạo dist = 0 cho MỌI đỉnh (tương đương thêm nguồn ảo nối tới mọi đỉnh bằng cạnh 0)
 *             -> tìm được chu trình âm kể cả khi không tới được từ một nguồn cụ thể.
 *             Chạy N lượt relax; nếu lượt thứ N vẫn cập nhật đỉnh x thì x nằm trên hoặc "phía sau" một chu trình âm.
 *             Đi ngược parent N lần từ x chắc chắn rơi VÀO chu trình; từ đó đi ngược tới khi gặp lại -> lấy chu trình.
 * Độ phức tạp: O(N * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 36_find_negative_cycle.cpp -o find_negative_cycle
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

std::vector<int> find_negative_cycle(int n, const std::vector<std::array<long long, 3>> &edges) {
    std::vector<long long> dist(n, 0);
    std::vector<int> parent(n, -1);
    int x = -1;
    for (int i = 0; i < n; ++i) {
        x = -1;
        for (auto [u, v, w] : edges)
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = static_cast<int>(u);
                x = static_cast<int>(v);
            }
    }
    if (x == -1) return {};
    for (int i = 0; i < n; ++i) x = parent[x]; // Chắc chắn đã vào trong chu trình
    std::vector<int> cycle;
    for (int v = x;; v = parent[v]) {
        cycle.push_back(v);
        if (v == x && cycle.size() > 1) break;
    }
    std::reverse(cycle.begin(), cycle.end());
    return cycle; // Đỉnh đầu == đỉnh cuối
}

int main() {
    std::vector<std::array<long long, 3>> e = {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 1, -5}, {4, 4, 0}};
    auto c = find_negative_cycle(5, e);
    std::cout << "Chu trinh am: ";
    for (int v : c) std::cout << v << ' ';
    std::cout << '\n';
    assert(c.size() == 4 && c.front() == c.back());
    assert(find_negative_cycle(3, {{0, 1, -1}, {1, 2, -1}}).empty());

    std::mt19937 rng(236);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 7);
        std::vector<std::array<long long, 3>> ed(rng() % 12);
        for (auto &x : ed) x = {static_cast<long long>(rng() % n), static_cast<long long>(rng() % n), static_cast<long long>(rng() % 10) - 3};
        // Floyd-Warshall: có chu trình âm <=> d[i][i] < 0
        const long long INF = 1LL << 50;
        std::vector<std::vector<long long>> d(n, std::vector<long long>(n, INF));
        for (int i = 0; i < n; ++i) d[i][i] = 0;
        for (auto [u, v, w] : ed) d[u][v] = std::min(d[u][v], w);
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (d[i][k] < INF && d[k][j] < INF) d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
        bool neg = false;
        for (int i = 0; i < n; ++i) neg |= d[i][i] < 0;
        auto cyc = find_negative_cycle(n, ed);
        assert(neg == !cyc.empty());
        if (!cyc.empty()) { // Kiểm tra chu trình in ra có thật và tổng âm
            long long total = 0;
            for (size_t i = 0; i + 1 < cyc.size(); ++i) {
                long long best = INF;
                for (auto [u, v, w] : ed) if (u == cyc[i] && v == cyc[i + 1]) best = std::min(best, w);
                assert(best < INF);
                total += best;
            }
            assert(total < 0);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
