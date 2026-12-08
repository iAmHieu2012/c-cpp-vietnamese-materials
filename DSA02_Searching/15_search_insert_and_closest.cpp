/**
 * @file 15_search_insert_and_closest.cpp
 * @brief Thuật toán 2.15 - Ứng dụng lower_bound: vị trí chèn, phần tử gần nhất và K phần tử gần nhất.
 *
 * Đề bài    : Cho mảng đã sắp xếp a và giá trị x:
 *             (a) Vị trí chèn x để mảng vẫn sắp xếp (Search Insert Position).
 *             (b) Phần tử gần x nhất (bằng khoảng cách thì lấy phần tử nhỏ hơn).
 *             (c) K phần tử gần x nhất, trả về theo thứ tự tăng dần.
 * Ý tưởng   : (a) chính là lower_bound. (b) so sánh hai ứng viên a[p-1] và a[p] quanh p = lower_bound.
 *             (c) Binary Search vị trí bắt đầu L của cửa sổ dài K trong [0, N-K]:
 *                 nếu x - a[mid] > a[mid+K] - x thì cửa sổ nên dịch sang phải.
 * Độ phức tạp: (a), (b) O(log N); (c) O(log(N - K) + K)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_search_insert_and_closest.cpp -o search_insert_and_closest
 */

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

int search_insert(const std::vector<int> &a, int x) {
    return static_cast<int>(std::lower_bound(a.begin(), a.end(), x) - a.begin());
}

int closest_value(const std::vector<int> &a, int x) {
    int p = search_insert(a, x);
    if (p == 0) return a[0];
    if (p == static_cast<int>(a.size())) return a.back();
    return (x - a[p - 1] <= a[p] - x) ? a[p - 1] : a[p];
}

std::vector<int> k_closest(const std::vector<int> &a, int k, int x) {
    int lo = 0, hi = static_cast<int>(a.size()) - k;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (x - a[mid] > a[mid + k] - x) lo = mid + 1;
        else hi = mid;
    }
    return std::vector<int>(a.begin() + lo, a.begin() + lo + k);
}

// Đối chiếu: sắp theo (khoảng cách, giá trị), lấy K phần tử đầu
static std::vector<int> brute_k_closest(std::vector<int> a, int k, int x) {
    std::stable_sort(a.begin(), a.end(), [x](int p, int q) {
        return std::abs(p - x) < std::abs(q - x) || (std::abs(p - x) == std::abs(q - x) && p < q);
    });
    std::vector<int> r(a.begin(), a.begin() + k);
    std::sort(r.begin(), r.end());
    return r;
}

int main() {
    std::vector<int> a = {1, 3, 5, 6};
    assert(search_insert(a, 5) == 2 && search_insert(a, 2) == 1 && search_insert(a, 7) == 4);
    assert(closest_value(a, 4) == 3 && closest_value(a, 100) == 6 && closest_value(a, -1) == 1);
    std::vector<int> b = {1, 2, 3, 4, 5};
    auto r = k_closest(b, 4, 3);
    std::cout << "4 phan tu gan 3 nhat: ";
    for (int v : r) std::cout << v << ' ';
    std::cout << '\n';
    assert(r == std::vector<int>({1, 2, 3, 4}));

    std::mt19937 rng(36);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(1 + rng() % 30);
        for (int &y : v) y = static_cast<int>(rng() % 50);
        std::sort(v.begin(), v.end());
        int k = 1 + static_cast<int>(rng() % v.size()), x = static_cast<int>(rng() % 60) - 5;
        // Khi có phần tử trùng, nhiều đáp án đúng có thể khác vị trí nhưng cùng tập giá trị
        assert(k_closest(v, k, x) == brute_k_closest(v, k, x));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
