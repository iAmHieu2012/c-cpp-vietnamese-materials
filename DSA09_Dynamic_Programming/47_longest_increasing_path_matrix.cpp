/**
 * @file 47_longest_increasing_path_matrix.cpp
 * @brief Thuật toán 9.47 - Đường đi tăng dài nhất trong ma trận (DFS có nhớ = DP trên DAG ẩn).
 *
 * Đề bài    : Từ một ô bất kỳ, đi 4 hướng sang ô có giá trị LỚN HƠN NGHIÊM NGẶT. Đường đi dài nhất (số ô)?
 * Ý tưởng   : Quan hệ "đi tới ô lớn hơn" không bao giờ tạo chu trình -> lưới là một DAG ẩn.
 *             best[r][c] = 1 + max(best[ô kề lớn hơn]). Tính bằng DFS + memo: mỗi ô tính đúng một lần.
 *             Không cần mảng visited vì không có chu trình. (Cách khác: sắp ô theo giá trị giảm dần rồi DP.)
 *             Bản dưới đây dùng cách sắp xếp để tránh đệ quy sâu (lưới 1000 x 1000 tăng dần là đường dài 10^6).
 * Độ phức tạp: O(R * C * log(R * C)) (O(R * C) với DFS memo)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 47_longest_increasing_path_matrix.cpp -o longest_increasing_path
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

int longest_increasing_path(const std::vector<std::vector<int>> &m) {
    const int R = static_cast<int>(m.size()), C = static_cast<int>(m[0].size());
    std::vector<int> cells(R * C);
    std::iota(cells.begin(), cells.end(), 0);
    std::sort(cells.begin(), cells.end(), [&](int a, int b) { return m[a / C][a % C] > m[b / C][b % C]; }); // Lớn trước
    std::vector<int> best(R * C, 1);
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    int answer = 0;
    for (int id : cells) {
        int r = id / C, c = id % C;
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && m[nr][nc] > m[r][c])
                best[id] = std::max(best[id], best[nr * C + nc] + 1); // Ô lớn hơn đã được tính trước
        }
        answer = std::max(answer, best[id]);
    }
    return answer;
}

static int dfs(const std::vector<std::vector<int>> &m, int r, int c) { // Vét cạn không nhớ
    int best = 1;
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr >= 0 && nr < static_cast<int>(m.size()) && nc >= 0 && nc < static_cast<int>(m[0].size()) && m[nr][nc] > m[r][c])
            best = std::max(best, 1 + dfs(m, nr, nc));
    }
    return best;
}

int main() {
    std::vector<std::vector<int>> m = {{9, 9, 4}, {6, 6, 8}, {2, 1, 1}};
    std::cout << "Duong tang dai nhat = " << longest_increasing_path(m) << " (1 -> 2 -> 6 -> 9)\n";
    assert(longest_increasing_path(m) == 4 && longest_increasing_path({{3, 4, 5}, {3, 2, 6}, {2, 2, 1}}) == 4);

    std::mt19937 rng(347);
    for (int t = 0; t < 200; ++t) {
        int R = 1 + static_cast<int>(rng() % 5), C = 1 + static_cast<int>(rng() % 5);
        std::vector<std::vector<int>> g(R, std::vector<int>(C));
        for (auto &row : g) for (int &x : row) x = static_cast<int>(rng() % 10);
        int brute = 0;
        for (int r = 0; r < R; ++r) for (int c = 0; c < C; ++c) brute = std::max(brute, dfs(g, r, c));
        assert(longest_increasing_path(g) == brute);
    }
    std::vector<std::vector<int>> snake(1000, std::vector<int>(1000));
    for (int r = 0; r < 1000; ++r)
        for (int c = 0; c < 1000; ++c) snake[r][c] = r * 1000 + (r % 2 ? 999 - c : c); // Đường rắn tăng dần
    assert(longest_increasing_path(snake) == 1000000); // Không tràn stack
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
