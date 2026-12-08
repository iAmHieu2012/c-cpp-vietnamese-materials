/**
 * @file 04_sprague_grundy.cpp
 * @brief Thuật toán 13.4 - Định lý Sprague-Grundy: tổng của nhiều trò chơi độc lập = XOR các số Grundy.
 *
 * Đề bài    : Nhiều đống sỏi, mỗi lượt chọn một đống và bốc một số viên THUỘC TẬP S (ví dụ {1, 3, 4}),
 *             hoặc chia một đống thành hai đống khác rỗng không bằng nhau (trò Grundy's game).
 *             Người không đi được thì thua. Ai thắng?
 * Ý tưởng   : Mọi trò chơi công bằng (impartial, hai người có cùng tập nước đi) tương đương một đống Nim kích thước g,
 *             với g = mex{ g(trạng thái kế tiếp) } (mex = số tự nhiên nhỏ nhất KHÔNG có trong tập).
 *             Trạng thái có nhiều thành phần độc lập: g = XOR các g thành phần (giống Nim).
 *             Người đi trước thắng <=> g != 0.
 *             Grundy's game: chia đống n thành (a, n - a) với a != n - a -> trạng thái kế có g = g(a) ^ g(n - a).
 * Độ phức tạp: O(N * |nước đi|) để tính bảng Grundy
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_sprague_grundy.cpp -o sprague_grundy
 */

#include <cassert>
#include <iostream>
#include <map>
#include <set>
#include <vector>

static int mex(const std::set<int> &s) {
    int m = 0;
    while (s.count(m)) ++m;
    return m;
}

std::vector<int> grundy_subtraction(int n, const std::vector<int> &moves) {
    std::vector<int> g(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        std::set<int> next;
        for (int s : moves) if (s <= i) next.insert(g[i - s]);
        g[i] = mex(next);
    }
    return g;
}

std::vector<int> grundy_split_game(int n) { // Grundy's game: chia đống thành hai đống khác nhau
    std::vector<int> g(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        std::set<int> next;
        for (int a = 1; 2 * a < i; ++a) next.insert(g[a] ^ g[i - a]);
        g[i] = mex(next);
    }
    return g;
}

// Vét cạn tổng nhiều đống với trò bốc theo tập S
static bool brute(std::vector<int> piles, const std::vector<int> &moves, std::map<std::vector<int>, bool> &memo) {
    auto it = memo.find(piles);
    if (it != memo.end()) return it->second;
    bool win = false;
    for (size_t i = 0; i < piles.size() && !win; ++i)
        for (int s : moves)
            if (s <= piles[i]) {
                piles[i] -= s;
                win = !brute(piles, moves, memo);
                piles[i] += s;
                if (win) break;
            }
    return memo[piles] = win;
}

int main() {
    std::vector<int> moves = {1, 3, 4};
    auto g = grundy_subtraction(30, moves);
    std::cout << "Grundy voi tap {1,3,4}:";
    for (int i = 0; i <= 14; ++i) std::cout << ' ' << g[i];
    std::cout << '\n';

    std::map<std::vector<int>, bool> memo;
    for (int a = 0; a <= 8; ++a)
        for (int b = 0; b <= 8; ++b)
            for (int c = 0; c <= 8; ++c)
                assert(((g[a] ^ g[b] ^ g[c]) != 0) == brute({a, b, c}, moves, memo));

    auto sg = grundy_split_game(20);
    std::cout << "Grundy's game:";
    for (int i = 1; i <= 12; ++i) std::cout << ' ' << sg[i];
    std::cout << '\n';
    assert(sg[1] == 0 && sg[2] == 0 && sg[3] == 1 && sg[4] == 0 && sg[5] == 2 && sg[6] == 1 && sg[7] == 0); // OEIS A002188
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
