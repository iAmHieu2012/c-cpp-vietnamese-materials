/**
 * @file 04_search_rotated_array.cpp
 * @brief Thuật toán 2.4 - Tìm kiếm trong mảng sắp xếp bị xoay (Rotated Sorted Array) và tìm điểm xoay.
 *
 * Đề bài    : Mảng tăng dần các phần tử PHÂN BIỆT bị xoay tại một điểm chưa biết,
 *             ví dụ [4,5,6,7,0,1,2]. (a) Tìm vị trí target. (b) Tìm phần tử nhỏ nhất.
 * Ý tưởng   : Với mọi mid, ít nhất MỘT nửa [lo, mid] hoặc [mid, hi] là đoạn tăng dần.
 *             Xác định nửa tăng dần (so a[lo] với a[mid]), kiểm tra target có nằm trong nửa đó không
 *             để biết nên bỏ nửa nào.
 *             Tìm min: so a[mid] với a[hi]; nếu a[mid] > a[hi] thì điểm xoay nằm bên phải mid.
 * Độ phức tạp: O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_search_rotated_array.cpp -o search_rotated_array
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

int search_rotated(const std::vector<int> &a, int target) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[lo] <= a[mid]) { // Nửa trái [lo, mid] tăng dần
            if (a[lo] <= target && target < a[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {               // Nửa phải [mid, hi] tăng dần
            if (a[mid] < target && target <= a[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

int find_min_index(const std::vector<int> &a) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1; // Điểm xoay nằm sau mid
        else hi = mid;
    }
    return lo;
}

int main() {
    std::vector<int> a = {4, 5, 6, 7, 0, 1, 2};
    std::cout << "Vi tri cua 0: " << search_rotated(a, 0) << ", phan tu nho nhat o vi tri "
              << find_min_index(a) << '\n';
    assert(search_rotated(a, 0) == 4 && search_rotated(a, 3) == -1 && find_min_index(a) == 4);

    // Thử mọi độ dài và mọi cách xoay
    for (int n = 1; n <= 12; ++n) {
        std::vector<int> base(n);
        std::iota(base.begin(), base.end(), 0);
        for (auto &x : base) x *= 2; // 0, 2, 4, ... để có giá trị lẻ "không tồn tại"
        for (int r = 0; r < n; ++r) {
            std::vector<int> v = base;
            std::rotate(v.begin(), v.begin() + r, v.end());
            assert(v[find_min_index(v)] == 0);
            for (int target = -1; target <= 2 * n; ++target) {
                auto it = std::find(v.begin(), v.end(), target);
                int expected = it == v.end() ? -1 : static_cast<int>(it - v.begin());
                assert(search_rotated(v, target) == expected);
            }
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
