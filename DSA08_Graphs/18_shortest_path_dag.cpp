/**
 * @file 18_shortest_path_dag.cpp
 * @brief Thuật toán 8.18 - Đường đi ngắn nhất / DÀI nhất trên DAG theo thứ tự Topo, và đường găng (Critical Path).
 *
 * Đề bài    : (a) DAG có trọng số (có thể âm): khoảng cách ngắn nhất từ s trong O(N + M).
 *             (b) Lập kế hoạch dự án: công việc có thời lượng và quan hệ "phải xong A mới làm B".
 *                 Dự án xong sớm nhất sau bao lâu? Đây là đường DÀI nhất trong DAG (Critical Path Method).
 * Ý tưởng   : Duyệt đỉnh theo thứ tự topo; khi tới u thì dist[u] đã CHẮC CHẮN đúng (mọi đỉnh trỏ vào u đã xử lý)
 *             -> nới lỏng các cạnh ra khỏi u một lần là đủ.
 *             Đường dài nhất trên đồ thị TỔNG QUÁT là NP-khó, nhưng trên DAG thì dễ: chỉ cần đổi min thành max.
 * Độ phức tạp: O(N + M) (nhanh hơn Dijkstra, chấp nhận trọng số âm)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_shortest_path_dag.cpp -o shortest_path_dag
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr long long INF = 1LL << 60;
using AdjList = std::vector<std::vector<std::pair<int, long long>>>;

static std::vector<int> topo_order(const AdjList &adj) {
    int n = static_cast<int>(adj.size());
    std::vector<int> indeg(n, 0), order;
    for (auto &l : adj) for (auto [v, w] : l) ++indeg[v];
    for (int u = 0; u < n; ++u) if (!indeg[u]) order.push_back(u);
    for (size_t i = 0; i < order.size(); ++i)
        for (auto [v, w] : adj[order[i]]) if (--indeg[v] == 0) order.push_back(v);
    return order;
}

std::vector<long long> dag_shortest(const AdjList &adj, int s) {
    std::vector<long long> dist(adj.size(), INF);
    dist[s] = 0;
    for (int u : topo_order(adj)) {
        if (dist[u] == INF) continue;
        for (auto [v, w] : adj[u]) dist[v] = std::min(dist[v], dist[u] + w);
    }
    return dist;
}

// Thời điểm hoàn thành sớm nhất của dự án; duration[i] là thời lượng công việc i
long long critical_path(const std::vector<long long> &duration, const std::vector<std::pair<int, int>> &deps,
                        std::vector<int> &path) {
    int n = static_cast<int>(duration.size());
    AdjList adj(n);
    for (auto [a, b] : deps) adj[a].push_back({b, 0});
    std::vector<long long> finish(n, 0);
    std::vector<int> prev(n, -1);
    for (int u : topo_order(adj)) {
        finish[u] += duration[u]; // finish[u] trước đó = thời điểm sớm nhất được bắt đầu
        for (auto [v, w] : adj[u])
            if (finish[u] > finish[v]) { finish[v] = finish[u]; prev[v] = u; }
    }
    int last = static_cast<int>(std::max_element(finish.begin(), finish.end()) - finish.begin());
    path.clear();
    for (int v = last; v != -1; v = prev[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    return finish[last];
}

int main() {
    AdjList adj(6);
    auto edge = [&](int u, int v, long long w) { adj[u].push_back({v, w}); };
    edge(0, 1, 5); edge(0, 2, 3); edge(1, 3, 6); edge(1, 2, 2); edge(2, 4, 4); edge(2, 5, 2); edge(2, 3, 7);
    edge(3, 4, -1); edge(4, 5, -2);
    auto d = dag_shortest(adj, 1);
    std::cout << "Ngan nhat tu 1: ";
    for (long long x : d) std::cout << (x == INF ? std::string("INF") : std::to_string(x)) << ' ';
    std::cout << '\n';
    assert(d[0] == INF && d[2] == 2 && d[3] == 6 && d[4] == 5 && d[5] == 3);

    // 0: Thiết kế (3 ngày), 1: Backend (5), 2: Frontend (4), 3: Kiểm thử (2), 4: Viết tài liệu (1)
    std::vector<long long> dur = {3, 5, 4, 2, 1};
    std::vector<int> path;
    long long total = critical_path(dur, {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {0, 4}}, path);
    std::cout << "Du an xong som nhat sau " << total << " ngay, duong gang: ";
    for (int v : path) std::cout << v << ' ';
    std::cout << '\n';
    assert(total == 10 && path == std::vector<int>({0, 1, 3}));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
