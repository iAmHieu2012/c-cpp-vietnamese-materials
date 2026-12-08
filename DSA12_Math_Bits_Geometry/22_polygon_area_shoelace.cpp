/**
 * @file 22_polygon_area_shoelace.cpp
 * @brief Thuật toán 12.22 - Diện tích đa giác (công thức Shoelace / dây giày), chiều đỉnh, và định lý Pick.
 *
 * Đề bài    : (a) Diện tích đa giác đơn (không tự cắt) cho bởi các đỉnh theo thứ tự.
 *             (b) Đỉnh được liệt kê thuận hay ngược chiều kim đồng hồ?
 *             (c) Số điểm nguyên NẰM TRONG đa giác có đỉnh nguyên (định lý Pick).
 * Ý tưởng   : (a) 2A = |Σ (x_i * y_{i+1} - x_{i+1} * y_i)| - tổng tích có hướng các cạnh với gốc tọa độ.
 *             (b) Dấu của tổng: dương = ngược chiều kim đồng hồ (CCW), âm = thuận chiều (CW).
 *             (c) Pick: A = I + B/2 - 1, với B = số điểm nguyên trên biên = Σ gcd(|dx|, |dy|) của các cạnh.
 *                 -> I = A - B/2 + 1 = (2A - B + 2) / 2 (tính bằng số nguyên, không sai số).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 22_polygon_area_shoelace.cpp -o polygon_area
 */

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

struct Point {
    long long x, y;
};

long long twice_signed_area(const std::vector<Point> &p) {
    long long s = 0;
    for (size_t i = 0; i < p.size(); ++i) {
        const Point &a = p[i], &b = p[(i + 1) % p.size()];
        s += a.x * b.y - b.x * a.y;
    }
    return s;
}

double area(const std::vector<Point> &p) { return std::llabs(twice_signed_area(p)) / 2.0; }
bool is_counter_clockwise(const std::vector<Point> &p) { return twice_signed_area(p) > 0; }

long long boundary_points(const std::vector<Point> &p) {
    long long b = 0;
    for (size_t i = 0; i < p.size(); ++i) {
        const Point &a = p[i], &c = p[(i + 1) % p.size()];
        b += std::gcd(std::llabs(c.x - a.x), std::llabs(c.y - a.y));
    }
    return b;
}

long long interior_points(const std::vector<Point> &p) { return (std::llabs(twice_signed_area(p)) - boundary_points(p) + 2) / 2; }

int main() {
    std::vector<Point> l_shape = {{0, 0}, {4, 0}, {4, 2}, {2, 2}, {2, 4}, {0, 4}}; // Hình chữ L
    std::cout << "Dien tich hinh L = " << area(l_shape) << ", nguoc chieu kim dong ho? " << is_counter_clockwise(l_shape)
              << ", diem nguyen ben trong = " << interior_points(l_shape) << '\n';
    assert(area(l_shape) == 12.0 && is_counter_clockwise(l_shape));
    std::vector<Point> cw(l_shape.rbegin(), l_shape.rend());
    assert(!is_counter_clockwise(cw) && area(cw) == 12.0);

    // Kiểm chứng Pick: đếm trực tiếp điểm nguyên bên trong hình chữ L (lưới 0..4)
    long long inside = 0;
    for (long long x = 1; x < 4; ++x)
        for (long long y = 1; y < 4; ++y) inside += !(x >= 2 && y >= 2); // Điểm (x, y) nằm hẳn bên trong chữ L
    assert(interior_points(l_shape) == inside && inside == 5);
    std::vector<Point> tri = {{0, 0}, {10, 0}, {0, 10}};
    assert(area(tri) == 50.0 && boundary_points(tri) == 30 && interior_points(tri) == 36);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
