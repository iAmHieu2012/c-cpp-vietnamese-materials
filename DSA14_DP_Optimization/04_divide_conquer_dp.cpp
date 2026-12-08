/**
 * @file 04_divide_conquer_dp.cpp
 * @brief Thuật toán 14.4 - Tối ưu Chia để trị (Divide & Conquer DP): chia mảng thành K đoạn, chi phí đoạn = (tổng)^2.
 *
 * Đề bài    : Mảng N số không âm, chia thành ĐÚNG K đoạn liên tiếp, chi phí mỗi đoạn = (tổng đoạn)^2. Tổng chi phí nhỏ nhất?
 *             (Dạng bài: phân K máy chủ, K kho hàng, K làn xe... chi phí lồi theo tải.)
 * Ý tưởng   : dp[g][i] = min_{j < i} dp[g-1][j] + cost(j, i). Trực tiếp O(K N^2).
 *             Nhận xét: opt[g][i] (j tốt nhất) KHÔNG GIẢM theo i (thỏa khi cost thỏa bất đẳng thức tứ giác, đúng với (tổng)^2).
 *             Tính dp[g][mid] trước bằng cách thử j trong [optL, optR], được opt_mid; khi đó nửa trái chỉ cần thử
 *             [optL, opt_mid], nửa phải [opt_mid, optR]. Mỗi tầng đệ quy tổng cộng O(N) -> O(N log N) mỗi g.
 * Độ phức tạp: O(K N log N) thay vì O(K N^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 04_divide_conquer_dp.cpp -o divide_conquer_dp
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

class PartitionDP {
public:
    PartitionDP(const std::vector<long long> &a, int k) : n_(static_cast<int>(a.size())), k_(k), pre_(a.size() + 1, 0) {
        for (int i = 0; i < n_; ++i) pre_[i + 1] = pre_[i] + a[i];
    }
    long long solve() {
        const long long INF = LLONG_MAX / 4;
        prev_.assign(n_ + 1, INF);
        prev_[0] = 0;
        cur_.assign(n_ + 1, INF);
        for (int g = 1; g <= k_; ++g) {
            std::fill(cur_.begin(), cur_.end(), INF);
            compute(1, n_, 0, n_ - 1);
            prev_.swap(cur_);
        }
        return prev_[n_];
    }

private:
    long long cost(int j, int i) const { long long s = pre_[i] - pre_[j]; return s * s; } // đoạn a[j..i)
    // Tính cur_[l..r], biết j tối ưu nằm trong [optl, optr]
    void compute(int l, int r, int optl, int optr) {
        if (l > r) return;
        int mid = (l + r) / 2, best_j = optl;
        long long best = LLONG_MAX / 4;
        for (int j = optl; j <= std::min(mid - 1, optr); ++j) {
            long long v = prev_[j] + cost(j, mid);
            if (v < best) { best = v; best_j = j; }
        }
        cur_[mid] = best;
        compute(l, mid - 1, optl, best_j);
        compute(mid + 1, r, best_j, optr);
    }
    int n_, k_;
    std::vector<long long> pre_, prev_, cur_;
};

static long long brute(const std::vector<long long> &a, int k) {
    int n = static_cast<int>(a.size());
    std::vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];
    const long long INF = LLONG_MAX / 4;
    std::vector<std::vector<long long>> dp(k + 1, std::vector<long long>(n + 1, INF));
    dp[0][0] = 0;
    for (int g = 1; g <= k; ++g)
        for (int i = 1; i <= n; ++i)
            for (int j = 0; j < i; ++j)
                if (dp[g - 1][j] < INF) dp[g][i] = std::min(dp[g][i], dp[g - 1][j] + (pre[i] - pre[j]) * (pre[i] - pre[j]));
    return dp[k][n];
}

int main() {
    std::vector<long long> a = {1, 2, 3, 4, 5, 6};
    std::cout << "Chia {1..6} thanh 3 doan: chi phi = " << PartitionDP(a, 3).solve() << '\n';
    assert(PartitionDP(a, 3).solve() == brute(a, 3));
    std::mt19937 rng(1404);
    for (int t = 0; t < 300; ++t) {
        std::vector<long long> v(1 + rng() % 40);
        for (auto &x : v) x = static_cast<long long>(rng() % 50);
        int k = 1 + static_cast<int>(rng() % v.size());
        assert(PartitionDP(v, k).solve() == brute(v, k));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
