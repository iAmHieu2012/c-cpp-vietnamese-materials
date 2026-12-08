/**
 * @file 10_bs_answer_aggressive_cows.cpp
 * @brief Thuật toán 2.10 - Binary Search on Answer: bài "Aggressive Cows" (đặt C con bò xa nhau nhất).
 *
 * Đề bài    : Có N chuồng ở các tọa độ x[i]. Đặt C con bò vào C chuồng khác nhau sao cho
 *             KHOẢNG CÁCH NHỎ NHẤT giữa hai con bò bất kỳ là LỚN NHẤT. In khoảng cách đó.
 * Ý tưởng   : Thay vì tìm trực tiếp, hỏi ngược: "có đặt được C con với khoảng cách tối thiểu D không?"
 *             - Kiểm tra bằng tham lam O(N): đặt con đầu ở chuồng trái nhất, mỗi con sau ở chuồng đầu tiên
 *               cách con trước >= D.
 *             - Nếu đặt được với D thì cũng đặt được với mọi D' < D (đơn điệu) -> Binary Search trên D.
 * Độ phức tạp: O(N log N) sắp xếp + O(N log(maxX)) tìm kiếm
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_bs_answer_aggressive_cows.cpp -o aggressive_cows
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static bool can_place(const std::vector<int> &x, int cows, int d) {
    int placed = 1, last = x[0];
    for (size_t i = 1; i < x.size() && placed < cows; ++i) {
        if (x[i] - last >= d) { ++placed; last = x[i]; }
    }
    return placed >= cows;
}

int max_min_distance(std::vector<int> x, int cows) {
    std::sort(x.begin(), x.end());
    int lo = 0, hi = x.back() - x.front(); // D = 0 luôn đặt được
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2; // Làm tròn LÊN vì đang tìm giá trị LỚN NHẤT thỏa mãn
        if (can_place(x, cows, mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// Vét cạn mọi tập con để đối chiếu
static int brute(std::vector<int> x, int cows) {
    std::sort(x.begin(), x.end());
    int n = static_cast<int>(x.size()), best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != cows) continue;
        int prev = -1, mn = 1 << 30;
        for (int i = 0; i < n; ++i) {
            if (!(mask >> i & 1)) continue;
            if (prev >= 0) mn = std::min(mn, x[i] - x[prev]);
            prev = i;
        }
        best = std::max(best, mn);
    }
    return best;
}

int main() {
    std::vector<int> stalls = {1, 2, 8, 4, 9};
    std::cout << "Khoang cach nho nhat lon nhat voi 3 con bo: " << max_min_distance(stalls, 3) << '\n';
    assert(max_min_distance(stalls, 3) == 3); // Đặt ở 1, 4, 8 (hoặc 1, 4, 9)

    std::mt19937 rng(30);
    for (int t = 0; t < 300; ++t) {
        int n = 2 + static_cast<int>(rng() % 10);
        std::vector<int> x(n);
        for (int &v : x) v = static_cast<int>(rng() % 100);
        int cows = 2 + static_cast<int>(rng() % (n - 1));
        assert(max_min_distance(x, cows) == brute(x, cows));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
