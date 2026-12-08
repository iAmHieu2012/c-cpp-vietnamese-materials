/**
 * @file 35_tsp_bitmask.cpp
 * @brief Thuật toán 9.35 - Người du lịch (TSP) bằng DP bitmask Held-Karp, có in hành trình.
 *
 * Đề bài    : N thành phố (N <= 20), ma trận khoảng cách. Xuất phát từ 0, đi qua mỗi thành phố đúng một lần
 *             rồi quay về 0. Hành trình ngắn nhất?
 * Ý tưởng   : Vét cạn hoán vị: O(N!) (20! ~ 2.4 * 10^18). Held-Karp:
 *             dp[mask][v] = đường ngắn nhất xuất phát từ 0, đã thăm đúng tập mask, đang đứng ở v.
 *             dp[mask | 1<<u][u] = min(dp[mask][v] + d[v][u]) với u chưa thuộc mask.
 *             "Tập đã thăm" mã hóa bằng các bit của một số nguyên (bitmask).
 * Độ phức tạp: O(2^N * N^2) thời gian | O(2^N * N) bộ nhớ (N = 20: ~4 * 10^8 phép, ~80 MB với int)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 35_tsp_bitmask.cpp -o tsp
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

int tsp(const std::vector<std::vector<int>> &d, std::vector<int> &tour) {
    const int n = static_cast<int>(d.size()), FULL = 1 << n, INF = INT_MAX / 2;
    std::vector<std::vector<int>> dp(FULL, std::vector<int>(n, INF)), par(FULL, std::vector<int>(n, -1));
    dp[1][0] = 0;
    for (int mask = 1; mask < FULL; ++mask) {
        if (!(mask & 1)) continue; // Luôn chứa thành phố xuất phát
        for (int v = 0; v < n; ++v) {
            if (!(mask >> v & 1) || dp[mask][v] >= INF) continue;
            for (int u = 0; u < n; ++u) {
                if (mask >> u & 1) continue;
                int nm = mask | 1 << u, nd = dp[mask][v] + d[v][u];
                if (nd < dp[nm][u]) { dp[nm][u] = nd; par[nm][u] = v; }
            }
        }
    }
    int best = INF, last = 0;
    for (int v = 1; v < n; ++v)
        if (dp[FULL - 1][v] + d[v][0] < best) { best = dp[FULL - 1][v] + d[v][0]; last = v; }
    if (n == 1) { tour = {0, 0}; return 0; }
    tour.clear();
    for (int mask = FULL - 1, v = last; v != -1;) {
        tour.push_back(v);
        int p = par[mask][v];
        mask ^= 1 << v;
        v = p;
    }
    std::reverse(tour.begin(), tour.end());
    tour.push_back(0);
    return best;
}

int main() {
    std::vector<std::vector<int>> d = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
    std::vector<int> tour;
    int best = tsp(d, tour);
    std::cout << "Hanh trinh ngan nhat = " << best << ":";
    for (int v : tour) std::cout << ' ' << v;
    std::cout << '\n';
    assert(best == 80 && tour.front() == 0 && tour.back() == 0 && tour.size() == 5);

    std::mt19937 rng(335);
    for (int t = 0; t < 50; ++t) {
        int n = 2 + static_cast<int>(rng() % 6);
        std::vector<std::vector<int>> m(n, std::vector<int>(n, 0));
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) if (i != j) m[i][j] = 1 + static_cast<int>(rng() % 50);
        std::vector<int> perm(n - 1);
        std::iota(perm.begin(), perm.end(), 1);
        int brute = INT_MAX;
        do {
            int s = m[0][perm[0]] + m[perm.back()][0];
            for (size_t i = 0; i + 1 < perm.size(); ++i) s += m[perm[i]][perm[i + 1]];
            brute = std::min(brute, s);
        } while (std::next_permutation(perm.begin(), perm.end()));
        std::vector<int> tr;
        int got = tsp(m, tr);
        int check = 0;
        for (size_t i = 0; i + 1 < tr.size(); ++i) check += m[tr[i]][tr[i + 1]];
        assert(got == brute && check == got);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
