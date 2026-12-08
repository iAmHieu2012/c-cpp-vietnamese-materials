/**
 * @file 03_lower_upper_bound.cpp
 * @brief Thuật toán 2.3 - Tự cài lower_bound / upper_bound và đếm số lần xuất hiện.
 *
 * Đề bài    : Trên mảng đã sắp xếp, tìm:
 *             - lower_bound(x): vị trí ĐẦU TIÊN có a[i] >= x
 *             - upper_bound(x): vị trí ĐẦU TIÊN có a[i] >  x
 *             Số lần x xuất hiện = upper_bound(x) - lower_bound(x).
 * Ý tưởng   : Dùng đoạn NỬA MỞ [lo, hi) và tìm "điểm chuyển" của một vị từ đơn điệu
 *             (false...false true...true). Không dừng khi gặp x mà tiếp tục thu hẹp -> luôn ra vị trí biên.
 *             Khuôn mẫu này là nền tảng của mọi bài "Binary Search on Answer".
 * Độ phức tạp: O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_lower_upper_bound.cpp -o lower_upper_bound
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

size_t my_lower_bound(const std::vector<int> &a, int x) {
    size_t lo = 0, hi = a.size(); // Đáp án nằm trong [lo, hi], hi = a.size() nghĩa là "không có"
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1; // a[mid] chắc chắn không phải đáp án
        else hi = mid;                // a[mid] có thể là đáp án -> giữ lại
    }
    return lo;
}

size_t my_upper_bound(const std::vector<int> &a, int x) {
    size_t lo = 0, hi = a.size();
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] <= x) lo = mid + 1; // Khác lower_bound đúng một dấu '='
        else hi = mid;
    }
    return lo;
}

size_t count_occurrences(const std::vector<int> &a, int x) {
    return my_upper_bound(a, x) - my_lower_bound(a, x);
}

int main() {
    std::vector<int> a = {1, 2, 4, 4, 4, 7, 9};
    std::cout << "lower_bound(4) = " << my_lower_bound(a, 4) << ", upper_bound(4) = " << my_upper_bound(a, 4)
              << ", so lan xuat hien = " << count_occurrences(a, 4) << '\n';
    assert(my_lower_bound(a, 4) == 2 && my_upper_bound(a, 4) == 5 && count_occurrences(a, 4) == 3);
    assert(my_lower_bound(a, 5) == 5 && count_occurrences(a, 5) == 0);
    assert(my_lower_bound(a, 100) == a.size() && my_lower_bound(a, -5) == 0);

    std::mt19937 rng(22);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 60);
        for (int &x : v) x = static_cast<int>(rng() % 20);
        std::sort(v.begin(), v.end());
        int x = static_cast<int>(rng() % 24) - 2;
        assert(my_lower_bound(v, x) == static_cast<size_t>(std::lower_bound(v.begin(), v.end(), x) - v.begin()));
        assert(my_upper_bound(v, x) == static_cast<size_t>(std::upper_bound(v.begin(), v.end(), x) - v.begin()));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
