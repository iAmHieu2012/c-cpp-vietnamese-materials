/**
 * @file 16_hamiltonian_cycle.cpp
 * @brief Thuật toán 11.16 - Chu trình Hamilton (đi qua MỖI ĐỈNH đúng một lần rồi về điểm đầu): quay lui và DP bitmask.
 *
 * Đề bài    : Đồ thị vô hướng có chu trình Hamilton không? Nếu có, in một chu trình.
 *             So sánh: chu trình EULER (qua mỗi CẠNH một lần) giải được O(N + M) (nhóm 8, bài 25),
 *             còn Hamilton là NP-đầy đủ -> chỉ có thuật toán hàm mũ.
 * Ý tưởng   : - Quay lui: cố định đỉnh 0 là điểm đầu, thử nối dần các đỉnh chưa thăm kề với đỉnh cuối đường đi.
 *             - DP bitmask: can[mask][v] = có đường từ 0 qua đúng tập mask kết thúc tại v. O(2^N * N^2), không phụ thuộc
 *               may rủi như quay lui. Dùng để kiểm chứng.
 * Độ phức tạp: Quay lui O(N!) xấu nhất | DP O(2^N * N^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_hamiltonian_cycle.cpp -o hamiltonian_cycle
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

using Matrix = std::vector<std::vector<bool>>;

static bool extend(const Matrix &g, std::vector<int> &path, std::vector<bool> &used) {
    const int n = static_cast<int>(g.size());
    if (static_cast<int>(path.size()) == n) return g[path.back()][path[0]]; // Phải nối được về đỉnh đầu
    for (int v = 1; v < n; ++v) {
        if (used[v] || !g[path.back()][v]) continue;
        used[v] = true;
        path.push_back(v);
        if (extend(g, path, used)) return true;
        path.pop_back();
        used[v] = false;
    }
    return false;
}

bool hamiltonian_cycle(const Matrix &g, std::vector<int> &cycle) {
    const int n = static_cast<int>(g.size());
    if (n < 3) return false;
    cycle = {0};
    std::vector<bool> used(n, false);
    used[0] = true;
    return extend(g, cycle, used);
}

static bool hamiltonian_dp(const Matrix &g) {
    const int n = static_cast<int>(g.size());
    if (n < 3) return false;
    std::vector<std::vector<bool>> can(1 << n, std::vector<bool>(n, false));
    can[1][0] = true;
    for (int mask = 1; mask < (1 << n); ++mask)
        for (int v = 0; v < n; ++v) {
            if (!can[mask][v]) continue;
            for (int u = 0; u < n; ++u)
                if (!(mask >> u & 1) && g[v][u]) can[mask | 1 << u][u] = true;
        }
    for (int v = 1; v < n; ++v) if (can[(1 << n) - 1][v] && g[v][0]) return true;
    return false;
}

int main() {
    // Ngũ giác + đỉnh giữa nối với mọi đỉnh (bánh xe W5): có chu trình Hamilton
    int n = 6;
    Matrix wheel(n, std::vector<bool>(n, false));
    auto edge = [&](Matrix &m, int a, int b) { m[a][b] = m[b][a] = true; };
    for (int i = 0; i < 5; ++i) { edge(wheel, i, (i + 1) % 5); edge(wheel, i, 5); }
    std::vector<int> cyc;
    assert(hamiltonian_cycle(wheel, cyc));
    std::cout << "Chu trinh Hamilton:";
    for (int v : cyc) std::cout << ' ' << v;
    std::cout << " 0\n";
    for (int i = 0; i < n; ++i) assert(wheel[cyc[i]][cyc[(i + 1) % n]]);

    Matrix star(4, std::vector<bool>(4, false)); // Hình sao: không có
    for (int i = 1; i < 4; ++i) edge(star, 0, i);
    assert(!hamiltonian_cycle(star, cyc));

    std::mt19937 rng(516);
    for (int t = 0; t < 300; ++t) {
        int m = 3 + static_cast<int>(rng() % 6);
        Matrix g(m, std::vector<bool>(m, false));
        for (int a = 0; a < m; ++a) for (int b = a + 1; b < m; ++b) if (rng() % 2) edge(g, a, b);
        assert(hamiltonian_cycle(g, cyc) == hamiltonian_dp(g));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
