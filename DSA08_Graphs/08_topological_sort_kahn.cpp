/**
 * @file 08_topological_sort_kahn.cpp
 * @brief Thuật toán 8.8 - Sắp xếp Topo bằng thuật toán Kahn (BFS theo bậc vào) và bài Course Schedule.
 *
 * Đề bài    : DAG (đồ thị có hướng không chu trình) biểu diễn quan hệ "u phải làm trước v".
 *             Tìm một thứ tự làm việc hợp lệ; nếu có chu trình thì báo không thể.
 * Ý tưởng   : Đỉnh có bậc vào 0 không phụ thuộc gì -> làm được ngay. Lấy nó ra, giảm bậc vào các đỉnh kề;
 *             đỉnh nào về 0 thì đưa vào hàng đợi. Nếu cuối cùng lấy ra được ít hơn N đỉnh -> có chu trình.
 *             Dùng priority_queue (min-heap) thay cho queue sẽ cho thứ tự topo NHỎ NHẤT theo từ điển.
 * Độ phức tạp: O(N + M) (O((N + M) log N) với min-heap)
 * Ứng dụng  : Thứ tự build trong Make/CMake, thứ tự học môn, cài gói phần mềm, tính ô Excel phụ thuộc nhau.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_topological_sort_kahn.cpp -o topo_kahn
 */

#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

// Trả về thứ tự topo nhỏ nhất theo từ điển; rỗng nếu có chu trình
std::vector<int> topo_sort(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<int>> adj(n);
    std::vector<int> indeg(n, 0);
    for (auto [u, v] : edges) { adj[u].push_back(v); ++indeg[v]; }
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    for (int u = 0; u < n; ++u) if (indeg[u] == 0) pq.push(u);
    std::vector<int> order;
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) pq.push(v);
    }
    if (static_cast<int>(order.size()) < n) return {};
    return order;
}

// Course Schedule: prerequisites[i] = {a, b} nghĩa là phải học b trước a
bool can_finish(int courses, const std::vector<std::pair<int, int>> &prerequisites) {
    std::vector<std::pair<int, int>> edges;
    for (auto [a, b] : prerequisites) edges.push_back({b, a});
    return courses == 0 || !topo_sort(courses, edges).empty();
}

int main() {
    // 5: Toán cơ bản, 4: Lập trình C, 2: Cấu trúc dữ liệu, 3: Giải thuật, 0: Đồ án, 1: Mạng máy tính
    std::vector<std::pair<int, int>> e = {{5, 2}, {5, 0}, {4, 0}, {4, 1}, {2, 3}, {3, 1}};
    auto order = topo_sort(6, e);
    std::cout << "Thu tu topo nho nhat: ";
    for (int v : order) std::cout << v << ' ';
    std::cout << '\n';
    assert(order == std::vector<int>({4, 5, 0, 2, 3, 1}));
    assert(can_finish(2, {{1, 0}}) && !can_finish(2, {{1, 0}, {0, 1}}));

    std::mt19937 rng(208);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 10);
        std::vector<std::pair<int, int>> ed(rng() % 15);
        for (auto &x : ed) x = {static_cast<int>(rng() % n), static_cast<int>(rng() % n)};
        auto ord = topo_sort(n, ed);
        if (ord.empty()) continue;
        std::vector<int> pos(n);
        for (int i = 0; i < n; ++i) pos[ord[i]] = i;
        for (auto [u, v] : ed) assert(pos[u] < pos[v]); // Mọi cạnh đi từ trước ra sau
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
