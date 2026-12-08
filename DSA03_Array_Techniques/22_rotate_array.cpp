/**
 * @file 22_rotate_array.cpp
 * @brief Thuật toán 3.22 - Xoay mảng sang phải K bước tại chỗ bằng 3 lần đảo ngược (Reversal Algorithm).
 *
 * Đề bài    : Xoay mảng sang phải K bước: [1,2,3,4,5,6,7], K = 3 -> [5,6,7,1,2,3,4]. Bộ nhớ O(1).
 * Ý tưởng   : Đảo cả mảng       -> [7,6,5,4,3,2,1]
 *             Đảo K phần tử đầu -> [5,6,7,4,3,2,1]
 *             Đảo phần còn lại  -> [5,6,7,1,2,3,4]
 *             Nhớ lấy K %= N vì xoay N bước thì về như cũ.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ (cách dùng mảng phụ cần O(N))
 *             STL có sẵn std::rotate (xoay TRÁI: phần tử ở middle lên đầu).
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 22_rotate_array.cpp -o rotate_array
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static void reverse_range(std::vector<int> &a, size_t l, size_t r) { // đảo [l, r)
    while (l + 1 < r) std::swap(a[l++], a[--r]);
}

void rotate_right(std::vector<int> &a, size_t k) {
    const size_t n = a.size();
    if (n == 0) return;
    k %= n;
    reverse_range(a, 0, n);
    reverse_range(a, 0, k);
    reverse_range(a, k, n);
}

int main() {
    std::vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    rotate_right(a, 3);
    std::cout << "Xoay phai 3 buoc: ";
    for (int x : a) std::cout << x << ' ';
    std::cout << '\n';
    assert(a == std::vector<int>({5, 6, 7, 1, 2, 3, 4}));

    std::mt19937 rng(62);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 20);
        for (int &x : v) x = static_cast<int>(rng() % 100);
        size_t k = rng() % 50;
        std::vector<int> expected = v;
        if (!v.empty()) std::rotate(expected.begin(), expected.end() - static_cast<long>(k % v.size()), expected.end());
        rotate_right(v, k);
        assert(v == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
