/**
 * @file 32_jump_game.cpp
 * @brief Thuật toán 9.32 - Jump Game: có tới được cuối không, và số bước nhảy ít nhất (DP O(N^2) vs Tham lam O(N)).
 *
 * Đề bài    : a[i] = độ dài nhảy TỐI ĐA từ vị trí i. Bắt đầu ở 0.
 *             (I) Có tới được vị trí cuối không? (II) Số lần nhảy ít nhất để tới cuối.
 * Ý tưởng   : - DP: jumps[i] = min(jumps[j] + 1) với j < i và j + a[j] >= i. O(N^2).
 *             - Tham lam kiểu BFS theo tầng: [cur_start, cur_end] là các vị trí tới được bằng k bước;
 *               farthest = xa nhất từ tầng này -> tầng k + 1 là (cur_end, farthest]. O(N).
 *             Minh họa: nhiều bài DP có thể tối ưu thêm bằng nhận xét tham lam.
 * Độ phức tạp: DP O(N^2) | Tham lam O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 32_jump_game.cpp -o jump_game
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

bool can_reach(const std::vector<int> &a) {
    size_t reach = 0;
    for (size_t i = 0; i < a.size() && i <= reach; ++i) reach = std::max(reach, i + a[i]);
    return reach + 1 >= a.size();
}

int min_jumps_dp(const std::vector<int> &a) {
    const int n = static_cast<int>(a.size());
    std::vector<int> j(n, INT_MAX);
    j[0] = 0;
    for (int i = 1; i < n; ++i)
        for (int k = 0; k < i; ++k)
            if (j[k] != INT_MAX && k + a[k] >= i) j[i] = std::min(j[i], j[k] + 1);
    return j[n - 1] == INT_MAX ? -1 : j[n - 1];
}

int min_jumps_greedy(const std::vector<int> &a) {
    const int n = static_cast<int>(a.size());
    int jumps = 0, cur_end = 0, farthest = 0;
    for (int i = 0; i < n - 1; ++i) {
        if (i > farthest) return -1;
        farthest = std::max(farthest, i + a[i]);
        if (i == cur_end) { // Hết tầng hiện tại -> phải nhảy thêm
            if (farthest <= i) return -1;
            ++jumps;
            cur_end = farthest;
        }
    }
    return jumps;
}

int main() {
    std::vector<int> a = {2, 3, 1, 1, 4};
    std::cout << "{2,3,1,1,4}: toi duoc? " << can_reach(a) << ", it nhat " << min_jumps_greedy(a) << " buoc\n";
    assert(can_reach(a) && min_jumps_greedy(a) == 2 && !can_reach({3, 2, 1, 0, 4}));
    assert(min_jumps_greedy({3, 2, 1, 0, 4}) == -1 && min_jumps_greedy({0}) == 0);

    std::mt19937 rng(332);
    for (int t = 0; t < 1000; ++t) {
        std::vector<int> v(1 + rng() % 20);
        for (int &x : v) x = static_cast<int>(rng() % 4);
        int d = min_jumps_dp(v);
        assert(min_jumps_greedy(v) == d && can_reach(v) == (d != -1));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
