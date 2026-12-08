/**
 * @file 08_subset_sum.cpp
 * @brief Thuật toán 9.8 - Subset Sum: có tập con tổng bằng S không? Đếm số tập con. Tăng tốc bằng bitset.
 *
 * Đề bài    : Cho N số nguyên dương. (a) Có chọn được tập con có tổng đúng S? (b) Có bao nhiêu tập con như vậy?
 * Ý tưởng   : (a) can[s] = có tập con tổng s. Với mỗi số x, duyệt s GIẢM dần: can[s] |= can[s - x] (mỗi số dùng 1 lần).
 *             Mẹo: std::bitset<MAXS> bits; bits |= bits << x; làm cả mảng trong 1 dòng, nhanh ~64 lần.
 *             (b) Thay OR bằng cộng: cnt[s] += cnt[s - x].
 *             Subset Sum là NP-đầy đủ nói chung, nhưng DP này là giả đa thức O(N * S) khi S nhỏ.
 * Độ phức tạp: O(N * S) | bitset O(N * S / 64)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_subset_sum.cpp -o subset_sum
 */

#include <bitset>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

bool subset_sum(const std::vector<int> &a, int S) {
    std::vector<bool> can(S + 1, false);
    can[0] = true;
    for (int x : a)
        for (int s = S; s >= x; --s)
            if (can[s - x]) can[s] = true;
    return can[S];
}

constexpr int MAXS = 100001;
std::bitset<MAXS> reachable_sums(const std::vector<int> &a) {
    std::bitset<MAXS> bits;
    bits[0] = true;
    for (int x : a) bits |= bits << x;
    return bits;
}

long long count_subsets(const std::vector<int> &a, int S) {
    std::vector<long long> cnt(S + 1, 0);
    cnt[0] = 1;
    for (int x : a)
        for (int s = S; s >= x; --s) cnt[s] += cnt[s - x];
    return cnt[S];
}

int main() {
    std::vector<int> a = {3, 34, 4, 12, 5, 2};
    std::cout << "Co tap con tong 9? " << subset_sum(a, 9) << " | tong 30? " << subset_sum(a, 30) << '\n';
    assert(subset_sum(a, 9) && !subset_sum(a, 30) && reachable_sums(a)[9] && !reachable_sums(a)[30]);
    assert(count_subsets({1, 2, 3, 3}, 6) == 3); // {1,2,3}, {1,2,3'}, {3,3'}

    std::mt19937 rng(308);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 12);
        std::vector<int> v(n);
        for (int &x : v) x = 1 + static_cast<int>(rng() % 15);
        auto bits = reachable_sums(v);
        for (int S = 0; S <= 60; ++S) {
            long long c = 0;
            for (int mask = 0; mask < (1 << n); ++mask) {
                int s = 0;
                for (int i = 0; i < n; ++i) if (mask >> i & 1) s += v[i];
                c += s == S;
            }
            assert(count_subsets(v, S) == c && subset_sum(v, S) == (c > 0) && bits[S] == (c > 0));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
