/**
 * @file 14_interval_covering.cpp
 * @brief Thuật toán 10.14 - Phủ đoạn [0, T] bằng ít khoảng nhất (Video Stitching / tưới vườn bằng ít vòi nhất).
 *
 * Đề bài    : Cho các đoạn [s, e]. Chọn ít đoạn nhất để phủ kín [0, T]; không phủ được thì -1.
 *             Biến thể: vòi tưới thứ i ở vị trí i phủ [i - r[i], i + r[i]] (Minimum Taps to Open to Water a Garden).
 * Ý tưởng   : Tham lam: đã phủ được tới "reach". Trong mọi đoạn bắt đầu <= reach, chọn đoạn kết thúc XA NHẤT.
 *             Lặp cho tới khi reach >= T. Nếu không đoạn nào kéo dài được reach -> không thể.
 *             Tiền xử lý best_end[x] = xa nhất có thể tới từ các đoạn bắt đầu tại x -> giống Jump Game II (bài 9.32).
 * Độ phức tạp: O(N + T) (hoặc O(N log N) khi sắp xếp)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_interval_covering.cpp -o interval_covering
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

int min_intervals_to_cover(const std::vector<std::pair<int, int>> &clips, int T) {
    std::vector<int> best_end(T + 1, 0);
    for (auto [s, e] : clips) if (s <= T) best_end[s] = std::max(best_end[s], e);
    int count = 0, reach = 0, next_reach = 0;
    for (int x = 0; x < T; ++x) {
        next_reach = std::max(next_reach, best_end[x]);
        if (x == reach) {            // Phải chọn thêm một đoạn để vượt qua x
            if (next_reach <= x) return -1;
            ++count;
            reach = next_reach;
        }
    }
    return count;
}

int min_taps(int n, const std::vector<int> &ranges) {
    std::vector<std::pair<int, int>> clips;
    for (int i = 0; i <= n; ++i) clips.push_back({std::max(0, i - ranges[i]), i + ranges[i]});
    return min_intervals_to_cover(clips, n);
}

int main() {
    std::cout << "Video Stitching T = 10: " << min_intervals_to_cover({{0, 2}, {4, 6}, {8, 10}, {1, 9}, {1, 5}, {5, 9}}, 10)
              << " doan; tuoi vuon dai 5: " << min_taps(5, {3, 4, 1, 1, 0, 0}) << " voi\n";
    assert(min_intervals_to_cover({{0, 2}, {4, 6}, {8, 10}, {1, 9}, {1, 5}, {5, 9}}, 10) == 3);
    assert(min_intervals_to_cover({{0, 1}, {1, 2}}, 5) == -1 && min_taps(5, {3, 4, 1, 1, 0, 0}) == 1);
    assert(min_taps(3, {0, 0, 0, 0}) == -1);

    std::mt19937 rng(414);
    for (int t = 0; t < 300; ++t) {
        int T = 1 + static_cast<int>(rng() % 10), n = static_cast<int>(rng() % 9);
        std::vector<std::pair<int, int>> c(n);
        for (auto &[s, e] : c) { s = static_cast<int>(rng() % 10); e = s + static_cast<int>(rng() % 5); }
        int best = -1;
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::vector<bool> covered(T, false); // ô [x, x+1)
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) for (int x = c[i].first; x < c[i].second && x < T; ++x) covered[x] = true;
            if (std::all_of(covered.begin(), covered.end(), [](bool b) { return b; })) {
                int k = __builtin_popcount(mask);
                if (best == -1 || k < best) best = k;
            }
        }
        assert(min_intervals_to_cover(c, T) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
