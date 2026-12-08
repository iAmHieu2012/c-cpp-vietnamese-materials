/**
 * @file 01_hungarian_algorithm.cpp
 * @brief Thuật toán 19.1 - Thuật toán Hungary (Kuhn-Munkres): bài toán phân công chi phí nhỏ nhất trong O(N^3).
 *
 * Đề bài    : N người, M việc (N <= M), cost[i][j] = chi phí người i làm việc j. Mỗi người một việc khác nhau.
 *             Tổng chi phí nhỏ nhất? (Nhóm 9 dùng DP bitmask O(2^N N) - chỉ tới N ~ 20; nhóm 8 dùng Min Cost Flow.)
 * Ý tưởng   : Duy trì "thế vị" u[i] cho người và v[j] cho việc sao cho u[i] + v[j] <= cost[i][j] với mọi cặp
 *             (đối ngẫu của quy hoạch tuyến tính). Cạnh "chặt" là cạnh có dấu bằng.
 *             Thêm lần lượt từng người: tìm đường tăng chỉ qua cạnh chặt (giống Dijkstra trên chi phí thu gọn
 *             cost - u - v); khi kẹt thì điều chỉnh thế vị bằng delta nhỏ nhất để có thêm cạnh chặt.
 *             Khi mọi người được ghép, tổng chi phí = -v[0] (theo cách cài đặt chuẩn e-maxx).
 * Độ phức tạp: O(N^2 * M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 01_hungarian_algorithm.cpp -o hungarian
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

// Trả về chi phí nhỏ nhất; assignment[i] = việc của người i (đánh số từ 0)
long long hungarian(const std::vector<std::vector<long long>> &cost, std::vector<int> &assignment) {
    const int n = static_cast<int>(cost.size()), m = static_cast<int>(cost[0].size());
    const long long INF = LLONG_MAX / 4;
    std::vector<long long> u(n + 1, 0), v(m + 1, 0);
    std::vector<int> p(m + 1, 0), way(m + 1, 0); // p[j] = người đang làm việc j (đánh số từ 1), 0 = chưa có
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        std::vector<long long> minv(m + 1, INF);
        std::vector<bool> used(m + 1, false);
        do {
            used[j0] = true;
            int i0 = p[j0], j1 = 0;
            long long delta = INF;
            for (int j = 1; j <= m; ++j) {
                if (used[j]) continue;
                long long cur = cost[i0 - 1][j - 1] - u[i0] - v[j]; // Chi phí thu gọn
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= m; ++j) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do { // Lật đường tăng
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    assignment.assign(n, -1);
    for (int j = 1; j <= m; ++j) if (p[j]) assignment[p[j] - 1] = j - 1;
    return -v[0];
}

int main() {
    std::vector<std::vector<long long>> c = {{9, 2, 7, 8}, {6, 4, 3, 7}, {5, 8, 1, 8}, {7, 6, 9, 4}};
    std::vector<int> asg;
    long long best = hungarian(c, asg);
    std::cout << "Phan cong toi uu = " << best << ":";
    for (size_t i = 0; i < asg.size(); ++i) std::cout << " nguoi" << i << "->viec" << asg[i];
    std::cout << '\n';
    assert(best == 13);

    std::mt19937 rng(1901);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 6), m = n + static_cast<int>(rng() % 3);
        std::vector<std::vector<long long>> a(n, std::vector<long long>(m));
        for (auto &row : a) for (auto &x : row) x = static_cast<long long>(rng() % 201) - 50; // Có cả số âm
        std::vector<int> jobs(m);
        std::iota(jobs.begin(), jobs.end(), 0);
        long long brute = LLONG_MAX;
        do { // Hoán vị việc, n người đầu lấy n việc đầu
            long long s = 0;
            for (int i = 0; i < n; ++i) s += a[i][jobs[i]];
            brute = std::min(brute, s);
        } while (std::next_permutation(jobs.begin(), jobs.end()));
        std::vector<int> as;
        long long got = hungarian(a, as);
        long long check = 0;
        std::vector<bool> taken(m, false);
        for (int i = 0; i < n; ++i) { assert(!taken[as[i]]); taken[as[i]] = true; check += a[i][as[i]]; }
        assert(got == brute && check == got);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
