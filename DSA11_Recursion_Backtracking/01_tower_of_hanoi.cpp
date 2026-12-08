/**
 * @file 01_tower_of_hanoi.cpp
 * @brief Thuật toán 11.1 - Tháp Hà Nội: lời giải đệ quy, số bước 2^n - 1, và kiểm chứng bằng mô phỏng ba cọc.
 *
 * Đề bài    : Chuyển n đĩa từ cọc A sang cọc C (dùng B trung gian), mỗi lần một đĩa, không đặt đĩa lớn lên đĩa nhỏ.
 * Ý tưởng   : Tư duy đệ quy: muốn chuyển đĩa lớn nhất (n) sang C thì n - 1 đĩa phía trên phải nằm ở B.
 *             hanoi(n, A, C, B) = hanoi(n-1, A, B, C) + chuyển đĩa n từ A sang C + hanoi(n-1, B, C, A).
 *             Số bước T(n) = 2 T(n-1) + 1 = 2^n - 1 (tối ưu). 64 đĩa cần ~585 tỷ năm với 1 bước/giây.
 * Độ phức tạp: O(2^n) thời gian | O(n) stack
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_tower_of_hanoi.cpp -o tower_of_hanoi
 */

#include <array>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

void hanoi(int n, int from, int to, int via, std::vector<std::pair<int, int>> &moves) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to, moves);
    moves.push_back({from, to});
    hanoi(n - 1, via, to, from, moves);
}

// Mô phỏng ba cọc để kiểm tra mọi bước đều hợp lệ
static bool simulate(int n, const std::vector<std::pair<int, int>> &moves) {
    std::array<std::vector<int>, 3> peg;
    for (int d = n; d >= 1; --d) peg[0].push_back(d);
    for (auto [f, t] : moves) {
        if (peg[f].empty()) return false;
        int disk = peg[f].back();
        if (!peg[t].empty() && peg[t].back() < disk) return false; // Đĩa lớn đặt lên đĩa nhỏ
        peg[f].pop_back();
        peg[t].push_back(disk);
    }
    return static_cast<int>(peg[2].size()) == n;
}

int main() {
    std::vector<std::pair<int, int>> moves;
    hanoi(3, 0, 2, 1, moves);
    const char name[] = {'A', 'B', 'C'};
    std::cout << "3 dia (" << moves.size() << " buoc):";
    for (auto [f, t] : moves) std::cout << ' ' << name[f] << "->" << name[t];
    std::cout << '\n';
    for (int n = 0; n <= 18; ++n) {
        moves.clear();
        hanoi(n, 0, 2, 1, moves);
        assert(moves.size() == (1u << n) - 1 && simulate(n, moves));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
