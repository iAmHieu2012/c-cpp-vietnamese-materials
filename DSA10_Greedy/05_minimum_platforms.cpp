/**
 * @file 05_minimum_platforms.cpp
 * @brief Thuật toán 10.5 - Số sân ga / phòng họp tối thiểu (Meeting Rooms II): quét sự kiện và Min-Heap.
 *
 * Đề bài    : Các chuyến tàu đến lúc arr[i], rời lúc dep[i]. Cần ít nhất bao nhiêu sân ga để không tàu nào phải chờ?
 *             (Tương đương: số phòng họp tối thiểu, số máy chủ tối thiểu chạy song song.)
 * Ý tưởng   : Đáp án = số khoảng CHỒNG NHAU nhiều nhất tại một thời điểm.
 *             - Quét: sắp riêng mảng giờ đến và giờ đi, hai con trỏ; gặp "đến" thì +1, gặp "đi" thì -1.
 *               Cùng thời điểm thì xử lý "đi" trước nếu khoảng là [arr, dep) (tàu đi thì sân trống ngay).
 *             - Heap: sắp theo giờ đến, Min-Heap giữ giờ rời của các sân đang bận; sân rời sớm nhất trống thì dùng lại.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_minimum_platforms.cpp -o minimum_platforms
 */

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

int min_platforms(std::vector<int> arr, std::vector<int> dep) { // Khoảng [arr, dep)
    std::sort(arr.begin(), arr.end());
    std::sort(dep.begin(), dep.end());
    int cur = 0, best = 0;
    size_t i = 0, j = 0;
    while (i < arr.size()) {
        if (arr[i] < dep[j]) { ++cur; ++i; best = std::max(best, cur); }
        else { --cur; ++j; }
    }
    return best;
}

int min_rooms_heap(std::vector<std::pair<int, int>> meetings) {
    std::sort(meetings.begin(), meetings.end());
    std::priority_queue<int, std::vector<int>, std::greater<int>> ends;
    for (auto [s, e] : meetings) {
        if (!ends.empty() && ends.top() <= s) ends.pop(); // Tái sử dụng phòng vừa trống
        ends.push(e);
    }
    return static_cast<int>(ends.size());
}

int main() {
    std::vector<int> arr = {900, 940, 950, 1100, 1500, 1800}, dep = {910, 1200, 1120, 1130, 1900, 2000};
    std::cout << "So san ga toi thieu = " << min_platforms(arr, dep) << '\n';
    assert(min_platforms(arr, dep) == 3);

    std::mt19937 rng(405);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 15);
        std::vector<int> a(n), d(n);
        std::vector<std::pair<int, int>> m(n);
        for (int i = 0; i < n; ++i) { a[i] = static_cast<int>(rng() % 30); d[i] = a[i] + 1 + static_cast<int>(rng() % 8); m[i] = {a[i], d[i]}; }
        int best = 0;
        for (int time = 0; time < 40; ++time) {
            int c = 0;
            for (int i = 0; i < n; ++i) c += a[i] <= time && time < d[i];
            best = std::max(best, c);
        }
        assert(min_platforms(a, d) == best && min_rooms_heap(m) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
