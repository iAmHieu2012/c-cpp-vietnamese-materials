/**
 * @file 24_point_in_polygon.cpp
 * @brief Thuật toán 12.24 - Điểm nằm trong/ngoài/trên biên đa giác: tia ray casting (đa giác bất kỳ) và đa giác lồi O(log N).
 *
 * Đề bài    : (a) Đa giác đơn bất kỳ (có thể lõm): điểm P nằm trong, ngoài hay trên cạnh?
 *             (b) Đa giác LỒI với rất nhiều truy vấn: trả lời O(log N) mỗi truy vấn.
 * Ý tưởng   : (a) Ray casting: bắn tia ngang từ P sang phải, đếm số cạnh bị cắt; LẺ = trong, CHẴN = ngoài.
 *                 Quy ước nửa mở (y1 <= P.y < y2 hoặc ngược lại) để tia đi qua đúng đỉnh không bị đếm hai lần.
 *                 Kiểm tra "trên cạnh" riêng trước (thẳng hàng + nằm trong đoạn).
 *             (b) Từ đỉnh 0, các đỉnh còn lại chia đa giác thành hình quạt tam giác; Binary Search tìm tam giác
 *                 (0, i, i+1) chứa hướng của P rồi kiểm tra P có ở bên trái cạnh (i, i+1) không.
 * Độ phức tạp: (a) O(N) | (b) O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 24_point_in_polygon.cpp -o point_in_polygon
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

struct Point {
    long long x, y;
};

static long long cross(const Point &o, const Point &a, const Point &b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static bool on_segment(const Point &p, const Point &a, const Point &b) {
    return cross(a, b, p) == 0 && std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x) &&
           std::min(a.y, b.y) <= p.y && p.y <= std::max(a.y, b.y);
}

enum Location { OUTSIDE = 0, INSIDE = 1, BOUNDARY = 2 };

Location locate(const std::vector<Point> &poly, const Point &p) {
    bool inside = false;
    for (size_t i = 0, n = poly.size(); i < n; ++i) {
        const Point &a = poly[i], &b = poly[(i + 1) % n];
        if (on_segment(p, a, b)) return BOUNDARY;
        if ((a.y <= p.y) != (b.y <= p.y)) { // Cạnh băng qua đường ngang y = p.y (nửa mở)
            // Giao điểm nằm bên phải p? So sánh bằng tích chéo để không cần chia
            long long c = cross(a, b, p);
            if ((b.y > a.y) ? c > 0 : c < 0) inside = !inside;
        }
    }
    return inside ? INSIDE : OUTSIDE;
}

// poly lồi, ngược chiều kim đồng hồ, không có 3 đỉnh thẳng hàng
Location locate_convex(const std::vector<Point> &poly, const Point &p) {
    size_t n = poly.size();
    if (cross(poly[0], poly[1], p) < 0 || cross(poly[0], poly[n - 1], p) > 0) return OUTSIDE;
    size_t lo = 1, hi = n - 1; // Tìm i lớn nhất có cross(0, i, p) >= 0
    while (hi - lo > 1) {
        size_t mid = (lo + hi) / 2;
        if (cross(poly[0], poly[mid], p) >= 0) lo = mid;
        else hi = mid;
    }
    long long c = cross(poly[lo], poly[lo + 1], p);
    if (c < 0) return OUTSIDE;
    if (c == 0 || (lo == 1 && cross(poly[0], poly[1], p) == 0) || (lo + 1 == n - 1 && cross(poly[0], poly[n - 1], p) == 0))
        return on_segment(p, poly[lo], poly[lo + 1]) || on_segment(p, poly[0], poly[1]) || on_segment(p, poly[0], poly[n - 1]) ? BOUNDARY : INSIDE;
    return INSIDE;
}

int main() {
    std::vector<Point> star = {{0, 0}, {6, 0}, {6, 6}, {3, 2}, {0, 6}}; // Đa giác lõm
    std::cout << "(3, 1): " << locate(star, {3, 1}) << ", (3, 4): " << locate(star, {3, 4}) << ", (6, 3): " << locate(star, {6, 3})
              << "  (1 = trong, 0 = ngoai, 2 = bien)\n";
    assert(locate(star, {3, 1}) == INSIDE && locate(star, {3, 4}) == OUTSIDE && locate(star, {6, 3}) == BOUNDARY);
    assert(locate(star, {1, 2}) == INSIDE && locate(star, {0, 6}) == BOUNDARY && locate(star, {-1, 0}) == OUTSIDE);

    std::vector<Point> hexagon = {{0, 0}, {4, 0}, {6, 3}, {4, 6}, {0, 6}, {-2, 3}};
    for (long long x = -4; x <= 8; ++x)
        for (long long y = -2; y <= 8; ++y) assert(locate_convex(hexagon, {x, y}) == locate(hexagon, {x, y}));

    // Hình "răng lược" lõm: hai khe hở phía trên
    std::vector<Point> comb = {{0, 0}, {8, 0}, {8, 4}, {6, 4}, {6, 1}, {4, 1}, {4, 4}, {2, 4}, {2, 1}, {0, 1}};
    assert(locate(comb, {5, 3}) == OUTSIDE && locate(comb, {7, 3}) == INSIDE && locate(comb, {3, 2}) == INSIDE);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
