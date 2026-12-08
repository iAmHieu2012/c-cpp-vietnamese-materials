/**
 * @file 01_nim_game.cpp
 * @brief Thuật toán 13.1 - Trò chơi Nim: điều kiện thắng bằng XOR (định lý Bouton) và nước đi thắng.
 *
 * Đề bài    : Có N đống sỏi. Hai người lần lượt chọn MỘT đống và bốc ít nhất 1 viên (bao nhiêu cũng được).
 *             Ai không còn nước đi (mọi đống rỗng) thì THUA. Người đi trước thắng hay thua nếu cả hai chơi tối ưu?
 * Ý tưởng   : Định lý Bouton (1901): người đi trước THẮNG <=> a1 ^ a2 ^ ... ^ an != 0.
 *             - Từ trạng thái XOR = 0, mọi nước đi đều làm XOR != 0 (thay đổi một đống thì XOR phải đổi).
 *             - Từ trạng thái XOR = s != 0, luôn có nước đưa XOR về 0: chọn đống a có a ^ s < a, bốc còn a ^ s.
 *             Trạng thái cuối (mọi đống 0) có XOR = 0 là trạng thái thua -> quy nạp.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_nim_game.cpp -o nim_game
 */

#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <random>
#include <utility>
#include <vector>

bool first_player_wins(const std::vector<int> &piles) {
    int x = 0;
    for (int p : piles) x ^= p;
    return x != 0;
}

// Trả về (đống, số viên còn lại sau khi bốc) cho một nước đi thắng, nếu có
std::optional<std::pair<int, int>> winning_move(const std::vector<int> &piles) {
    int s = 0;
    for (int p : piles) s ^= p;
    if (s == 0) return std::nullopt;
    for (int i = 0; i < static_cast<int>(piles.size()); ++i)
        if ((piles[i] ^ s) < piles[i]) return std::make_pair(i, piles[i] ^ s);
    return std::nullopt; // Không xảy ra
}

// Vét cạn trên cây trò chơi (có nhớ)
static bool brute_wins(std::vector<int> piles, std::map<std::vector<int>, bool> &memo) {
    auto it = memo.find(piles);
    if (it != memo.end()) return it->second;
    bool win = false;
    for (size_t i = 0; i < piles.size() && !win; ++i)
        for (int take = 1; take <= piles[i] && !win; ++take) {
            piles[i] -= take;
            if (!brute_wins(piles, memo)) win = true; // Đưa đối thủ vào thế thua
            piles[i] += take;
        }
    return memo[piles] = win;
}

int main() {
    std::vector<int> piles = {3, 4, 5};
    auto mv = winning_move(piles);
    std::cout << "Dong {3, 4, 5}: nguoi di truoc " << (first_player_wins(piles) ? "THANG" : "THUA")
              << ", nuoc di: boc dong " << mv->first << " con " << mv->second << " vien\n";
    assert(first_player_wins(piles) && !first_player_wins({1, 2, 3}));

    std::mt19937 rng(1301);
    std::map<std::vector<int>, bool> memo;
    for (int t = 0; t < 500; ++t) {
        std::vector<int> p(1 + rng() % 3);
        for (int &x : p) x = static_cast<int>(rng() % 6);
        assert(first_player_wins(p) == brute_wins(p, memo));
        auto m = winning_move(p);
        if (m) { // Sau nước đi thắng, XOR phải về 0
            auto q = p;
            q[m->first] = m->second;
            assert(!first_player_wins(q));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
