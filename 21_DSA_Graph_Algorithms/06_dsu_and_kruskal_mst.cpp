/**
 * @file 06_dsu_and_kruskal_mst.cpp
 * @brief Bài 4.6: Cấu trúc Disjoint Set Union (Path Compression + Union by Rank) và thuật toán Kruskal tìm cây khung nhỏ nhất (MST) O(E log E).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 06_dsu_and_kruskal_mst.cpp -o 06_dsu_and_kruskal_mst
 */

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

// =============================================================================
// 1. DISJOINT SET UNION (PATH COMPRESSION + UNION BY RANK) - O(alpha(V)) ~ O(1)
// =============================================================================
class DSU {
private:
    std::vector<int> parent;
    std::vector<int> rank_arr;

public:
    explicit DSU(int n) : parent(n), rank_arr(n, 0) {
        std::iota(parent.begin(), parent.end(), 0); // parent[i] = i
    }

    // Path Compression: Nén toàn bộ đỉnh trên đường đi trỏ thẳng về gốc
    int find(int u) {
        if (parent[u] != u) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }

    // Union by Rank: Trả về true nếu gộp thành công (chưa cùng thành phần liên thông)
    bool unite(int u, int v) {
        int ru = find(u);
        int rv = find(v);
        if (ru == rv) return false; // Đã cùng tập -> Thêm cạnh sẽ tạo chu trình

        if (rank_arr[ru] < rank_arr[rv]) {
            parent[ru] = rv;
        } else if (rank_arr[ru] > rank_arr[rv]) {
            parent[rv] = ru;
        } else {
            parent[rv] = ru;
            ++rank_arr[ru];
        }
        return true;
    }
};

struct WeightedEdge {
    int u;
    int v;
    int w;

    bool operator<(const WeightedEdge &other) const {
        return w < other.w;
    }
};

// =============================================================================
// 2. KRUSKAL'S ALGORITHM (DỰA TRÊN CẠNH + DSU) - O(E log E)
// =============================================================================
void kruskalMST(int V, std::vector<WeightedEdge> edges) {
    // Bước 1: Sắp xếp toàn bộ cạnh tăng dần theo trọng số
    std::sort(edges.begin(), edges.end());

    DSU dsu(V);
    long long mst_weight = 0;
    std::vector<WeightedEdge> mst_edges;

    std::cout << "=== KRUSKAL'S MINIMUM SPANNING TREE (DSU + SORT - O(E log E)) ===\n";
    // Bước 2: Lần lượt xét các cạnh ngắn nhất; chỉ chọn nếu không tạo chu trình
    for (const auto &e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mst_weight += e.w;
            mst_edges.push_back(e);
            std::cout << "  [Chon]  Canh (" << e.u << " - " << e.v
                      << ") | Trong so: " << e.w << "\n";
            if (static_cast<int>(mst_edges.size()) == V - 1) break;
        } else {
            std::cout << "  [Bo qua] Canh (" << e.u << " - " << e.v
                      << ") | Trong so: " << e.w << " (tao chu trinh)\n";
        }
    }

    if (static_cast<int>(mst_edges.size()) != V - 1) {
        std::cout << "-> Do thi khong lien thong, khong ton tai cay khung!\n";
        return;
    }

    std::cout << "-> So canh MST: " << mst_edges.size() << " / " << (V - 1) << "\n";
    std::cout << "-> Tong trong so MST (Kruskal) = " << mst_weight << "\n";
}

int main() {
    const int V = 5;
    std::vector<WeightedEdge> edges = {
        {0, 1, 2}, {0, 3, 6}, {1, 2, 3},
        {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}
    };

    kruskalMST(V, edges);
    return 0;
}
