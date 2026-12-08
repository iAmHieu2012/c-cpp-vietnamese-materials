/**
 * @file 06_stone_game_interval.cpp
 * @brief Thuật toán 13.6 - Stone Game: hai người lần lượt lấy đống ở HAI ĐẦU dãy, chênh lệch điểm tối ưu (DP khoảng minimax).
 *
 * Đề bài    : Dãy a[0..n-1]. Mỗi lượt người chơi lấy a ở đầu TRÁI hoặc đầu PHẢI của phần còn lại và cộng vào điểm của mình.
 *             Cả hai chơi tối ưu. Điểm người đi trước hơn người đi sau bao nhiêu?
 * Ý tưởng   : diff[i][j] = (điểm người sắp đi) - (điểm đối thủ) trên đoạn a[i..j].
 *             Lấy a[i] thì đối thủ đối mặt đoạn [i+1, j] và hơn mình diff[i+1][j] -> chênh lệch của mình là a[i] - diff[i+1][j].
 *             diff[i][j] = max(a[i] - diff[i+1][j], a[j] - diff[i][j-1]).
 *             Ý tưởng "điểm chênh lệch" biến bài toán hai người thành một hàm max duy nhất (dạng negamax).
 *             Nhận xét đẹp: khi n chẵn, người đi trước KHÔNG BAO GIỜ thua (luôn lấy được hết vị trí chẵn hoặc hết vị trí lẻ).
 * Độ phức tạp: O(n^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_stone_game_interval.cpp -o stone_game
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long score_difference(const std::vector<int> &a) {
    const int n = static_cast<int>(a.size());
    if (n == 0) return 0;
    std::vector<std::vector<long long>> diff(n, std::vector<long long>(n, 0));
    for (int i = n - 1; i >= 0; --i) {
        diff[i][i] = a[i];
        for (int j = i + 1; j < n; ++j) diff[i][j] = std::max(a[i] - diff[i + 1][j], a[j] - diff[i][j - 1]);
    }
    return diff[0][n - 1];
}

// Minimax vét cạn (không nhớ): trả về chênh lệch điểm của người sắp đi
static long long brute(const std::vector<int> &a, int i, int j) {
    if (i > j) return 0;
    return std::max(a[i] - brute(a, i + 1, j), a[j] - brute(a, i, j - 1));
}

int main() {
    std::vector<int> a = {5, 3, 4, 5};
    std::cout << "{5, 3, 4, 5}: nguoi di truoc hon " << score_difference(a) << " diem\n";
    assert(score_difference(a) == 1 && score_difference({3, 9, 1, 2}) == 7);

    std::mt19937 rng(1306);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 13);
        for (int &x : v) x = static_cast<int>(rng() % 20);
        long long d = score_difference(v);
        assert(d == brute(v, 0, static_cast<int>(v.size()) - 1));
        if (v.size() % 2 == 0) assert(d >= 0); // Số đống chẵn: người đi trước không thua
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
