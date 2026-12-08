/**
 * @file 23_convex_hull.cpp
 * @brief Thuật toán 12.23 - Bao lồi (Convex Hull) bằng Andrew's Monotone Chain, O(N log N).
 *
 * Đề bài    : Cho N điểm, tìm đa giác lồi nhỏ nhất chứa tất cả (như căng một sợi dây thun quanh các cây đinh).
 * Ý tưởng   : Sắp điểm theo (x, y). Dựng nửa DƯỚI từ trái sang phải: mỗi điểm mới, trong khi hai điểm cuối của bao và
 *             điểm mới KHÔNG tạo thành rẽ trái (cross <= 0) thì bỏ điểm cuối. Dựng nửa TRÊN tương tự từ phải sang trái.
 *             Nối hai nửa -> các đỉnh theo chiều ngược kim đồng hồ, không có điểm thẳng hàng trên cạnh.
 *             Đơn giản và ít lỗi hơn Graham Scan (không cần sắp xếp theo góc).
 * Độ phức tạp: O(N log N) (do sắp xếp; phần dựng bao O(N))
 * Ứng dụng  : Phát hiện va chạm, cặp điểm xa nhất (Rotating Calipers), nhận dạng hình dạng.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 23_convex_hull.cpp -o convex_hull
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

struct Point {
    long long x, y;
    bool operator<(const Point &o) const { return x < o.x || (x == o.x && y < o.y); }
    bool operator==(const Point &o) const { return x == o.x && y == o.y; }
};

static long long cross(const Point &o, const Point &a, const Point &b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }

std::vector<Point> convex_hull(std::vector<Point> pts) {
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 2) return pts;
    std::vector<Point> hull(2 * pts.size());
    size_t k = 0;
    for (size_t i = 0; i < pts.size(); ++i) { // Nửa dưới
        while (k >= 2 && cross(hull[k - 2], hull[k - 1], pts[i]) <= 0) --k;
        hull[k++] = pts[i];
    }
    for (size_t i = pts.size() - 1, lower = k + 1; i-- > 0;) { // Nửa trên
        while (k >= lower && cross(hull[k - 2], hull[k - 1], pts[i]) <= 0) --k;
        hull[k++] = pts[i];
    }
    hull.resize(k - 1); // Điểm cuối trùng điểm đầu
    return hull;
}

int main() {
    std::vector<Point> pts = {{0, 0}, {1, 1}, {2, 2}, {2, 0}, {2, 4}, {3, 3}, {0, 4}, {1, 2}, {4, 2}};
    auto h = convex_hull(pts);
    std::cout << "Bao loi:";
    for (auto &p : h) std::cout << " (" << p.x << "," << p.y << ")";
    std::cout << '\n';
    assert(h.size() == 5);

    std::mt19937 rng(623);
    for (int t = 0; t < 300; ++t) {
        std::vector<Point> v(1 + rng() % 30);
        for (auto &p : v) p = {static_cast<long long>(rng() % 20), static_cast<long long>(rng() % 20)};
        auto hull = convex_hull(v);
        if (hull.size() < 3) continue;
        for (size_t i = 0; i < hull.size(); ++i) {
            const Point &a = hull[i], &b = hull[(i + 1) % hull.size()];
            assert(cross(a, b, hull[(i + 2) % hull.size()]) > 0); // Rẽ trái nghiêm ngặt: lồi, không thẳng hàng
            for (auto &p : v) assert(cross(a, b, p) >= 0);        // Mọi điểm nằm bên trái hoặc trên mọi cạnh
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
