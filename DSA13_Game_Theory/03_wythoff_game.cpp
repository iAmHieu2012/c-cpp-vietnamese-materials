/**
 * @file 03_wythoff_game.cpp
 * @brief Thuật toán 13.3 - Trò chơi Wythoff (quân Hậu về góc): trạng thái thua theo tỉ lệ vàng.
 *
 * Đề bài    : Hai đống (a, b). Mỗi lượt: bốc bao nhiêu cũng được từ MỘT đống, hoặc bốc CÙNG SỐ LƯỢNG từ cả hai đống.
 *             Ai bốc viên cuối thắng. Tương đương: quân Hậu trên bàn cờ chỉ đi trái/xuống/chéo, ai đưa về (0, 0) thắng.
 * Ý tưởng   : Các trạng thái THUA (a_k, b_k) với a_k = floor(k * phi), b_k = a_k + k, phi = (1 + sqrt 5) / 2.
 *             Mỗi số tự nhiên xuất hiện đúng một lần trong các a_k, b_k (dãy Beatty bù nhau).
 *             Kiểm tra (a, b) với a <= b: k = b - a, thua <=> a == floor(k * phi).
 *             Dùng phép tính số nguyên chính xác: floor(k * phi) = (k + isqrt(5 k^2)) / 2 để tránh sai số double.
 * Độ phức tạp: O(1) mỗi truy vấn (cách vét cạn bằng DP O(N^3))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_wythoff_game.cpp -o wythoff_game
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

static long long isqrt(long long n) {
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (r * r > n) --r;
    while ((r + 1) * (r + 1) <= n) ++r;
    return r;
}

long long floor_k_phi(long long k) { return (k + isqrt(5 * k * k)) / 2; }

bool wythoff_first_wins(long long a, long long b) {
    if (a > b) std::swap(a, b);
    return a != floor_k_phi(b - a);
}

int main() {
    std::cout << "Cac trang thai THUA dau tien:";
    for (long long k = 0; k < 8; ++k) std::cout << " (" << floor_k_phi(k) << "," << floor_k_phi(k) + k << ")";
    std::cout << '\n';

    const int N = 80;
    std::vector<std::vector<bool>> win(N, std::vector<bool>(N, false));
    for (int a = 0; a < N; ++a)
        for (int b = 0; b < N; ++b) {
            bool w = false;
            for (int t = 1; t <= a && !w; ++t) w = !win[a - t][b];
            for (int t = 1; t <= b && !w; ++t) w = !win[a][b - t];
            for (int t = 1; t <= std::min(a, b) && !w; ++t) w = !win[a - t][b - t];
            win[a][b] = w;
            assert(wythoff_first_wins(a, b) == w);
        }
    assert(!wythoff_first_wins(1, 2) && !wythoff_first_wins(3, 5) && !wythoff_first_wins(4, 7) && wythoff_first_wins(2, 2));
    long long k = 1000000;
    assert(!wythoff_first_wins(floor_k_phi(k), floor_k_phi(k) + k)); // Số lớn vẫn chính xác
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
