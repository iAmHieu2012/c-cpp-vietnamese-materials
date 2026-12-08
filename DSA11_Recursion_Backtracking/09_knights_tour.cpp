/**
 * @file 09_knights_tour.cpp
 * @brief Thuật toán 11.9 - Hành trình quân Mã (Knight's Tour) bằng quay lui + heuristic Warnsdorff.
 *
 * Đề bài    : Quân Mã đi qua MỌI ô của bàn N x N, mỗi ô đúng một lần.
 * Ý tưởng   : Quay lui thuần túy rất chậm (cây tìm kiếm có tới 8^64 nhánh trên bàn 8 x 8).
 *             Heuristic Warnsdorff (1823): luôn nhảy tới ô có ÍT nước đi tiếp theo nhất (ô "khó" làm trước,
 *             tránh bị bỏ lại thành ngõ cụt về sau). Hầu như không cần quay lui; vẫn giữ quay lui để bảo đảm đúng.
 *             Đây là cùng ý tưởng MRV của bài Sudoku (11.8).
 * Độ phức tạp: Gần tuyến tính O(N^2) nhờ heuristic (trường hợp xấu vẫn là hàm mũ)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 09_knights_tour.cpp -o knights_tour
 */

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

class KnightsTour {
public:
    explicit KnightsTour(int n) : n_(n), board_(n, std::vector<int>(n, 0)) {}
    bool solve(int r, int c) {
        board_[r][c] = 1;
        return go(r, c, 1);
    }
    const std::vector<std::vector<int>> &board() const { return board_; }
    long long backtracks = 0;

private:
    static constexpr int dr[8] = {2, 1, -1, -2, -2, -1, 1, 2}, dc[8] = {1, 2, 2, 1, -1, -2, -2, -1};
    bool free_cell(int r, int c) const { return r >= 0 && r < n_ && c >= 0 && c < n_ && board_[r][c] == 0; }
    int degree(int r, int c) const {
        int d = 0;
        for (int k = 0; k < 8; ++k) d += free_cell(r + dr[k], c + dc[k]);
        return d;
    }
    bool go(int r, int c, int step) {
        if (step == n_ * n_) return true;
        std::vector<std::pair<int, int>> next; // (bậc, hướng)
        for (int k = 0; k < 8; ++k)
            if (free_cell(r + dr[k], c + dc[k])) next.push_back({degree(r + dr[k], c + dc[k]), k});
        std::sort(next.begin(), next.end()); // Warnsdorff: ô ít lối ra nhất trước
        for (auto [deg, k] : next) {
            int nr = r + dr[k], nc = c + dc[k];
            board_[nr][nc] = step + 1;
            if (go(nr, nc, step + 1)) return true;
            board_[nr][nc] = 0;
            ++backtracks;
        }
        return false;
    }
    int n_;
    std::vector<std::vector<int>> board_;
};

static bool verify(const std::vector<std::vector<int>> &b) {
    int n = static_cast<int>(b.size());
    std::vector<std::pair<int, int>> where(n * n + 1);
    for (int r = 0; r < n; ++r) for (int c = 0; c < n; ++c) where[b[r][c]] = {r, c};
    for (int s = 1; s < n * n; ++s) {
        int ddr = std::abs(where[s].first - where[s + 1].first), ddc = std::abs(where[s].second - where[s + 1].second);
        if (!((ddr == 1 && ddc == 2) || (ddr == 2 && ddc == 1))) return false;
    }
    return true;
}

int main() {
    KnightsTour t(8);
    assert(t.solve(0, 0) && verify(t.board()));
    std::cout << "Hanh trinh quan Ma 8x8 tu a1 (quay lui " << t.backtracks << " lan):\n";
    for (auto &row : t.board()) {
        std::cout << "  ";
        for (int x : row) std::cout << std::setw(3) << x;
        std::cout << '\n';
    }
    for (int n : {5, 6, 7, 20, 30}) {
        KnightsTour k(n);
        assert(k.solve(0, 0) && verify(k.board()));
    }
    assert(!KnightsTour(4).solve(0, 0)); // Bàn 4x4 không có hành trình
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
