/**
 * @file 14_max_product_subarray.cpp
 * @brief Thuật toán 3.14 - Tích đoạn con liên tiếp lớn nhất (Kadane mở rộng, giữ cả min và max).
 *
 * Đề bài    : Tìm tích lớn nhất của một đoạn con liên tiếp khác rỗng (mảng có số âm và số 0).
 * Ý tưởng   : Khác với tổng, nhân một số ÂM sẽ biến tích nhỏ nhất thành lớn nhất và ngược lại.
 *             Vì vậy tại mỗi vị trí giữ cả hi (tích lớn nhất kết thúc tại i) và lo (tích nhỏ nhất).
 *             Khi a[i] < 0, đổi chỗ hi và lo trước khi cập nhật. Số 0 tự động "cắt" đoạn.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_max_product_subarray.cpp -o max_product_subarray
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

long long max_product(const std::vector<int> &a) {
    long long hi = a[0], lo = a[0], best = a[0];
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < 0) std::swap(hi, lo);
        hi = std::max<long long>(a[i], hi * a[i]);
        lo = std::min<long long>(a[i], lo * a[i]);
        best = std::max(best, hi);
    }
    return best;
}

int main() {
    std::cout << "{2, 3, -2, 4} -> " << max_product({2, 3, -2, 4}) << '\n';
    assert(max_product({2, 3, -2, 4}) == 6);
    assert(max_product({-2, 0, -1}) == 0);
    assert(max_product({-2, 3, -4}) == 24); // Hai số âm nhân nhau thành dương
    assert(max_product({-5}) == -5);

    std::mt19937 rng(54);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(1 + rng() % 12);
        for (int &x : v) x = static_cast<int>(rng() % 9) - 4;
        long long best = LLONG_MIN;
        for (size_t i = 0; i < v.size(); ++i) {
            long long p = 1;
            for (size_t j = i; j < v.size(); ++j) best = std::max(best, p *= v[j]);
        }
        assert(max_product(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
