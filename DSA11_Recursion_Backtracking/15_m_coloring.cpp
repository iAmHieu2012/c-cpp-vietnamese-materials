/**
 * @file 15_m_coloring.cpp
 * @brief Thuật toán 11.15 - Tô đồ thị bằng M màu (M-Coloring) và đếm số cách tô (đa thức sắc số).
 *
 * Đề bài    : Tô màu các đỉnh bằng tối đa M màu sao cho hai đỉnh kề khác màu. Có tô được không? Có bao nhiêu cách?
 *             Ứng dụng: tô bản đồ (định lý 4 màu), cấp phát thanh ghi trong trình biên dịch, xếp lịch thi.
 * Ý tưởng   : Quay lui theo thứ tự đỉnh: thử từng màu chưa bị đỉnh kề (đã tô) dùng.
 *             Đếm số cách: không dừng khi gặp lời giải đầu tiên mà cộng dồn.
 *             Kiểm chứng: số cách tô chu trình C_n bằng k màu = (k-1)^n + (-1)^n (k-1); đồ thị đầy đủ K_n = k(k-1)...(k-n+1).
 * Độ phức tạp: O(M^N) xấu nhất
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_m_coloring.cpp -o m_coloring
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

class Coloring {
public:
    Coloring(const std::vector<std::vector<int>> &adj, int m) : adj_(adj), m_(m), color_(adj.size(), -1) {}
    long long count() { return go(0, false); }
    bool find(std::vector<int> &out) {
        bool ok = go(0, true) > 0;
        out = color_;
        return ok;
    }

private:
    long long go(size_t v, bool stop_at_first) {
        if (v == adj_.size()) return 1;
        long long total = 0;
        for (int c = 0; c < m_; ++c) {
            bool ok = true;
            for (int u : adj_[v]) if (color_[u] == c) { ok = false; break; }
            if (!ok) continue;
            color_[v] = c;
            total += go(v + 1, stop_at_first);
            if (stop_at_first && total) return total; // Giữ nguyên màu đã tô
            color_[v] = -1;
        }
        return total;
    }
    const std::vector<std::vector<int>> &adj_;
    int m_;
    std::vector<int> color_;
};

static std::vector<std::vector<int>> cycle(int n) {
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n; ++i) { g[i].push_back((i + 1) % n); g[(i + 1) % n].push_back(i); }
    return g;
}

int main() {
    // Bản đồ: 4 vùng, vùng 0 kề cả 3 vùng còn lại, 1-2 và 2-3 kề nhau
    std::vector<std::vector<int>> map = {{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}};
    std::vector<int> col;
    assert(!Coloring(map, 2).find(col));
    assert(Coloring(map, 3).find(col));
    std::cout << "To ban do bang 3 mau:";
    for (int c : col) std::cout << ' ' << c;
    std::cout << " | so cach = " << Coloring(map, 3).count() << '\n';
    for (int u = 0; u < 4; ++u) for (int v : map[u]) assert(col[u] != col[v]);

    for (int n = 3; n <= 8; ++n)
        for (int k = 1; k <= 4; ++k) {
            long long expected = static_cast<long long>(std::pow(k - 1, n)) + ((n % 2) ? -(k - 1) : (k - 1));
            assert(Coloring(cycle(n), k).count() == expected);
        }
    std::cout << "So cach to chu trinh C_n khop cong thuc (k-1)^n + (-1)^n (k-1)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
