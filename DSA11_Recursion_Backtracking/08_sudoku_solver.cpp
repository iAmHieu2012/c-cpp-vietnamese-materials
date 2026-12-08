/**
 * @file 08_sudoku_solver.cpp
 * @brief Thuật toán 11.8 - Giải Sudoku bằng quay lui + bitmask + heuristic "ô ít lựa chọn nhất trước" (MRV).
 *
 * Đề bài    : Điền lưới 9 x 9 (0 = ô trống) sao cho mỗi hàng, cột, khối 3 x 3 chứa đủ 1..9.
 * Ý tưởng   : row[r], col[c], box[b] là bitmask các số đã dùng -> các số còn điền được ở ô (r, c) là
 *             ~(row[r] | col[c] | box[b]) trong 9 bit thấp.
 *             MRV (Minimum Remaining Values): luôn chọn ô TRỐNG có ít ứng viên nhất để điền tiếp.
 *             Ô chỉ còn 1 ứng viên coi như bị "ép"; ô 0 ứng viên -> quay lui ngay. Giảm cây tìm kiếm cực mạnh.
 * Độ phức tạp: Hàm mũ trong trường hợp xấu; đề khó thực tế giải trong vài mili giây
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 08_sudoku_solver.cpp -o sudoku_solver
 */

#include <array>
#include <cassert>
#include <iostream>
#include <string>

class Sudoku {
public:
    explicit Sudoku(const std::string &puzzle) { // 81 ký tự, '0' hoặc '.' là ô trống
        for (int i = 0; i < 81; ++i) {
            int v = (puzzle[i] == '.') ? 0 : puzzle[i] - '0';
            g_[i / 9][i % 9] = v;
            if (!v) continue;
            if (!(candidates(i / 9, i % 9) >> (v - 1) & 1)) bad_ = true; // Đề cho sẵn đã mâu thuẫn
            place(i / 9, i % 9, v);
        }
    }
    bool solve() {
        if (bad_) return false;
        int best_r = -1, best_c = -1, best_cnt = 10;
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) {
                if (g_[r][c]) continue;
                int cnt = __builtin_popcount(candidates(r, c));
                if (cnt < best_cnt) { best_cnt = cnt; best_r = r; best_c = c; }
            }
        if (best_r == -1) return true; // Hết ô trống
        for (unsigned m = candidates(best_r, best_c); m; m &= m - 1) {
            int v = __builtin_ctz(m) + 1;
            place(best_r, best_c, v);
            g_[best_r][best_c] = v;
            ++steps;
            if (solve()) return true;
            g_[best_r][best_c] = 0;
            remove(best_r, best_c, v);
        }
        return false;
    }
    bool valid() const {
        for (int i = 0; i < 9; ++i) {
            unsigned rm = 0, cm = 0, bm = 0;
            for (int j = 0; j < 9; ++j) {
                rm |= 1u << g_[i][j];
                cm |= 1u << g_[j][i];
                bm |= 1u << g_[3 * (i / 3) + j / 3][3 * (i % 3) + j % 3];
            }
            if (rm != 0x3FE || cm != 0x3FE || bm != 0x3FE) return false; // Đủ bit 1..9
        }
        return true;
    }
    void print() const {
        for (int r = 0; r < 9; ++r) {
            std::cout << "  ";
            for (int c = 0; c < 9; ++c) std::cout << g_[r][c] << (c % 3 == 2 && c < 8 ? " | " : " ");
            std::cout << '\n';
            if (r % 3 == 2 && r < 8) std::cout << "  ------+-------+------\n";
        }
    }
    long long steps = 0;

private:
    static int box(int r, int c) { return (r / 3) * 3 + c / 3; }
    unsigned candidates(int r, int c) const { return ~(row_[r] | col_[c] | box_[box(r, c)]) & 0x1FF; }
    void place(int r, int c, int v) { unsigned b = 1u << (v - 1); row_[r] |= b; col_[c] |= b; box_[box(r, c)] |= b; }
    void remove(int r, int c, int v) { unsigned b = ~(1u << (v - 1)); row_[r] &= b; col_[c] &= b; box_[box(r, c)] &= b; }
    std::array<std::array<int, 9>, 9> g_{};
    std::array<unsigned, 9> row_{}, col_{}, box_{};
    bool bad_ = false;
};

int main() {
    // "Sudoku khó nhất thế giới" của Arto Inkala (2012)
    Sudoku s("800000000003600000070090000050007000000045700000100030001000850009000010000000000"
             );
    assert(s.solve() && s.valid());
    std::cout << "Loi giai (thu " << s.steps << " lan dien so):\n";
    s.print();
    Sudoku easy("53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79");
    assert(easy.solve() && easy.valid());
    Sudoku impossible("11..............................................................................."); // Hai số 1 cùng hàng
    assert(!impossible.solve());
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
