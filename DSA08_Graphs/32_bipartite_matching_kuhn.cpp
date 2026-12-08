/**
 * @file 32_bipartite_matching_kuhn.cpp
 * @brief Thuật toán 8.32 - Ghép cặp cực đại trên đồ thị hai phía bằng thuật toán Kuhn (đường tăng DFS).
 *
 * Đề bài    : N ứng viên, M công việc; ứng viên i làm được một số việc. Mỗi người nhận tối đa 1 việc,
 *             mỗi việc giao cho tối đa 1 người. Giao được nhiều nhất bao nhiêu việc?
 * Ý tưởng   : Với mỗi ứng viên u, tìm đường tăng xen kẽ bằng DFS: thử từng việc v của u;
 *             nếu v chưa ai làm, hoặc người đang làm v (match[v]) có thể chuyển sang việc khác (đệ quy)
 *             thì giao v cho u. visited[] reset mỗi lần thử ứng viên mới.
 *             Đây là Ford-Fulkerson trên mạng sức chứa 1, viết gọn riêng cho đồ thị hai phía.
 * Độ phức tạp: O(N * M) với M là số cạnh (Hopcroft-Karp nhanh hơn: O(M sqrt N), bài 33)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 32_bipartite_matching_kuhn.cpp -o bipartite_matching_kuhn
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class Kuhn {
public:
    Kuhn(int left, int right, const std::vector<std::vector<int>> &adj) : adj_(adj), match_(right, -1) {
        for (int u = 0; u < left; ++u) {
            seen_.assign(right, false);
            if (try_kuhn(u)) ++size_;
        }
    }
    int size() const { return size_; }
    int matched_left_of(int v) const { return match_[v]; }

private:
    bool try_kuhn(int u) {
        for (int v : adj_[u]) {
            if (seen_[v]) continue;
            seen_[v] = true;
            if (match_[v] == -1 || try_kuhn(match_[v])) { match_[v] = u; return true; }
        }
        return false;
    }
    const std::vector<std::vector<int>> &adj_;
    std::vector<int> match_;
    std::vector<bool> seen_;
    int size_ = 0;
};

int main() {
    // Ứng viên 0: việc {0, 1}; 1: {0}; 2: {1, 2}; 3: {2}
    std::vector<std::vector<int>> adj = {{0, 1}, {0}, {1, 2}, {2}};
    Kuhn k(4, 3, adj);
    std::cout << "Ghep duoc " << k.size() << " cap:";
    for (int v = 0; v < 3; ++v) std::cout << " viec" << v << "<-nguoi" << k.matched_left_of(v);
    std::cout << '\n';
    assert(k.size() == 3);

    std::mt19937 rng(232);
    for (int t = 0; t < 300; ++t) {
        int L = 1 + static_cast<int>(rng() % 6), R = 1 + static_cast<int>(rng() % 6);
        std::vector<std::vector<int>> a(L);
        for (int u = 0; u < L; ++u) for (int v = 0; v < R; ++v) if (rng() % 3 == 0) a[u].push_back(v);
        // Vét cạn: thử mọi tập con bên trái và kiểm tra ghép được hết bằng hoán vị gán
        int best = 0;
        std::vector<int> assign(L, -1);
        std::vector<bool> used(R, false);
        auto rec = [&](auto &&self, int u, int cnt) -> void {
            if (u == L) { best = std::max(best, cnt); return; }
            self(self, u + 1, cnt);
            for (int v : a[u]) if (!used[v]) { used[v] = true; self(self, u + 1, cnt + 1); used[v] = false; }
        };
        rec(rec, 0, 0);
        assert(Kuhn(L, R, a).size() == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
