/**
 * @file 02_bash_game.cpp
 * @brief Thuật toán 13.2 - Trò chơi Bash (bốc tối đa K viên) và trò chơi với TẬP nước đi tùy ý: tính trạng thái thắng/thua.
 *
 * Đề bài    : (a) Một đống N viên, mỗi lượt bốc 1..K viên, ai bốc viên CUỐI thì thắng.
 *             (b) Tổng quát: mỗi lượt chỉ được bốc một số viên thuộc tập S (ví dụ S = {1, 3, 4}).
 * Ý tưởng   : Trạng thái THUA (P-position): mọi nước đi đều dẫn tới trạng thái THẮNG của đối thủ.
 *             Trạng thái THẮNG (N-position): có ít nhất một nước đi tới trạng thái THUA.
 *             (a) Thua <=> N chia hết cho K + 1 (luôn bốc sao cho tổng hai lượt = K + 1).
 *             (b) win[n] = OR over s in S, s <= n của !win[n - s]. Dãy win có tính TUẦN HOÀN -> phát hiện chu kỳ
 *                 rồi trả lời cho N tới 10^18.
 * Độ phức tạp: (a) O(1) | (b) O(N * |S|), hoặc O(chu kỳ) + O(1) mỗi truy vấn
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_bash_game.cpp -o bash_game
 */

#include <cassert>
#include <iostream>
#include <vector>

bool bash_first_wins(long long n, long long k) { return n % (k + 1) != 0; }

std::vector<bool> win_table(int n, const std::vector<int> &moves) {
    std::vector<bool> win(n + 1, false);
    for (int i = 1; i <= n; ++i)
        for (int s : moves)
            if (s <= i && !win[i - s]) { win[i] = true; break; }
    return win;
}

// Tìm chu kỳ của dãy win (sau một đoạn đầu), trả lời cho n rất lớn
bool subtraction_game_wins(long long n, const std::vector<int> &moves) {
    const int LIMIT = 2000;
    auto w = win_table(LIMIT, moves);
    for (int period = 1; period <= LIMIT / 4; ++period) { // Kiểm tra chu kỳ trên nửa sau của bảng
        bool ok = true;
        for (int i = LIMIT / 2; i + period <= LIMIT && ok; ++i) ok = w[i] == w[i + period];
        if (!ok) continue;
        if (n <= LIMIT) return w[n];
        long long start = LIMIT / 2;
        return w[start + (n - start) % period];
    }
    return n <= LIMIT ? w[n] : false;
}

int main() {
    std::cout << "Bash N = 21, K = 3: nguoi di truoc " << (bash_first_wins(21, 3) ? "thang" : "thua") << '\n';
    auto w = win_table(200, {1, 2, 3});
    for (int n = 0; n <= 200; ++n) assert(w[n] == bash_first_wins(n, 3));

    std::vector<int> s = {1, 3, 4}; // Chu kỳ 7: thua tại n % 7 == 0 hoặc 2
    auto t = win_table(100, s);
    std::cout << "Tap nuoc di {1,3,4}, cac trang thai THUA dau tien:";
    for (int n = 0; n <= 20; ++n) if (!t[n]) std::cout << ' ' << n;
    std::cout << '\n';
    for (int n = 0; n <= 100; ++n) assert(t[n] == !(n % 7 == 0 || n % 7 == 2));
    assert(subtraction_game_wins(1000000000000000000LL, s) == !((1000000000000000000LL % 7 == 0) || (1000000000000000000LL % 7 == 2)));
    auto big = win_table(2000, {2, 5, 7});
    for (long long n = 1000; n <= 2000; ++n) assert(subtraction_game_wins(n, {2, 5, 7}) == big[n]);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
