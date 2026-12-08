/**
 * @file 06_tree_isomorphism.cpp
 * @brief Thuật toán 15.6 - Kiểm tra hai cây ĐẲNG CẤU (cùng hình dạng) bằng thuật toán AHU: mã chuẩn hóa từ dưới lên.
 *
 * Đề bài    : (a) Hai cây CÓ GỐC có cùng cấu trúc không (bỏ qua thứ tự con)? (b) Hai cây KHÔNG GỐC thì sao?
 *             Ứng dụng: so sánh cấu trúc phân tử hóa học, phát hiện cây con trùng lặp, đếm số dạng cây.
 * Ý tưởng   : AHU (Aho-Hopcroft-Ullman): gán cho mỗi đỉnh một mã số; lá có mã 0.
 *             Mã của đỉnh = id của DANH SÁCH ĐÃ SẮP XẾP các mã con (dùng map<vector<int>, int> để cấp id).
 *             Sắp xếp làm cho thứ tự con không còn quan trọng. Hai cây có gốc đẳng cấu <=> mã gốc bằng nhau
 *             (khi dùng CHUNG một map cấp id).
 *             Cây không gốc: lấy TÂM của cây (1 hoặc 2 đỉnh, nhóm 8 bài 35) làm gốc, thử các cách ghép tâm.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_tree_isomorphism.cpp -o tree_isomorphism
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <vector>

using Adj = std::vector<std::vector<int>>;

class AHU {
public:
    int rooted_code(const Adj &adj, int root) {
        const int n = static_cast<int>(adj.size());
        std::vector<int> parent(n, -1), order = {root}, code(n);
        parent[root] = root;
        for (size_t i = 0; i < order.size(); ++i)
            for (int v : adj[order[i]]) if (parent[v] == -1) { parent[v] = order[i]; order.push_back(v); }
        for (size_t i = order.size(); i-- > 0;) {
            int u = order[i];
            std::vector<int> kids;
            for (int v : adj[u]) if (v != root && parent[v] == u) kids.push_back(code[v]); // Chỉ lấy các con
            std::sort(kids.begin(), kids.end());
            auto it = ids_.find(kids);
            code[u] = (it != ids_.end()) ? it->second : (ids_[kids] = static_cast<int>(ids_.size()));
        }
        return code[root];
    }

private:
    std::map<std::vector<int>, int> ids_;
};

static std::vector<int> centers(const Adj &adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<int> deg(n), leaves;
    for (int u = 0; u < n; ++u) { deg[u] = static_cast<int>(adj[u].size()); if (deg[u] <= 1) leaves.push_back(u); }
    int remaining = n;
    while (remaining > 2) { // Bóc lá từng lớp
        remaining -= static_cast<int>(leaves.size());
        std::vector<int> next;
        for (int u : leaves)
            for (int v : adj[u]) if (--deg[v] == 1) next.push_back(v);
        leaves.swap(next);
    }
    return leaves;
}

bool unrooted_isomorphic(const Adj &a, const Adj &b) {
    if (a.size() != b.size()) return false;
    AHU ahu; // Dùng chung bảng id cho cả hai cây
    auto ca = centers(a), cb = centers(b);
    if (ca.size() != cb.size()) return false;
    int code_a = ahu.rooted_code(a, ca[0]);
    for (int c : cb) if (ahu.rooted_code(b, c) == code_a) return true;
    return false;
}

static Adj from_parents(const std::vector<int> &par) {
    Adj g(par.size());
    for (size_t v = 1; v < par.size(); ++v) { g[v].push_back(par[v]); g[par[v]].push_back(static_cast<int>(v)); }
    return g;
}

int main() {
    // Cùng hình dạng, đánh số khác nhau
    Adj t1 = from_parents({-1, 0, 0, 1, 1}), t2 = from_parents({-1, 0, 1, 1, 0});
    Adj path = from_parents({-1, 0, 1, 2, 3});
    std::cout << "t1 ~ t2? " << unrooted_isomorphic(t1, t2) << " | t1 ~ duong thang? " << unrooted_isomorphic(t1, path) << '\n';
    assert(unrooted_isomorphic(t1, t2) && !unrooted_isomorphic(t1, path));

    std::mt19937 rng(1506);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 30);
        std::vector<int> par(n, -1);
        for (int v = 1; v < n; ++v) par[v] = static_cast<int>(rng() % v);
        Adj a = from_parents(par);
        // Đánh số lại ngẫu nhiên -> phải đẳng cấu
        std::vector<int> perm(n);
        std::iota(perm.begin(), perm.end(), 0);
        std::shuffle(perm.begin(), perm.end(), rng);
        Adj b(n);
        for (int u = 0; u < n; ++u) for (int v : a[u]) b[perm[u]].push_back(perm[v]);
        assert(unrooted_isomorphic(a, b));
    }
    // Đếm số cây không gốc khác nhau với 7 đỉnh = 11 (OEIS A000055) bằng cách sinh nhiều cây ngẫu nhiên
    std::vector<Adj> classes;
    for (int t = 0; t < 4000; ++t) {
        std::vector<int> par(7, -1);
        for (int v = 1; v < 7; ++v) par[v] = static_cast<int>(rng() % v);
        Adj g = from_parents(par);
        bool found = false;
        for (auto &c : classes) if (unrooted_isomorphic(g, c)) { found = true; break; }
        if (!found) classes.push_back(g);
    }
    std::cout << "So dang cay 7 dinh tim duoc: " << classes.size() << " (OEIS A000055: 11)\n";
    assert(classes.size() == 11);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
