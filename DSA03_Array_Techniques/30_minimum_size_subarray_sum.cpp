/**
 * @file 30_minimum_size_subarray_sum.cpp
 * @brief Thuật toán 3.30 - Đoạn con ngắn nhất có tổng >= S (số dương): Sliding Window và Prefix + Binary Search.
 *
 * Đề bài    : Mảng số NGUYÊN DƯƠNG và số S. Tìm độ dài đoạn con liên tiếp ngắn nhất có tổng >= S
 *             (không có thì 0).
 * Ý tưởng   : - Sliding Window: mọi phần tử dương nên mở rộng cửa sổ làm tổng TĂNG, thu hẹp làm tổng GIẢM
 *               (đơn điệu). Mở rộng right; khi tổng >= S thì co left hết mức và cập nhật đáp án. O(N).
 *             - Prefix + Binary Search: prefix tăng ngặt, với mỗi l tìm r nhỏ nhất có pre[r] >= pre[l] + S. O(N log N).
 * Lưu ý     : Nếu mảng có số ÂM thì Sliding Window SAI (mất tính đơn điệu); khi đó cần Monotonic Deque trên prefix.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 30_minimum_size_subarray_sum.cpp -o min_size_subarray_sum
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

size_t min_subarray_len(const std::vector<int> &a, long long s) {
    size_t best = a.size() + 1, left = 0;
    long long sum = 0;
    for (size_t right = 0; right < a.size(); ++right) {
        sum += a[right];
        while (sum >= s) {
            best = std::min(best, right - left + 1);
            sum -= a[left++];
        }
    }
    return best == a.size() + 1 ? 0 : best;
}

size_t min_subarray_len_bs(const std::vector<int> &a, long long s) {
    std::vector<long long> pre(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) pre[i + 1] = pre[i] + a[i];
    size_t best = a.size() + 1;
    for (size_t l = 0; l < a.size(); ++l) {
        auto it = std::lower_bound(pre.begin(), pre.end(), pre[l] + s);
        if (it != pre.end()) best = std::min(best, static_cast<size_t>(it - pre.begin()) - l);
    }
    return best == a.size() + 1 ? 0 : best;
}

int main() {
    std::vector<int> a = {2, 3, 1, 2, 4, 3};
    std::cout << "Doan ngan nhat co tong >= 7: " << min_subarray_len(a, 7) << '\n';
    assert(min_subarray_len(a, 7) == 2 && min_subarray_len_bs(a, 7) == 2); // [4, 3]
    assert(min_subarray_len({1, 1, 1}, 11) == 0);

    std::mt19937 rng(70);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 25);
        for (int &x : v) x = 1 + static_cast<int>(rng() % 10);
        long long s = 1 + static_cast<long long>(rng() % 60);
        size_t best = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            long long sum = 0;
            for (size_t j = i; j < v.size(); ++j)
                if ((sum += v[j]) >= s) { if (best == 0 || j - i + 1 < best) best = j - i + 1; break; }
        }
        assert(min_subarray_len(v, s) == best && min_subarray_len_bs(v, s) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
