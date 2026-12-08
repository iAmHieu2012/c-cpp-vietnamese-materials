/**
 * @file 21_merge_intervals.cpp
 * @brief Thuật toán 3.21 - Gộp các khoảng chồng nhau (Merge Intervals) và chèn khoảng mới.
 *
 * Đề bài    : (a) Cho các khoảng [start, end], gộp mọi khoảng chồng lấn nhau (chạm đầu mút cũng tính).
 *             (b) Chèn một khoảng mới vào danh sách khoảng đã sắp xếp, không chồng nhau.
 * Ý tưởng   : Sắp xếp theo start. Duyệt lần lượt: nếu start của khoảng hiện tại <= end của khoảng cuối
 *             trong kết quả thì nối dài end = max(end, ...), ngược lại mở khoảng mới.
 *             Sau khi sắp xếp, khoảng chồng lên khoảng cuối kết quả chỉ có thể là khoảng kế tiếp.
 * Độ phức tạp: O(N log N) do sắp xếp; (b) O(N)
 * Ứng dụng  : Lịch họp, cấp phát bộ nhớ, hợp các dải IP.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 21_merge_intervals.cpp -o merge_intervals
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

struct Interval {
    int start, end;
    bool operator==(const Interval &o) const { return start == o.start && end == o.end; }
};

std::vector<Interval> merge_intervals(std::vector<Interval> v) {
    std::sort(v.begin(), v.end(), [](const Interval &a, const Interval &b) { return a.start < b.start; });
    std::vector<Interval> res;
    for (const auto &it : v) {
        if (!res.empty() && it.start <= res.back().end) res.back().end = std::max(res.back().end, it.end);
        else res.push_back(it);
    }
    return res;
}

std::vector<Interval> insert_interval(const std::vector<Interval> &v, Interval x) {
    std::vector<Interval> res;
    size_t i = 0;
    while (i < v.size() && v[i].end < x.start) res.push_back(v[i++]); // Hoàn toàn bên trái x
    while (i < v.size() && v[i].start <= x.end) {                    // Chồng lên x -> gộp
        x.start = std::min(x.start, v[i].start);
        x.end = std::max(x.end, v[i].end);
        ++i;
    }
    res.push_back(x);
    while (i < v.size()) res.push_back(v[i++]); // Hoàn toàn bên phải x
    return res;
}

int main() {
    auto r = merge_intervals({{1, 3}, {8, 10}, {2, 6}, {15, 18}});
    std::cout << "Sau khi gop: ";
    for (auto &it : r) std::cout << '[' << it.start << ',' << it.end << "] ";
    std::cout << '\n';
    assert(r == std::vector<Interval>({{1, 6}, {8, 10}, {15, 18}}));
    assert(merge_intervals({{1, 4}, {4, 5}}) == std::vector<Interval>({{1, 5}}));
    assert(insert_interval({{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, {4, 8}) ==
           std::vector<Interval>({{1, 2}, {3, 10}, {12, 16}}));

    // Đối chiếu bằng cách tô các điểm nguyên trên trục số (nhân đôi tọa độ để phân biệt [1,2],[3,4])
    std::mt19937 rng(61);
    for (int t = 0; t < 300; ++t) {
        std::vector<Interval> v(rng() % 10);
        for (auto &it : v) { it.start = static_cast<int>(rng() % 30); it.end = it.start + static_cast<int>(rng() % 6); }
        std::vector<bool> cover(70, false);
        for (auto &it : v) for (int x = 2 * it.start; x <= 2 * it.end; ++x) cover[x] = true;
        std::vector<Interval> expected;
        for (int x = 0; x < 70; ++x) {
            if (!cover[x]) continue;
            int y = x;
            while (y + 1 < 70 && cover[y + 1]) ++y;
            expected.push_back({x / 2, y / 2});
            x = y;
        }
        assert(merge_intervals(v) == expected);
        auto merged = merge_intervals(v);
        Interval add{static_cast<int>(rng() % 30), 0};
        add.end = add.start + static_cast<int>(rng() % 6);
        auto all = v;
        all.push_back(add);
        assert(insert_interval(merged, add) == merge_intervals(all));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
