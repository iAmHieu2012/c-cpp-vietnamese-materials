/**
 * @file 12_median_two_sorted_arrays.cpp
 * @brief Thuật toán 2.12 - Trung vị của hai mảng đã sắp xếp trong O(log(min(M, N))).
 *
 * Đề bài    : Cho hai mảng đã sắp xếp A (M phần tử) và B (N phần tử). Tìm trung vị của hợp hai mảng.
 * Ý tưởng   : Cắt A tại i và B tại j sao cho phần TRÁI có đúng (M + N + 1) / 2 phần tử (j = half - i).
 *             Cách cắt đúng khi A[i-1] <= B[j] và B[j-1] <= A[i] (mọi phần tử trái <= mọi phần tử phải).
 *             Binary Search trên i trong mảng NGẮN hơn:
 *               - A[i-1] > B[j]  -> cắt A quá nhiều -> giảm i
 *               - B[j-1] > A[i]  -> cắt A quá ít    -> tăng i
 *             Trung vị = max(trái) nếu tổng lẻ, (max(trái) + min(phải)) / 2 nếu tổng chẵn.
 * Độ phức tạp: O(log(min(M, N))) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_median_two_sorted_arrays.cpp -o median_two_sorted_arrays
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

double find_median(const std::vector<int> &a, const std::vector<int> &b) {
    if (a.size() > b.size()) return find_median(b, a); // Luôn tìm trên mảng ngắn hơn
    const int m = static_cast<int>(a.size()), n = static_cast<int>(b.size());
    const int half = (m + n + 1) / 2;
    int lo = 0, hi = m;
    while (lo <= hi) {
        int i = lo + (hi - lo) / 2, j = half - i;
        int a_left = i > 0 ? a[i - 1] : INT_MIN, a_right = i < m ? a[i] : INT_MAX;
        int b_left = j > 0 ? b[j - 1] : INT_MIN, b_right = j < n ? b[j] : INT_MAX;
        if (a_left > b_right) hi = i - 1;
        else if (b_left > a_right) lo = i + 1;
        else {
            double left_max = std::max(a_left, b_left);
            if ((m + n) % 2 == 1) return left_max;
            return (left_max + std::min(a_right, b_right)) / 2.0;
        }
    }
    return 0.0; // Không tới được nếu đầu vào đã sắp xếp
}

int main() {
    std::cout << "Trung vi cua {1,3} va {2}: " << find_median({1, 3}, {2}) << '\n';
    assert(find_median({1, 3}, {2}) == 2.0);
    assert(find_median({1, 2}, {3, 4}) == 2.5);
    assert(find_median({}, {7}) == 7.0);

    std::mt19937 rng(32);
    for (int t = 0; t < 1000; ++t) {
        std::vector<int> a(rng() % 20), b(rng() % 20);
        if (a.empty() && b.empty()) continue;
        for (int &x : a) x = static_cast<int>(rng() % 100) - 50;
        for (int &x : b) x = static_cast<int>(rng() % 100) - 50;
        std::sort(a.begin(), a.end());
        std::sort(b.begin(), b.end());
        std::vector<int> all = a;
        all.insert(all.end(), b.begin(), b.end());
        std::sort(all.begin(), all.end());
        size_t s = all.size();
        double expected = s % 2 ? all[s / 2] : (all[s / 2 - 1] + all[s / 2]) / 2.0;
        assert(std::fabs(find_median(a, b) - expected) < 1e-9);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
