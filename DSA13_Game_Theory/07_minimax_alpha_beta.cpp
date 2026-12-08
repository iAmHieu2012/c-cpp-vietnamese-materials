/**
 * @file 07_minimax_alpha_beta.cpp
 * @brief Thuật toán 13.7 - Minimax và cắt tỉa Alpha-Beta: AI cờ ca-rô 3x3 (Tic-Tac-Toe) không bao giờ thua.
 *
 * Đề bài    : Cho bàn cờ 3x3, tìm nước đi tốt nhất cho người đến lượt; chứng minh cờ ca-rô 3x3 luôn HÒA nếu chơi tối ưu.
 * Ý tưởng   : Minimax: người X tối đa hóa điểm, người O tối thiểu hóa; điểm lá: X thắng +1, O thắng -1, hòa 0.
 *             Ưu tiên thắng NHANH: điểm = (10 - độ sâu) thay vì 1, để AI không "đùa" khi đã chắc thắng.
 *             Alpha-Beta: alpha = điểm tốt nhất X đã chắc chắn có, beta = của O. Khi alpha >= beta, nhánh còn lại
 *             không thể ảnh hưởng kết quả -> bỏ qua. Cùng kết quả nhưng thăm ít nút hơn rất nhiều.
 *             Đây là lõi của mọi engine cờ cổ điển (cờ vua, cờ tướng) trước kỷ nguyên mạng nơ-ron.
 * Độ phức tạp: Minimax O(b^d); Alpha-Beta tốt nhất O(b^(d/2))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 07_minimax_alpha_beta.cpp -o minimax
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <string>

using Board = std::array<char, 9>; // 'X', 'O', '.'

static char winner(const Board &b) {
    static const int lines[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    for (auto &l : lines)
        if (b[l[0]] != '.' && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]]) return b[l[0]];
    return 0;
}

static long long nodes = 0;

int minimax(Board &b, bool x_turn, int depth, int alpha, int beta, bool prune) {
    ++nodes;
    char w = winner(b);
    if (w == 'X') return 10 - depth;
    if (w == 'O') return depth - 10;
    if (std::count(b.begin(), b.end(), '.') == 0) return 0;
    int best = x_turn ? INT_MIN : INT_MAX;
    for (int i = 0; i < 9; ++i) {
        if (b[i] != '.') continue;
        b[i] = x_turn ? 'X' : 'O';
        int v = minimax(b, !x_turn, depth + 1, alpha, beta, prune);
        b[i] = '.';
        if (x_turn) { best = std::max(best, v); alpha = std::max(alpha, v); }
        else { best = std::min(best, v); beta = std::min(beta, v); }
        if (prune && alpha >= beta) break; // Cắt tỉa
    }
    return best;
}

int best_move(Board b, bool x_turn) {
    int best = -1, best_val = x_turn ? INT_MIN : INT_MAX;
    for (int i = 0; i < 9; ++i) {
        if (b[i] != '.') continue;
        b[i] = x_turn ? 'X' : 'O';
        int v = minimax(b, !x_turn, 1, INT_MIN, INT_MAX, true);
        b[i] = '.';
        if (x_turn ? v > best_val : v < best_val) { best_val = v; best = i; }
    }
    return best;
}

static Board parse(const std::string &s) {
    Board b;
    std::copy(s.begin(), s.end(), b.begin());
    return b;
}

int main() {
    Board empty = parse(".........");
    nodes = 0;
    int v1 = minimax(empty, true, 0, INT_MIN, INT_MAX, false);
    long long full = nodes;
    nodes = 0;
    int v2 = minimax(empty, true, 0, INT_MIN, INT_MAX, true);
    std::cout << "Gia tri ban co trong = " << v2 << " (hoa). Minimax tham " << full << " nut, Alpha-Beta tham " << nodes << " nut\n";
    assert(v1 == 0 && v2 == 0 && nodes < full && full == 549946);

    // X đi, có thể thắng ngay ở ô 2: X X . / O O . / . . .
    assert(best_move(parse("XX.OO...."), true) == 2);
    // O phải chặn ô 2
    assert(best_move(parse("XX..O...."), false) == 2);

    // AI chơi với chính nó luôn hòa
    Board b = empty;
    bool x = true;
    while (!winner(b) && std::count(b.begin(), b.end(), '.') > 0) {
        b[best_move(b, x)] = x ? 'X' : 'O';
        x = !x;
    }
    assert(!winner(b));
    std::cout << "AI dau voi chinh no: hoa\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
