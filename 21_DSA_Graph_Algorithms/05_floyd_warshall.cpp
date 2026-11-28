/**
 * @file 05_floyd_warshall.cpp
 * @brief Bài 4.6: Thuật toán Floyd-Warshall O(V^3) tìm đường đi ngắn nhất giữa mọi cặp đỉnh (All-Pairs) kèm ma trận next[][] truy vết lộ trình.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 05_floyd_warshall.cpp -o 05_floyd_warshall
 */

#include <iomanip>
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
// FLOYD-WARSHALL ALGORITHM (ALL-PAIRS SHORTEST PATHS + TRUY VẾT) - O(V^3)
// ============================================================================
bool floydWarshall(int V,
                   const std::vector<FullEdge> &edges,
                   std::vector<std::vector<long long>> &dist,
                   std::vector<std::vector<int>> &next) {
    dist.assign(V, std::vector<long long>(V, INF));
    next.assign(V, std::vector<int>(V, -1));

    for (int i = 0; i < V; ++i) {
        dist[i][i] = 0;
        next[i][i] = i;
    }

    for (const auto &e : edges) {
        if (e.weight < dist[e.u][e.v]) {
            dist[e.u][e.v] = e.weight;
            next[e.u][e.v] = e.v; // Đi trực tiếp từ u sang v
        }
    }

    // Quy hoạch động thử từng đỉnh trung gian k từ 0 đến V - 1
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j = 0; j < V; ++j) {
                if (dist[k][j] == INF) continue;
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k]; // Bước tiếp theo từ i tới j đi theo hướng từ i tới k
                }
            }
        }
    }

    // Kiểm tra chu trình âm trên đường chéo chính
    for (int i = 0; i < V; ++i) {
        if (dist[i][i] < 0) {
            return false;
        }
    }
    return true;
}

void printPath(int u, int v,
               const std::vector<std::vector<long long>> &dist,
               const std::vector<std::vector<int>> &next) {
    std::cout << "  Lo trinh (" << u << " -> " << v << "): ";
    if (next[u][v] == -1) {
        std::cout << "Khong co duong di\n";
        return;
    }

    std::vector<int> path;
    int curr = u;
    path.push_back(curr);
    while (curr != v) {
        curr = next[curr][v];
        path.push_back(curr);
    }

    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i] << (i + 1 < path.size() ? " -> " : "");
    }
    std::cout << " (tong chi phi = " << dist[u][v] << ")\n";
}

int main() {
    const int V = 4;
    std::vector<FullEdge> edges = {
        {0, 1, 4},
        {0, 2, 5},
        {1, 2, -3}, // Cạnh trọng số âm giúp rút ngắn 0 -> 2 và 1 -> 3
        {1, 3, 6},
        {2, 3, 4}
    };

    std::vector<std::vector<long long>> dist;
    std::vector<std::vector<int>> next;

    if (!floydWarshall(V, edges, dist, next)) {
        std::cout << "[Canh bao] Do thi chua chu trinh am!\n";
        return 0;
    }

    std::cout << "=== 1. FLOYD-WARSHALL: MA TRAN KHOANG CACH MOI CAP DINH (O(V^3)) ===\n";
    std::cout << "      ";
    for (int j = 0; j < V; ++j) {
        std::cout << std::setw(6) << j;
    }
    std::cout << "\n";

    for (int i = 0; i < V; ++i) {
        std::cout << "  [" << i << "] ";
        for (int j = 0; j < V; ++j) {
            if (dist[i][j] == INF) std::cout << std::setw(6) << "INF";
            else std::cout << std::setw(6) << dist[i][j];
        }
        std::cout << "\n";
    }

    std::cout << "\n=== 2. TRUY VET LO TRINH BANG MA TRAN next[][] ===\n";
    printPath(0, 2, dist, next);
    printPath(0, 3, dist, next);
    printPath(1, 3, dist, next);
    printPath(3, 0, dist, next);

    return 0;
}
