/**
 * @file 20_cross_product_orientation.cpp
 * @brief Thuật toán 12.20 - Hình học tính toán cơ bản: vector, tích có hướng, hướng của ba điểm, khoảng cách điểm - đường thẳng.
 *
 * Đề bài    : Cho ba điểm A, B, C. C nằm bên trái, bên phải hay thẳng hàng với tia AB?
 * Ý tưởng   : Tích có hướng 2D cross(AB, AC) = (B.x - A.x)(C.y - A.y) - (B.y - A.y)(C.x - A.x).
 *             > 0: C bên TRÁI (ngược chiều kim đồng hồ), < 0: bên PHẢI, = 0: thẳng hàng.
 *             |cross| = 2 lần diện tích tam giác ABC. Đây là "viên gạch" của mọi thuật toán hình học
 *             (giao đoạn thẳng, bao lồi, điểm trong đa giác...).
 *             Dùng tọa độ NGUYÊN (long long) khi có thể để kết quả CHÍNH XÁC tuyệt đối; với double phải so sánh với epsilon.
 * Độ phức tạp: O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_cross_product_orientation.cpp -o orientation
 */

#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>

struct Point {
    long long x, y;
    Point operator-(const Point &o) const { return {x - o.x, y - o.y}; }
};

long long cross(const Point &a, const Point &b) { return a.x * b.y - a.y * b.x; }
long long dot(const Point &a, const Point &b) { return a.x * b.x + a.y * b.y; }

int orientation(const Point &a, const Point &b, const Point &c) { // 1: trái, -1: phải, 0: thẳng hàng
    long long v = cross(b - a, c - a);
    return (v > 0) - (v < 0);
}

double triangle_area(const Point &a, const Point &b, const Point &c) { return std::llabs(cross(b - a, c - a)) / 2.0; }

double distance_point_line(const Point &p, const Point &a, const Point &b) { // khoảng cách từ p tới đường thẳng AB
    return std::abs(static_cast<double>(cross(b - a, p - a))) / std::sqrt(static_cast<double>(dot(b - a, b - a)));
}

int main() {
    Point A{0, 0}, B{4, 0};
    std::cout << "(2, 3) o ben " << (orientation(A, B, {2, 3}) > 0 ? "trai" : "phai") << " cua tia (0,0)->(4,0); dien tich tam giac = "
              << triangle_area(A, B, {2, 3}) << '\n';
    assert(orientation(A, B, {2, 3}) == 1 && orientation(A, B, {2, -1}) == -1 && orientation(A, B, {8, 0}) == 0);
    assert(triangle_area(A, B, {2, 3}) == 6.0 && std::fabs(distance_point_line({2, 3}, A, B) - 3.0) < 1e-12);
    assert(orientation({0, 0}, {1, 1}, {1000000000, 1000000000}) == 0); // Số nguyên: thẳng hàng tuyệt đối
    // Tính phản xứng: đổi chỗ B và C thì hướng đổi dấu
    for (long long x = -3; x <= 3; ++x)
        for (long long y = -3; y <= 3; ++y) assert(orientation(A, B, {x, y}) == -orientation(A, {x, y}, B));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
