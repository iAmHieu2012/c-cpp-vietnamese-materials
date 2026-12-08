/**
 * @file 14_quickselect.cpp
 * @brief Thuật toán 2.14 - Quickselect: tìm phần tử nhỏ thứ K trong mảng KHÔNG sắp xếp với O(N) trung bình.
 *
 * Đề bài    : Tìm phần tử nhỏ thứ K (K tính từ 0) mà không sắp xếp toàn bộ mảng.
 * Ý tưởng   : Phân hoạch như Quick Sort, nhưng chỉ ĐI TIẾP VÀO MỘT BÊN chứa vị trí K.
 *             Tổng công việc trung bình N + N/2 + N/4 + ... = 2N -> O(N).
 *             Dùng phân hoạch 3 ngăn để không suy biến khi có nhiều phần tử trùng.
 * Độ phức tạp: Trung bình O(N), xấu nhất O(N^2) (hiếm nhờ pivot ngẫu nhiên). Trong STL: std::nth_element.
 * Ứng dụng  : Trung vị, top-K, phân vị (percentile) p99 latency.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_quickselect.cpp -o quickselect
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static std::mt19937 rng(34);

int quickselect(std::vector<int> a, int k) { // Nhận bản sao vì thuật toán xáo trộn mảng
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (true) {
        int pivot = a[std::uniform_int_distribution<int>(lo, hi)(rng)];
        int lt = lo, i = lo, gt = hi; // [lo,lt) < pivot, [lt,gt] == pivot, (gt,hi] > pivot
        while (i <= gt) {
            if (a[i] < pivot) std::swap(a[lt++], a[i++]);
            else if (a[i] > pivot) std::swap(a[i], a[gt--]);
            else ++i;
        }
        if (k < lt) hi = lt - 1;
        else if (k > gt) lo = gt + 1;
        else return pivot; // k rơi vào ngăn giữa
    }
}

int main() {
    std::vector<int> a = {7, 10, 4, 3, 20, 15};
    std::cout << "Phan tu nho thu 3 (k = 2): " << quickselect(a, 2) << '\n';
    assert(quickselect(a, 2) == 7);

    std::vector<int> b = a;
    std::nth_element(b.begin(), b.begin() + 2, b.end()); // Bản STL
    assert(b[2] == 7);

    std::mt19937 gen(35);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(1 + gen() % 100);
        for (int &x : v) x = static_cast<int>(gen() % 20);
        std::vector<int> sorted = v;
        std::sort(sorted.begin(), sorted.end());
        int k = static_cast<int>(gen() % v.size());
        assert(quickselect(v, k) == sorted[k]);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
