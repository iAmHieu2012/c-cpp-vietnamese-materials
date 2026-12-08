/**
 * @file 29_subarrays_k_distinct.cpp
 * @brief Thuật toán 3.29 - Đếm số đoạn con có ĐÚNG K giá trị phân biệt (kỹ thuật "atMost(K) - atMost(K-1)").
 *
 * Đề bài    : Đếm số đoạn con liên tiếp chứa đúng K giá trị khác nhau.
 * Ý tưởng   : "Đúng K" không đơn điệu nên khó trượt cửa sổ trực tiếp. Nhưng "nhiều nhất K" thì đơn điệu:
 *             với mỗi right, cửa sổ [left, right] hợp lệ dài nhất cho ra (right - left + 1) đoạn con
 *             kết thúc tại right. Vậy exactly(K) = atMost(K) - atMost(K - 1).
 *             Cùng mẹo dùng cho: đếm đoạn con có đúng K số lẻ, tổng nhị phân đúng bằng S...
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 29_subarrays_k_distinct.cpp -o subarrays_k_distinct
 */

#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <unordered_map>
#include <vector>

static long long at_most(const std::vector<int> &a, int k) {
    if (k < 0) return 0;
    std::unordered_map<int, int> freq;
    long long count = 0;
    size_t left = 0;
    for (size_t right = 0; right < a.size(); ++right) {
        ++freq[a[right]];
        while (static_cast<int>(freq.size()) > k) {
            if (--freq[a[left]] == 0) freq.erase(a[left]);
            ++left;
        }
        count += static_cast<long long>(right - left + 1);
    }
    return count;
}

long long subarrays_with_k_distinct(const std::vector<int> &a, int k) {
    return at_most(a, k) - at_most(a, k - 1);
}

int main() {
    std::cout << "{1,2,1,2,3}, K = 2 -> " << subarrays_with_k_distinct({1, 2, 1, 2, 3}, 2) << " doan\n";
    assert(subarrays_with_k_distinct({1, 2, 1, 2, 3}, 2) == 7);
    assert(subarrays_with_k_distinct({1, 2, 1, 3, 4}, 3) == 3);

    std::mt19937 rng(69);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 25);
        for (int &x : v) x = static_cast<int>(rng() % 4);
        int k = 1 + static_cast<int>(rng() % 4);
        long long expected = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            std::set<int> s;
            for (size_t j = i; j < v.size(); ++j) {
                s.insert(v[j]);
                if (static_cast<int>(s.size()) == k) ++expected;
            }
        }
        assert(subarrays_with_k_distinct(v, k) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
