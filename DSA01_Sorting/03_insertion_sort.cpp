/**
 * @file 03_insertion_sort.cpp
 * @brief Thuật toán 1.3 - Insertion Sort (Sắp xếp chèn) và biến thể Binary Insertion Sort.
 *
 * Đề bài    : Sắp xếp mảng số nguyên tăng dần.
 * Ý tưởng   : Giống xếp bài trên tay: đoạn [0, i) luôn đã sắp xếp; lấy a[i] ra ("key"),
 *             dời các phần tử lớn hơn key sang phải 1 ô rồi đặt key vào chỗ trống.
 *             Binary Insertion Sort: tìm vị trí chèn bằng upper_bound (O(log N) phép so sánh),
 *             nhưng số lần DỜI phần tử vẫn O(N) nên tổng vẫn O(N^2).
 * Độ phức tạp: Thời gian O(N^2), tốt nhất O(N) khi gần như đã sắp xếp | Bộ nhớ O(1) | Ổn định: Có
 * Ứng dụng  : Rất nhanh với mảng nhỏ (< ~16 phần tử) -> được std::sort / TimSort dùng cho đoạn nhỏ.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_insertion_sort.cpp -o insertion_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

void insertion_sort(std::vector<int> &a) {
    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) { // Dời sang phải các phần tử lớn hơn key
            a[j] = a[j - 1];
            --j;
        }
        a[j] = key;
    }
}

void binary_insertion_sort(std::vector<int> &a) {
    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        // upper_bound (không phải lower_bound) để key đứng SAU các phần tử bằng nó -> giữ ổn định
        auto pos = std::upper_bound(a.begin(), a.begin() + i, key);
        std::move_backward(pos, a.begin() + i, a.begin() + i + 1);
        *pos = key;
    }
}

int main() {
    std::vector<int> demo = {12, 11, 13, 5, 6};
    insertion_sort(demo);
    std::cout << "Insertion Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 rng(3);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(rng() % 60);
        for (int &x : a) x = static_cast<int>(rng() % 40) - 20;
        std::vector<int> expected = a, b = a;
        std::sort(expected.begin(), expected.end());
        insertion_sort(a);
        binary_insertion_sort(b);
        assert(a == expected && b == expected);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
