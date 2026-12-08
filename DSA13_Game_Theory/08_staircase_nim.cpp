/**
 * @file 08_staircase_nim.cpp
 * @brief Thuật toán 13.8 - Staircase Nim (Nim cầu thang) và bài toán đồng xu trên dải (Poker Nim / chuyển về Nim).
 *
 * Đề bài    : Cầu thang các bậc 0, 1, ..., n-1; bậc i có a[i] đồng xu. Mỗi lượt chọn bậc i >= 1 và chuyển ít nhất 1 đồng
 *             xuống bậc i - 1. Không đi được (mọi đồng ở bậc 0) thì thua.
 * Ý tưởng   : Chỉ các bậc LẺ quan trọng: người đi trước thắng <=> XOR của a[1], a[3], a[5], ... != 0.
 *             - Chuyển xu từ bậc lẻ xuống bậc chẵn = bốc sỏi trong Nim trên các bậc lẻ.
 *             - Nếu đối thủ chuyển xu từ bậc chẵn xuống bậc lẻ (thêm sỏi), ta chuyển ĐÚNG số xu đó từ bậc lẻ xuống
 *               bậc chẵn tiếp theo -> trả trạng thái các bậc lẻ về như cũ. Bậc 0 là bậc chẵn nên xu "biến mất".
 *             Ứng dụng: nhiều trò chơi đồng xu trên dải (đẩy xu sang trái) quy về Staircase Nim theo khoảng cách giữa các xu.
 * Độ phức tạp: O(n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_staircase_nim.cpp -o staircase_nim
 */

#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <vector>

bool staircase_first_wins(const std::vector<int> &a) {
    int x = 0;
    for (size_t i = 1; i < a.size(); i += 2) x ^= a[i];
    return x != 0;
}

static bool brute(std::vector<int> a, std::map<std::vector<int>, bool> &memo) {
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    bool win = false;
    for (size_t i = 1; i < a.size() && !win; ++i)
        for (int k = 1; k <= a[i] && !win; ++k) {
            a[i] -= k;
            a[i - 1] += k;
            win = !brute(a, memo);
            a[i] += k;
            a[i - 1] -= k;
        }
    return memo[a] = win;
}

int main() {
    std::vector<int> a = {0, 3, 1, 2}; // bậc lẻ: 3 ^ 2 = 1 != 0
    std::cout << "Cau thang {0, 3, 1, 2}: nguoi di truoc " << (staircase_first_wins(a) ? "THANG" : "THUA") << '\n';
    assert(staircase_first_wins(a) && !staircase_first_wins({5, 2, 7, 2}));

    std::mt19937 rng(1308);
    std::map<std::vector<int>, bool> memo;
    for (int t = 0; t < 400; ++t) {
        std::vector<int> v(1 + rng() % 4);
        for (int &x : v) x = static_cast<int>(rng() % 4);
        assert(staircase_first_wins(v) == brute(v, memo));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
