/**
 * @file 40_dice_probability.cpp
 * @brief Thuật toán 9.40 - DP xác suất: tổng N viên xúc xắc, và xác suất quân Mã còn trên bàn cờ sau K bước.
 *
 * Đề bài    : (a) Gieo N viên xúc xắc 6 mặt. Xác suất tổng bằng S? Số cách ra tổng S (lấy modulo)?
 *             (b) Knight Probability: quân Mã trên bàn N x N đi ngẫu nhiên K bước (8 hướng đều nhau).
 *                 Xác suất nó vẫn còn trên bàn?
 * Ý tưởng   : DP trên PHÂN PHỐI xác suất thay vì một giá trị:
 *             (a) ways[i][s] = Σ_{f=1..6} ways[i-1][s-f]; xác suất = ways / 6^N.
 *             (b) p[k][r][c] = xác suất đứng ở (r, c) sau k bước; mỗi bước chia đều 1/8 cho 8 ô đích,
 *                 khối lượng rơi ra ngoài bàn thì mất. Đáp án = tổng xác suất còn lại.
 * Độ phức tạp: (a) O(N * 6N * 6) | (b) O(K * N^2 * 8)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 40_dice_probability.cpp -o dice_probability
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

std::vector<double> dice_distribution(int n) { // dist[s] = P(tổng = s)
    std::vector<double> dist(6 * n + 1, 0.0);
    dist[0] = 1.0;
    for (int i = 1; i <= n; ++i) {
        std::vector<double> next(6 * n + 1, 0.0);
        for (int s = 0; s <= 6 * (i - 1); ++s)
            if (dist[s] > 0) for (int f = 1; f <= 6; ++f) next[s + f] += dist[s] / 6.0;
        dist.swap(next);
    }
    return dist;
}

double knight_probability(int n, int k, int r0, int c0) {
    const int dr[] = {1, 1, -1, -1, 2, 2, -2, -2}, dc[] = {2, -2, 2, -2, 1, -1, 1, -1};
    std::vector<std::vector<double>> p(n, std::vector<double>(n, 0.0));
    p[r0][c0] = 1.0;
    for (int step = 0; step < k; ++step) {
        std::vector<std::vector<double>> q(n, std::vector<double>(n, 0.0));
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c) {
                if (p[r][c] == 0) continue;
                for (int d = 0; d < 8; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < n && nc >= 0 && nc < n) q[nr][nc] += p[r][c] / 8.0;
                }
            }
        p.swap(q);
    }
    double total = 0;
    for (auto &row : p) for (double x : row) total += x;
    return total;
}

int main() {
    auto d2 = dice_distribution(2);
    std::cout << "2 xuc xac: P(tong = 7) = " << d2[7] << " (= 6/36)\n";
    assert(std::fabs(d2[7] - 6.0 / 36) < 1e-12 && std::fabs(d2[2] - 1.0 / 36) < 1e-12);
    auto d3 = dice_distribution(3);
    double sum = 0;
    for (double x : d3) sum += x;
    assert(std::fabs(sum - 1.0) < 1e-12 && std::fabs(d3[10] - 27.0 / 216) < 1e-12);

    double kp = knight_probability(3, 2, 0, 0);
    std::cout << "Ma tren ban 3x3 tu goc, sau 2 buoc con tren ban voi xac suat " << kp << '\n';
    assert(std::fabs(kp - 0.0625) < 1e-12);
    assert(std::fabs(knight_probability(8, 0, 3, 3) - 1.0) < 1e-12);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
