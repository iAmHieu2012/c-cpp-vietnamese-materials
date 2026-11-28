/**
 * @file 04_bellman_ford.cpp
 * @brief Bài 4.6: Thuật toán Bellman-Ford O(V * E) xử lý cạnh trọng số âm, truy vết đường đi và phát hiện chu trình âm.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 04_bellman_ford.cpp -o 04_bellman_ford
 */

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

const long long INF = std::numeric_limits<long long>::max() / 4;

struct FullEdge {
    int u;
    int v;
    int weight;
};

// ============================================================================
// BELLMAN-FORD ALGORITHM (XỬ LÝ CẠNH ÂM & PHÁT HIỆN CHU TRÌNH ÂM) - O(V * E)
// ============================================================================
void bellmanFord(int V, const std::vector<FullEdge> &edges, int src) {
    std::vector<long long> dist(V, INF);
    std::vector<int> parent(V, -1);
    dist[src] = 0;

    // Thư giãn toàn bộ E cạnh trong tối đa V - 1 lượt
    for (int step = 1; step <= V - 1; ++step) {
        bool changed = false;
        for (const auto &e : edges) {
            if (dist[e.u] != INF && dist[e.u] + e.weight < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.weight;
                parent[e.v] = e.u;
                changed = true;
            }
        }
        if (!changed) break; // Dừng sớm nếu không còn cạnh nào tối ưu hơn
    }

    // Lượt thứ V: Nếu vẫn có cạnh thư giãn được -> Đồ thị tồn tại chu trình âm
    for (const auto &e : edges) {
        if (dist[e.u] != INF && dist[e.u] + e.weight < dist[e.v]) {
            std::cout << "  [Canh bao] Do thi chua CHU TRINH AM (Negative Weight Cycle)!\n";
            std::cout << "  -> Phat hien tiep tuc giam chi phi tai canh ("
                      << e.u << " -> " << e.v << ", w = " << e.weight << ").\n";
            return;
        }
    }

    // In khoảng cách ngắn nhất và truy vết lộ trình từ src đến từng đỉnh
    for (int i = 0; i < V; ++i) {
        std::cout << "  -> Dinh " << i << ": ";
        if (dist[i] == INF) {
            std::cout << "INF (Khong the di toi)\n";
            continue;
        }

        std::cout << "chi phi = " << dist[i] << " | Lo trinh: ";
        std::vector<int> path;
        for (int curr = i; curr != -1; curr = parent[curr]) {
            path.push_back(curr);
        }
        std::reverse(path.begin(), path.end());
        for (size_t idx = 0; idx < path.size(); ++idx) {
            std::cout << path[idx] << (idx + 1 < path.size() ? " -> " : "\n");
        }
    }
}

int main() {
    std::cout << "=== 1. BELLMAN-FORD VOI CANH TRONG SO AM (KHONG CHU TRINH AM) - O(V * E) ===\n";
    std::vector<FullEdge> validEdges = {
        {0, 1, 4},
        {0, 2, 5},
        {1, 2, -3}, // Cạnh âm: đi 0 -> 1 -> 2 tốn 4 + (-3) = 1 < 5
        {2, 3, 4}
    };
    bellmanFord(4, validEdges, 0);

    std::cout << "\n=== 2. KIEM CHUNG PHAT HIEN CHU TRINH AM (NEGATIVE WEIGHT CYCLE) ===\n";
    std::vector<FullEdge> negCycleEdges = {
        {0, 1, 2},
        {1, 2, -4},
        {2, 3, 1},
        {3, 1, 1}   // Chu trình 1 -> 2 -> 3 -> 1 có tổng trọng số = -4 + 1 + 1 = -2 < 0
    };
    bellmanFord(4, negCycleEdges, 0);

    return 0;
}
