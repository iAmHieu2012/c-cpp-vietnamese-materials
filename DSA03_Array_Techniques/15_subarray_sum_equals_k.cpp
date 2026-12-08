/**
 * @file 15_subarray_sum_equals_k.cpp
 * @brief Thuật toán 3.15 - Đếm số đoạn con có tổng bằng K (Prefix Sum + Hash Map).
 *
 * Đề bài    : Đếm số đoạn con liên tiếp có tổng đúng bằng K. Mảng có thể chứa SỐ ÂM.
 * Ý tưởng   : Đoạn (j, i] có tổng K  <=>  pre[i] - pre[j] = K  <=>  pre[j] = pre[i] - K.
 *             Duyệt i, dùng hash map đếm số lần mỗi giá trị prefix đã xuất hiện trước đó.
 *             Khởi tạo cnt[0] = 1 (prefix rỗng) để đếm được các đoạn bắt đầu từ vị trí 0.
 * Vì sao không dùng Sliding Window? Có số âm thì tổng không đơn điệu khi mở rộng cửa sổ -> sai.
 * Độ phức tạp: O(N) trung bình | O(N) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_subarray_sum_equals_k.cpp -o subarray_sum_equals_k
 */

#include <cassert>
#include <iostream>
#include <random>
#include <unordered_map>
#include <vector>

long long count_subarrays_sum_k(const std::vector<int> &a, long long k) {
    std::unordered_map<long long, long long> cnt;
    cnt[0] = 1;
    long long pre = 0, result = 0;
    for (int x : a) {
        pre += x;
        auto it = cnt.find(pre - k);
        if (it != cnt.end()) result += it->second;
        ++cnt[pre];
    }
    return result;
}

int main() {
    std::cout << "{1, 1, 1}, K = 2 -> " << count_subarrays_sum_k({1, 1, 1}, 2) << " doan\n";
    assert(count_subarrays_sum_k({1, 1, 1}, 2) == 2);
    assert(count_subarrays_sum_k({1, -1, 0}, 0) == 3); // [1,-1], [0], [1,-1,0]
    assert(count_subarrays_sum_k({3, 4, 7, 2, -3, 1, 4, 2}, 7) == 4);

    std::mt19937 rng(55);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 30);
        for (int &x : v) x = static_cast<int>(rng() % 11) - 5;
        long long k = static_cast<long long>(rng() % 11) - 5, expected = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            long long s = 0;
            for (size_t j = i; j < v.size(); ++j) if ((s += v[j]) == k) ++expected;
        }
        assert(count_subarrays_sum_k(v, k) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
