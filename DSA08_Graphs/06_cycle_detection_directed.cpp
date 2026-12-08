/**
 * @file 06_cycle_detection_directed.cpp
 * @brief Thuật toán 8.6 - Phát hiện và in chu trình trong đồ thị CÓ HƯỚNG (DFS tô 3 màu).
 *
 * Đề bài    : Đồ thị có hướng có chu trình không? Nếu có, in ra một chu trình.
 *             Ứng dụng: phát hiện phụ thuộc vòng (A cần B, B cần C, C cần A) khi build hoặc cài gói.
 * Ý tưởng   : Màu WHITE = chưa thăm, GRAY = đang nằm trên đường DFS hiện tại (trong stack đệ quy), BLACK = đã xong.
 *             Gặp cạnh u -> v với v đang GRAY = "cạnh ngược" (back edge) -> có chu trình v -> ... -> u -> v.
 *             Gặp v BLACK thì KHÔNG phải chu trình (khác với đồ thị vô hướng, chỉ "đã thăm" là chưa đủ).
 *             Truy vết chu trình bằng parent[] từ u ngược về v.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_cycle_detection_directed.cpp -o cycle_directed
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class DirectedCycle {
    enum Color { WHITE, GRAY, BLACK };

public:
    explicit DirectedCycle(const std::vector<std::vector<int>> &adj)
        : adj_(adj), color_(adj.size(), WHITE), parent_(adj.size(), -1) {
        for (int s = 0; s < static_cast<int>(adj.size()) && cycle_.empty(); ++s)
            if (color_[s] == WHITE) dfs(s);
    }
    bool has_cycle() const { return !cycle_.empty(); }
    const std::vector<int> &cycle() const { return cycle_; }

private:
    bool dfs(int u) {
        color_[u] = GRAY;
        for (int v : adj_[u]) {
            if (color_[v] == GRAY) { // Cạnh ngược
                for (int x = u; x != v; x = parent_[x]) cycle_.push_back(x);
                cycle_.push_back(v);
                std::reverse(cycle_.begin(), cycle_.end());
                return true;
            }
            if (color_[v] == WHITE) {
                parent_[v] = u;
                if (dfs(v)) return true;
            }
        }
        color_[u] = BLACK;
        return false;
    }
    const std::vector<std::vector<int>> &adj_;
    std::vector<Color> color_;
    std::vector<int> parent_, cycle_;
};

// Kiểm tra bằng Kahn: có chu trình <=> không lấy hết được đỉnh bậc vào 0
static bool kahn_has_cycle(const std::vector<std::vector<int>> &adj) {
    int n = static_cast<int>(adj.size()), taken = 0;
    std::vector<int> indeg(n, 0), q;
    for (auto &l : adj) for (int v : l) ++indeg[v];
    for (int u = 0; u < n; ++u) if (!indeg[u]) q.push_back(u);
    while (!q.empty()) {
        int u = q.back();
        q.pop_back();
        ++taken;
        for (int v : adj[u]) if (--indeg[v] == 0) q.push_back(v);
    }
    return taken < n;
}

int main() {
    std::vector<std::vector<int>> g = {{1}, {2}, {3}, {1}, {}}; // 1 -> 2 -> 3 -> 1
    DirectedCycle dc(g);
    std::cout << "Chu trinh: ";
    for (int v : dc.cycle()) std::cout << v << " -> ";
    std::cout << dc.cycle().front() << '\n';
    assert(dc.has_cycle() && dc.cycle().size() == 3);
    std::vector<std::vector<int>> dag = {{1, 2}, {3}, {3}, {}}; // Kim cương: không có chu trình
    assert(!DirectedCycle(dag).has_cycle());

    std::mt19937 rng(206);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + static_cast<int>(rng() % 10);
        std::vector<std::vector<int>> a(n);
        for (int e = static_cast<int>(rng() % 15); e > 0; --e) a[rng() % n].push_back(static_cast<int>(rng() % n));
        DirectedCycle d(a);
        assert(d.has_cycle() == kahn_has_cycle(a));
        const auto &c = d.cycle();
        for (size_t i = 0; i < c.size(); ++i) { // Chu trình in ra phải là các cạnh thật
            int u = c[i], v = c[(i + 1) % c.size()];
            assert(std::find(a[u].begin(), a[u].end(), v) != a[u].end());
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
