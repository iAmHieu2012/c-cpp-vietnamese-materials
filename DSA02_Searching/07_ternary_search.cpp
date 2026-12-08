/**
 * @file 07_ternary_search.cpp
 * @brief Thuật toán 2.7 - Tìm kiếm tam phân (Ternary Search) cực trị của hàm đơn đỉnh (unimodal).
 *
 * Đề bài    : Hàm f tăng rồi giảm (có đúng một đỉnh) trên [lo, hi]. Tìm điểm cực đại.
 * Ý tưởng   : Lấy m1 = lo + (hi-lo)/3, m2 = hi - (hi-lo)/3. Nếu f(m1) < f(m2) thì đỉnh không thể nằm
 *             trong [lo, m1] -> bỏ 1/3 bên trái; ngược lại bỏ 1/3 bên phải.
 *             Trên miền SỐ NGUYÊN, thay bằng Binary Search trên vị từ f(m) < f(m + 1) (đang đi lên) -> gọn hơn.
 * Lưu ý     : Chỉ đúng khi hàm đơn đỉnh NGHIÊM NGẶT; nếu có đoạn bằng phẳng thì có thể sai.
 * Độ phức tạp: O(log N) lần gọi f
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_ternary_search.cpp -o ternary_search
 */

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <vector>

double ternary_max(const std::function<double(double)> &f, double lo, double hi) {
    for (int iter = 0; iter < 200; ++iter) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) lo = m1;
        else hi = m2;
    }
    return (lo + hi) / 2;
}

// Phiên bản số nguyên: đỉnh của mảng tăng nghiêm ngặt rồi giảm nghiêm ngặt (Bitonic array)
int bitonic_peak(const std::vector<int> &a) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < a[mid + 1]) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int main() {
    // Bài toán thực tế: hàng rào chu vi 20m, chiều rộng x -> diện tích x * (10 - x), lớn nhất khi x = 5
    auto area = [](double x) { return x * (10 - x); };
    double best = ternary_max(area, 0, 10);
    std::cout << "Dien tich lon nhat khi chieu rong = " << best << '\n';
    assert(std::fabs(best - 5.0) < 1e-6);

    auto g = [](double x) { return -(x - 1.234) * (x - 1.234) + 7; };
    assert(std::fabs(ternary_max(g, -100, 100) - 1.234) < 1e-6);

    std::vector<int> a = {1, 3, 8, 12, 4, 2};
    assert(bitonic_peak(a) == 3);
    assert(bitonic_peak({5, 4, 3}) == 0 && bitonic_peak({1, 2, 3}) == 2);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
