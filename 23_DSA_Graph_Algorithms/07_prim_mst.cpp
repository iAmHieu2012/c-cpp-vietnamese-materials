/**
 * @file 07_prim_mst.cpp
 * @brief Bài 4.6: Thuật toán Prim tìm cây khung nhỏ nhất (MST) theo đỉnh kết hợp Min-Heap O((V + E) log V), in rõ từng cạnh được chọn.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 07_prim_mst.cpp -o 07_prim_mst
 */

#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct WeightedEdge {
    int u;
    int v;
    int w;
};

struct PrimCandidate {
    int weight;
    int vertex;
    int parent;

    bool operator>(const PrimCandidate &other) const {
        return weight > other.weight;
    }
};

// =============================================================================
// PRIM'S ALGORITHM (DỰA TRÊN ĐỈNH + MIN-HEAP) - O((V + E) log V)
// =============================================================================
void primMST(int V, const std::vector<WeightedEdge> &edges, int start = 0) {
    // Xây dựng danh sách kề cho đồ thị vô hướng
    std::vector<std::vector<std::pair<int, int>>> adj(V);
    for (const auto &e : edges) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});
    }

    std::vector<bool> in_mst(V, false);
    // Min-Heap lưu {trọng số cạnh, đỉnh đích, đỉnh cha đã thuộc MST}
    std::priority_queue<PrimCandidate, std::vector<PrimCandidate>,
                        std::greater<PrimCandidate>>
        pq;

    pq.push({0, start, -1});
    long long total_weight = 0;
    int vertices_taken = 0;
    std::vector<WeightedEdge> mst_edges;

    while (!pq.empty() && vertices_taken < V) {
        PrimCandidate top = pq.top();
        pq.pop();

        if (in_mst[top.vertex]) continue;

        in_mst[top.vertex] = true;
        total_weight += top.weight;
        ++vertices_taken;

        if (top.parent != -1) {
            mst_edges.push_back({top.parent, top.vertex, top.weight});
        }

        // Đẩy mọi cạnh kề nối từ đỉnh mới kết nạp sang các đỉnh chưa thuộc MST
        for (const auto &[next_v, w] : adj[top.vertex]) {
            if (!in_mst[next_v]) {
                pq.push({w, next_v, top.vertex});
            }
        }
    }

    std::cout << "=== PRIM'S MINIMUM SPANNING TREE TU DINH " << start
              << " (MIN-HEAP - O((V + E) log V)) ===\n";
    if (vertices_taken != V) {
        std::cout << "-> Do thi khong lien thong, khong ton tai cay khung!\n";
        return;
    }

    for (size_t i = 0; i < mst_edges.size(); ++i) {
        const auto &e = mst_edges[i];
        std::cout << "  Buoc " << (i + 1) << ": Chon canh (" << e.u << " - "
                  << e.v << ") | Trong so: " << e.w << "\n";
    }
    std::cout << "-> So canh MST: " << mst_edges.size() << " / " << (V - 1) << "\n";
    std::cout << "-> Tong trong so MST (Prim) = " << total_weight << "\n";
}

int main() {
    const int V = 5;
    std::vector<WeightedEdge> edges = {
        {0, 1, 2}, {0, 3, 6}, {1, 2, 3},
        {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}
    };

    primMST(V, edges, 0);
    return 0;
}
