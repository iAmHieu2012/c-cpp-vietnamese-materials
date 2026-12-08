/**
 * @file 09_partition_equal_subset.cpp
 * @brief Thuật toán 9.9 - Chia mảng thành hai phần tổng bằng nhau, và chia sao cho chênh lệch nhỏ nhất.
 *
 * Đề bài    : (a) Partition Equal Subset Sum: chia được thành hai tập có tổng bằng nhau không?
 *             (b) Minimum Subset Sum Difference: chia hai tập sao cho |tổng1 - tổng2| nhỏ nhất.
 *             (c) Target Sum: gán dấu +/- cho từng số để tổng bằng T, có bao nhiêu cách?
 * Ý tưởng   : Tất cả quy về Subset Sum (bài 9.8):
 *             (a) tổng phải chẵn và có tập con tổng = total / 2.
 *             (b) tìm tổng tập con s <= total / 2 lớn nhất đạt được; chênh lệch = total - 2s.
 *             (c) tập dấu + có tổng P, dấu - có tổng N: P - N = T, P + N = total -> P = (T + total) / 2 -> đếm tập con.
 * Độ phức tạp: O(N * total)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_partition_equal_subset.cpp -o partition_equal_subset
 */

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

static std::vector<bool> reachable(const std::vector<int> &a, int limit) {
    std::vector<bool> can(limit + 1, false);
    can[0] = true;
    for (int x : a)
        for (int s = limit; s >= x; --s)
            if (can[s - x]) can[s] = true;
    return can;
}

bool can_partition(const std::vector<int> &a) {
    int total = std::accumulate(a.begin(), a.end(), 0);
    return total % 2 == 0 && reachable(a, total / 2)[total / 2];
}

int min_difference(const std::vector<int> &a) {
    int total = std::accumulate(a.begin(), a.end(), 0);
    auto can = reachable(a, total / 2);
    for (int s = total / 2; s >= 0; --s)
        if (can[s]) return total - 2 * s;
    return total;
}

long long target_sum_ways(const std::vector<int> &a, int target) {
    int total = std::accumulate(a.begin(), a.end(), 0);
    if (std::abs(target) > total || (target + total) % 2) return 0;
    int P = (target + total) / 2;
    std::vector<long long> cnt(P + 1, 0);
    cnt[0] = 1;
    for (int x : a)
        for (int s = P; s >= x; --s) cnt[s] += cnt[s - x];
    return cnt[P];
}

int main() {
    std::cout << "{1,5,11,5} chia deu? " << can_partition({1, 5, 11, 5}) << " | {1,6,11,5} chenh lech nho nhat = "
              << min_difference({1, 6, 11, 5}) << '\n';
    assert(can_partition({1, 5, 11, 5}) && !can_partition({1, 2, 3, 5}));
    assert(min_difference({1, 6, 11, 5}) == 1 && target_sum_ways({1, 1, 1, 1, 1}, 3) == 5);

    std::mt19937 rng(309);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + static_cast<int>(rng() % 12);
        std::vector<int> v(n);
        for (int &x : v) x = 1 + static_cast<int>(rng() % 10);
        int total = std::accumulate(v.begin(), v.end(), 0), best = total;
        int target = static_cast<int>(rng() % 21) - 10;
        long long ways = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int s = 0;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) s += v[i];
            best = std::min(best, std::abs(total - 2 * s));
            ways += (s - (total - s)) == target;
        }
        assert(min_difference(v) == best && can_partition(v) == (best == 0) && target_sum_ways(v, target) == ways);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
