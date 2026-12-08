/**
 * @file 08_non_overlapping_intervals.cpp
 * @brief Thuật toán 10.8 - Xóa ít khoảng nhất để không còn chồng nhau, và số mũi tên ít nhất bắn nổ mọi bóng bay.
 *
 * Đề bài    : (a) Non-overlapping Intervals: xóa ít nhất bao nhiêu khoảng [s, e) để phần còn lại không chồng nhau?
 *             (b) Minimum Arrows: bóng bay chiếm đoạn [s, e] (ĐÓNG) trên trục x. Mũi tên bắn thẳng đứng tại x
 *                 làm nổ mọi bóng chứa x. Cần ít nhất bao nhiêu mũi tên?
 * Ý tưởng   : Cả hai là Activity Selection (bài 10.1) đội lốt:
 *             (a) đáp án = N - (số khoảng không chồng nhau nhiều nhất).
 *             (b) sắp theo điểm cuối; bắn tại điểm cuối của bóng đầu tiên chưa nổ -> nổ mọi bóng bắt đầu <= điểm đó.
 *             Chú ý (b) là đoạn ĐÓNG: hai bóng chạm nhau tại một điểm vẫn chung được một mũi tên.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_non_overlapping_intervals.cpp -o non_overlapping_intervals
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

using Seg = std::pair<int, int>;

int erase_overlap(std::vector<Seg> v) { // khoảng nửa mở [s, e)
    std::sort(v.begin(), v.end(), [](const Seg &a, const Seg &b) { return a.second < b.second; });
    int kept = 0;
    long long end = LLONG_MIN;
    for (auto &[s, e] : v) if (s >= end) { ++kept; end = e; }
    return static_cast<int>(v.size()) - kept;
}

int min_arrows(std::vector<Seg> v) { // đoạn đóng [s, e]
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end(), [](const Seg &a, const Seg &b) { return a.second < b.second; });
    int arrows = 1;
    int x = v[0].second;
    for (auto &[s, e] : v) if (s > x) { ++arrows; x = e; }
    return arrows;
}

int main() {
    std::cout << "Xoa it nhat " << erase_overlap({{1, 2}, {2, 3}, {3, 4}, {1, 3}}) << " khoang; can "
              << min_arrows({{10, 16}, {2, 8}, {1, 6}, {7, 12}}) << " mui ten\n";
    assert(erase_overlap({{1, 2}, {2, 3}, {3, 4}, {1, 3}}) == 1 && erase_overlap({{1, 2}, {1, 2}, {1, 2}}) == 2);
    assert(min_arrows({{10, 16}, {2, 8}, {1, 6}, {7, 12}}) == 2 && min_arrows({{1, 2}, {2, 3}, {3, 4}, {4, 5}}) == 2);
    assert(min_arrows({{INT_MIN, INT_MAX}}) == 1); // Không tràn số khi tọa độ ở biên

    std::mt19937 rng(408);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 10);
        std::vector<Seg> v(n);
        for (auto &[s, e] : v) { s = static_cast<int>(rng() % 15); e = s + static_cast<int>(rng() % 5); }
        // (b) vét cạn: số mũi tên ít nhất = chọn tập điểm nguyên nhỏ nhất phủ mọi đoạn
        int best = n;
        for (int mask = 0; mask < (1 << 20); mask += 1) {
            if (__builtin_popcount(mask) >= best) continue;
            bool ok = true;
            for (auto &[s, e] : v) {
                bool hit = false;
                for (int x = s; x <= e && !hit; ++x) hit = mask >> x & 1;
                if (!hit) { ok = false; break; }
            }
            if (ok) best = __builtin_popcount(mask);
        }
        assert(min_arrows(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
