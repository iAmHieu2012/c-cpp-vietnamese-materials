/**
 * @file 17_floyd_warshall.cpp
 * @brief Thuật toán 8.17 - Floyd-Warshall: đường đi ngắn nhất giữa MỌI cặp đỉnh, có truy vết đường đi.
 *
 * Đề bài    : Đồ thị N <= 400 đỉnh (trọng số có thể âm, không có chu trình âm). Tính dist[i][j] với mọi i, j
 *             và in đường đi.
 * Ý tưởng   : Quy hoạch động: dp_k[i][j] = đường ngắn nhất từ i tới j chỉ đi qua các đỉnh trung gian trong {0..k}.
 *             dp_k[i][j] = min(dp_{k-1}[i][j], dp_{k-1}[i][k] + dp_{k-1}[k][j]). Cập nhật tại chỗ được.
 *             Vòng k PHẢI nằm ngoài cùng (đặt sai thứ tự vòng lặp là lỗi kinh điển).
 *             next[i][j] = đỉnh kế tiếp sau i trên đường ngắn nhất tới j -> truy vết.
 *             Có chu trình âm <=> tồn tại dist[i][i] < 0 sau khi chạy xong.
 * Độ phức tạp: O(N^3) thời gian | O(N^2) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_floyd_warshall.cpp -o floyd_warshall
 */

#include <cassert>
#include <iostream>
#include <vector>

constexpr long long INF = 1LL << 60;

class FloydWarshall {
public:
    explicit FloydWarshall(const std::vector<std::vector<long long>> &w) : n_(static_cast<int>(w.size())), d_(w), nxt_(n_, std::vector<int>(n_, -1)) {
        for (int i = 0; i < n_; ++i)
            for (int j = 0; j < n_; ++j)
                if (d_[i][j] < INF) nxt_[i][j] = j;
        for (int i = 0; i < n_; ++i) { if (d_[i][i] > 0) d_[i][i] = 0; nxt_[i][i] = i; }
        for (int k = 0; k < n_; ++k)
            for (int i = 0; i < n_; ++i) {
                if (d_[i][k] >= INF) continue;
                for (int j = 0; j < n_; ++j)
                    if (d_[k][j] < INF && d_[i][k] + d_[k][j] < d_[i][j]) {
                        d_[i][j] = d_[i][k] + d_[k][j];
                        nxt_[i][j] = nxt_[i][k];
                    }
            }
    }
    long long dist(int i, int j) const { return d_[i][j]; }
    bool has_negative_cycle() const {
        for (int i = 0; i < n_; ++i) if (d_[i][i] < 0) return true;
        return false;
    }
    std::vector<int> path(int i, int j) const {
        if (nxt_[i][j] == -1) return {};
        std::vector<int> p = {i};
        while (i != j) { i = nxt_[i][j]; p.push_back(i); }
        return p;
    }

private:
    int n_;
    std::vector<std::vector<long long>> d_;
    std::vector<std::vector<int>> nxt_;
};

int main() {
    std::vector<std::vector<long long>> w = {
        {0, 3, INF, 7},
        {8, 0, 2, INF},
        {5, INF, 0, 1},
        {2, INF, INF, 0},
    };
    FloydWarshall fw(w);
    std::cout << "Ma tran khoang cach:\n";
    for (int i = 0; i < 4; ++i) {
        std::cout << "  ";
        for (int j = 0; j < 4; ++j) std::cout << fw.dist(i, j) << ' ';
        std::cout << '\n';
    }
    auto p = fw.path(0, 3);
    std::cout << "Duong 0 -> 3: ";
    for (int v : p) std::cout << v << ' ';
    std::cout << '\n';
    assert(fw.dist(0, 3) == 6 && p == std::vector<int>({0, 1, 2, 3}));
    assert(fw.dist(3, 2) == 7 && fw.dist(1, 0) == 5 && !fw.has_negative_cycle());

    std::vector<std::vector<long long>> neg = {{0, 1, INF}, {INF, 0, -3}, {1, INF, 0}};
    assert(FloydWarshall(neg).has_negative_cycle());
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
