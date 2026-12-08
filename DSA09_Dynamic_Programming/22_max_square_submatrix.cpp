/**
 * @file 22_max_square_submatrix.cpp
 * @brief Thuật toán 9.22 - Hình vuông lớn nhất toàn số 1 trong ma trận nhị phân, và đếm mọi hình vuông toàn 1.
 *
 * Đề bài    : (a) Diện tích hình vuông lớn nhất chỉ chứa '1'. (b) Có bao nhiêu hình vuông con toàn '1' (mọi kích thước)?
 * Ý tưởng   : side[r][c] = cạnh hình vuông toàn 1 lớn nhất có góc DƯỚI PHẢI tại (r, c).
 *             side[r][c] = 1 + min(side[r-1][c], side[r][c-1], side[r-1][c-1]) nếu ô là 1.
 *             (Ba hình vuông kề ở trên, bên trái và chéo phải cùng lớn thì mới mở rộng được.)
 *             (b) Ô có side = k là góc dưới phải của đúng k hình vuông (cạnh 1..k) -> đáp án = tổng mọi side.
 * Độ phức tạp: O(R * C)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 22_max_square_submatrix.cpp -o max_square
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

void squares(const std::vector<std::string> &m, int &max_side, long long &count) {
    const size_t R = m.size(), C = m[0].size();
    std::vector<std::vector<int>> side(R + 1, std::vector<int>(C + 1, 0));
    max_side = 0;
    count = 0;
    for (size_t r = 1; r <= R; ++r)
        for (size_t c = 1; c <= C; ++c) {
            if (m[r - 1][c - 1] != '1') continue;
            side[r][c] = 1 + std::min({side[r - 1][c], side[r][c - 1], side[r - 1][c - 1]});
            max_side = std::max(max_side, side[r][c]);
            count += side[r][c];
        }
}

int main() {
    std::vector<std::string> m = {"10100", "10111", "11111", "10010"};
    int s;
    long long cnt;
    squares(m, s, cnt);
    std::cout << "Hinh vuong lon nhat: canh " << s << " (dien tich " << s * s << "), tong so hinh vuong toan 1: " << cnt << '\n';
    assert(s == 2);

    std::mt19937 rng(322);
    for (int t = 0; t < 300; ++t) {
        int R = 1 + static_cast<int>(rng() % 6), C = 1 + static_cast<int>(rng() % 6);
        std::vector<std::string> g(R, std::string(C, '0'));
        for (auto &row : g) for (char &ch : row) ch = (rng() % 4) ? '1' : '0';
        int best = 0;
        long long total = 0;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                for (int k = 1; r + k <= R && c + k <= C; ++k) {
                    bool all = true;
                    for (int i = r; i < r + k; ++i) for (int j = c; j < c + k; ++j) all &= g[i][j] == '1';
                    if (all) { ++total; best = std::max(best, k); }
                }
        squares(g, s, cnt);
        assert(s == best && cnt == total);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
