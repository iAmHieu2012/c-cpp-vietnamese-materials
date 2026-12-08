/**
 * @file 33_hopcroft_karp.cpp
 * @brief Thuật toán 8.33 - Ghép cặp cực đại Hopcroft-Karp O(M sqrt N) cho đồ thị hai phía lớn.
 *
 * Đề bài    : Như bài 32 nhưng N, M tới 10^5 (Kuhn O(N * M) quá chậm).
 * Ý tưởng   : Mỗi pha tìm ĐỒNG THỜI nhiều đường tăng ngắn nhất, rời nhau về đỉnh:
 *             1) BFS từ mọi đỉnh trái chưa ghép, tính khoảng cách theo đường xen kẽ.
 *             2) DFS từ từng đỉnh trái chưa ghép, chỉ đi theo đúng tầng dist + 1, tăng luồng dọc đường tìm được.
 *             Chứng minh: chỉ cần O(sqrt N) pha. Thực chất là thuật toán Dinic trên mạng sức chứa 1.
 * Độ phức tạp: O(M sqrt N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 33_hopcroft_karp.cpp -o hopcroft_karp
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

class HopcroftKarp {
public:
    HopcroftKarp(int left, int right, const std::vector<std::vector<int>> &adj)
        : L_(left), adj_(adj), match_l_(left, -1), match_r_(right, -1), dist_(left) {}

    int max_matching() {
        int result = 0;
        while (bfs())
            for (int u = 0; u < L_; ++u)
                if (match_l_[u] == -1 && dfs(u)) ++result;
        return result;
    }

private:
    bool bfs() {
        std::queue<int> q;
        bool found = false;
        for (int u = 0; u < L_; ++u) {
            if (match_l_[u] == -1) { dist_[u] = 0; q.push(u); }
            else dist_[u] = INT_MAX;
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj_[u]) {
                int w = match_r_[v];
                if (w == -1) found = true; // Có đường tăng tới đỉnh phải tự do
                else if (dist_[w] == INT_MAX) { dist_[w] = dist_[u] + 1; q.push(w); }
            }
        }
        return found;
    }
    bool dfs(int u) {
        for (int v : adj_[u]) {
            int w = match_r_[v];
            if (w == -1 || (dist_[w] == dist_[u] + 1 && dfs(w))) {
                match_l_[u] = v;
                match_r_[v] = u;
                return true;
            }
        }
        dist_[u] = INT_MAX; // Ngõ cụt: không thử lại trong pha này
        return false;
    }
    int L_;
    const std::vector<std::vector<int>> &adj_;
    std::vector<int> match_l_, match_r_, dist_;
};

static int kuhn(int L, int R, const std::vector<std::vector<int>> &adj) {
    std::vector<int> match(R, -1);
    std::vector<bool> seen;
    auto rec = [&](auto &&self, int u) -> bool {
        for (int v : adj[u]) {
            if (seen[v]) continue;
            seen[v] = true;
            if (match[v] == -1 || self(self, match[v])) { match[v] = u; return true; }
        }
        return false;
    };
    int cnt = 0;
    for (int u = 0; u < L; ++u) { seen.assign(R, false); cnt += rec(rec, u); }
    return cnt;
}

int main() {
    std::mt19937 rng(233);
    for (int t = 0; t < 300; ++t) {
        int L = 1 + static_cast<int>(rng() % 30), R = 1 + static_cast<int>(rng() % 30);
        std::vector<std::vector<int>> a(L);
        for (int u = 0; u < L; ++u) for (int v = 0; v < R; ++v) if (rng() % 5 == 0) a[u].push_back(v);
        assert(HopcroftKarp(L, R, a).max_matching() == kuhn(L, R, a));
    }
    // Đồ thị lớn: 50000 x 50000, mỗi đỉnh trái nối 3 đỉnh phải
    const int N = 50000;
    std::vector<std::vector<int>> big(N);
    for (int u = 0; u < N; ++u) big[u] = {u, (u + 1) % N, static_cast<int>(rng() % N)};
    int m = HopcroftKarp(N, N, big).max_matching();
    std::cout << "Do thi 50000 x 50000: ghep cap cuc dai = " << m << '\n';
    assert(m == N); // Luôn ghép được u -> u
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
