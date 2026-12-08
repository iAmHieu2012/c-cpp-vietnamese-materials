/**
 * @file 02_binary_search.cpp
 * @brief Thuật toán 2.2 - Tìm kiếm nhị phân (Binary Search): bản vòng lặp và bản đệ quy.
 *
 * Đề bài    : Cho mảng ĐÃ SẮP XẾP tăng dần, tìm vị trí của target, không có thì trả về -1.
 * Ý tưởng   : So target với phần tử giữa; nếu lớn hơn thì bỏ nửa trái, nhỏ hơn thì bỏ nửa phải.
 *             Mỗi bước loại một nửa -> chỉ cần ~log2(N) bước (N = 10^9 chỉ ~30 bước).
 * Bẫy       : mid = (lo + hi) / 2 có thể tràn số khi lo + hi > INT_MAX -> dùng lo + (hi - lo) / 2.
 *             Bất biến đoạn tìm kiếm là [lo, hi] (đóng) nên điều kiện lặp là lo <= hi.
 * Độ phức tạp: O(log N) thời gian | O(1) bộ nhớ (bản đệ quy O(log N) stack)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_binary_search.cpp -o binary_search
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

int binary_search_iter(const std::vector<int> &a, int target) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int binary_search_rec(const std::vector<int> &a, int target, int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == target) return mid;
    return a[mid] < target ? binary_search_rec(a, target, mid + 1, hi)
                           : binary_search_rec(a, target, lo, mid - 1);
}

int main() {
    std::vector<int> a = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    std::cout << "Vi tri cua 23: " << binary_search_iter(a, 23) << '\n';
    assert(binary_search_iter(a, 23) == 5);
    assert(binary_search_rec(a, 2, 0, 9) == 0 && binary_search_rec(a, 91, 0, 9) == 9);
    assert(binary_search_iter(a, 1) == -1 && binary_search_iter(a, 100) == -1);
    assert(binary_search_iter({}, 1) == -1);

    std::mt19937 rng(21);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 100);
        for (int &x : v) x = static_cast<int>(rng() % 1000);
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end()); // Phần tử phân biệt -> vị trí duy nhất
        int target = static_cast<int>(rng() % 1000);
        auto it = std::lower_bound(v.begin(), v.end(), target);
        int expected = (it != v.end() && *it == target) ? static_cast<int>(it - v.begin()) : -1;
        assert(binary_search_iter(v, target) == expected);
        assert(binary_search_rec(v, target, 0, static_cast<int>(v.size()) - 1) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
