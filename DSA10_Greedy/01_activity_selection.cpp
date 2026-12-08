/**
 * @file 01_activity_selection.cpp
 * @brief Thuật toán 10.1 - Chọn hoạt động (Activity Selection): nhiều cuộc họp nhất trong một phòng.
 *
 * Đề bài    : N cuộc họp [start, end). Một phòng họp. Chọn được nhiều cuộc họp không chồng nhau nhất?
 * Ý tưởng   : Tham lam: sắp theo thời điểm KẾT THÚC tăng dần, luôn chọn cuộc họp kết thúc SỚM NHẤT còn xếp được.
 *             Chứng minh (lập luận trao đổi - exchange argument): giả sử lời giải tối ưu O chọn cuộc họp đầu tiên khác g
 *             (g kết thúc sớm nhất). Thay cuộc họp đầu của O bằng g vẫn hợp lệ (g kết thúc không muộn hơn) và cùng số lượng.
 *             Sắp theo thời điểm BẮT ĐẦU hay theo ĐỘ DÀI đều SAI (xem phản ví dụ trong test).
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_activity_selection.cpp -o activity_selection
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

using Interval = std::pair<int, int>; // [start, end)

std::vector<Interval> select_activities(std::vector<Interval> v) {
    std::sort(v.begin(), v.end(), [](const Interval &a, const Interval &b) { return a.second < b.second; });
    std::vector<Interval> chosen;
    int free_at = INT_MIN;
    for (auto &iv : v)
        if (iv.first >= free_at) { chosen.push_back(iv); free_at = iv.second; }
    return chosen;
}

static size_t greedy_by(std::vector<Interval> v, bool by_start) {
    std::sort(v.begin(), v.end(), [&](const Interval &a, const Interval &b) {
        return by_start ? a.first < b.first : (a.second - a.first) < (b.second - b.first);
    });
    std::vector<Interval> taken;
    for (auto &iv : v) {
        bool ok = true;
        for (auto &t : taken) if (iv.first < t.second && t.first < iv.second) ok = false;
        if (ok) taken.push_back(iv);
    }
    return taken.size();
}

int main() {
    std::vector<Interval> meetings = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}};
    auto r = select_activities(meetings);
    std::cout << "Chon " << r.size() << " cuoc hop:";
    for (auto [s, e] : r) std::cout << " [" << s << "," << e << ")";
    std::cout << '\n';
    assert(r.size() == 4);
    // Phản ví dụ: sắp theo thời điểm bắt đầu chọn [0,10) rồi hết chỗ; sắp theo độ dài chọn [4,6) chắn cả hai
    std::vector<Interval> bad_start = {{0, 10}, {1, 2}, {3, 4}}, bad_len = {{0, 5}, {4, 6}, {5, 10}};
    assert(greedy_by(bad_start, true) == 1 && select_activities(bad_start).size() == 2);
    assert(greedy_by(bad_len, false) == 1 && select_activities(bad_len).size() == 2);

    std::mt19937 rng(401);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 12);
        std::vector<Interval> v(n);
        for (auto &iv : v) { iv.first = static_cast<int>(rng() % 20); iv.second = iv.first + 1 + static_cast<int>(rng() % 6); }
        size_t best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool ok = true;
            for (int a = 0; a < n && ok; ++a)
                for (int b = a + 1; b < n && ok; ++b)
                    if ((mask >> a & 1) && (mask >> b & 1) && v[a].first < v[b].second && v[b].first < v[a].second) ok = false;
            if (ok) best = std::max(best, static_cast<size_t>(__builtin_popcount(mask)));
        }
        assert(select_activities(v).size() == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
