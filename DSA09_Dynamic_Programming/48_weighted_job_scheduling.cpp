/**
 * @file 48_weighted_job_scheduling.cpp
 * @brief Thuật toán 9.48 - Lập lịch công việc có trọng số (Weighted Interval Scheduling): DP + Binary Search.
 *
 * Đề bài    : Công việc i chạy trong [start, end) và đem lại profit. Chọn các việc KHÔNG chồng thời gian sao cho
 *             tổng lợi nhuận lớn nhất. (Khác bài tham lam Activity Selection: ở đây việc có giá trị khác nhau.)
 * Ý tưởng   : Sắp xếp theo thời điểm KẾT THÚC. best[i] = lợi nhuận tốt nhất dùng i việc đầu.
 *             best[i] = max(best[i-1] (bỏ việc i), profit[i] + best[p(i)]) với p(i) = số việc kết thúc <= start[i]
 *             (tìm bằng upper_bound vì mảng thời điểm kết thúc đã tăng dần).
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 48_weighted_job_scheduling.cpp -o weighted_job_scheduling
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

struct Job {
    int start, end, profit;
};

long long max_profit(std::vector<Job> jobs) {
    std::sort(jobs.begin(), jobs.end(), [](const Job &a, const Job &b) { return a.end < b.end; });
    const int n = static_cast<int>(jobs.size());
    std::vector<int> ends(n);
    for (int i = 0; i < n; ++i) ends[i] = jobs[i].end;
    std::vector<long long> best(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        const Job &j = jobs[i - 1];
        int p = static_cast<int>(std::upper_bound(ends.begin(), ends.begin() + (i - 1), j.start) - ends.begin());
        best[i] = std::max(best[i - 1], j.profit + best[p]);
    }
    return best[n];
}

int main() {
    std::vector<Job> jobs = {{1, 3, 50}, {2, 4, 10}, {3, 5, 40}, {3, 6, 70}};
    std::cout << "Loi nhuan lon nhat = " << max_profit(jobs) << " (viec [1,3) va [3,6))\n";
    assert(max_profit(jobs) == 120);
    assert(max_profit({{1, 2, 50}, {3, 5, 20}, {6, 19, 100}, {2, 100, 200}}) == 250);

    std::mt19937 rng(348);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 12);
        std::vector<Job> v(n);
        for (auto &j : v) { j.start = static_cast<int>(rng() % 20); j.end = j.start + 1 + static_cast<int>(rng() % 6); j.profit = static_cast<int>(rng() % 50); }
        long long brute = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool ok = true;
            long long s = 0;
            for (int a = 0; a < n && ok; ++a) {
                if (!(mask >> a & 1)) continue;
                s += v[a].profit;
                for (int b = a + 1; b < n; ++b)
                    if ((mask >> b & 1) && v[a].start < v[b].end && v[b].start < v[a].end) ok = false;
            }
            if (ok) brute = std::max(brute, s);
        }
        assert(max_profit(v) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
