/**
 * @file 21_segment_intersection.cpp
 * @brief Thuật toán 12.21 - Hai đoạn thẳng có cắt nhau không (xử lý đủ trường hợp thẳng hàng, chạm đầu mút) và giao điểm.
 *
 * Đề bài    : Đoạn P1P2 và Q1Q2 có điểm chung không? Nếu cắt nhau tại một điểm, tìm giao điểm.
 * Ý tưởng   : Hai đoạn cắt nhau "thật sự" khi Q1, Q2 nằm KHÁC PHÍA đường P1P2 VÀ P1, P2 nằm khác phía đường Q1Q2
 *             (dùng orientation ở bài 20).
 *             Trường hợp biên: một orientation bằng 0 (thẳng hàng) -> kiểm tra điểm đó có nằm TRONG đoạn kia
 *             (trong hình chữ nhật bao) không. Thiếu bước này sẽ sai khi chạm đầu mút hoặc hai đoạn chồng nhau.
 *             Giao điểm: P = P1 + t (P2 - P1), t = cross(Q1 - P1, Q2 - Q1) / cross(P2 - P1, Q2 - Q1).
 * Độ phức tạp: O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 21_segment_intersection.cpp -o segment_intersection
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <random>
#include <utility>

struct Point {
    long long x, y;
};

static long long cross(Point o, Point a, Point b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static int sgn(long long v) { return (v > 0) - (v < 0); }
static bool on_segment(Point p, Point a, Point b) { // p thẳng hàng với a, b; kiểm tra nằm trong hình chữ nhật bao
    return std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x) && std::min(a.y, b.y) <= p.y && p.y <= std::max(a.y, b.y);
}

bool segments_intersect(Point p1, Point p2, Point q1, Point q2) {
    int d1 = sgn(cross(p1, p2, q1)), d2 = sgn(cross(p1, p2, q2));
    int d3 = sgn(cross(q1, q2, p1)), d4 = sgn(cross(q1, q2, p2));
    if (d1 * d2 < 0 && d3 * d4 < 0) return true; // Cắt nhau thật sự
    if (d1 == 0 && on_segment(q1, p1, p2)) return true;
    if (d2 == 0 && on_segment(q2, p1, p2)) return true;
    if (d3 == 0 && on_segment(p1, q1, q2)) return true;
    if (d4 == 0 && on_segment(p2, q1, q2)) return true;
    return false;
}

// Giao điểm của hai ĐƯỜNG THẲNG (giả sử không song song)
std::pair<double, double> line_intersection(Point p1, Point p2, Point q1, Point q2) {
    double rx = static_cast<double>(p2.x - p1.x), ry = static_cast<double>(p2.y - p1.y);
    double sx = static_cast<double>(q2.x - q1.x), sy = static_cast<double>(q2.y - q1.y);
    double t = ((q1.x - p1.x) * sy - (q1.y - p1.y) * sx) / (rx * sy - ry * sx);
    return {p1.x + t * rx, p1.y + t * ry};
}

int main() {
    std::cout << "(0,0)-(4,4) va (0,4)-(4,0) cat nhau? " << segments_intersect({0, 0}, {4, 4}, {0, 4}, {4, 0});
    auto [x, y] = line_intersection({0, 0}, {4, 4}, {0, 4}, {4, 0});
    std::cout << " tai (" << x << ", " << y << ")\n";
    assert(std::fabs(x - 2) < 1e-12 && std::fabs(y - 2) < 1e-12);
    assert(segments_intersect({0, 0}, {2, 0}, {2, 0}, {3, 5}));   // Chạm đầu mút
    assert(segments_intersect({0, 0}, {4, 0}, {2, 0}, {6, 0}));   // Thẳng hàng, chồng nhau
    assert(!segments_intersect({0, 0}, {1, 0}, {2, 0}, {3, 0}));  // Thẳng hàng, rời nhau
    assert(!segments_intersect({0, 0}, {1, 1}, {1, 0}, {2, -1})); // Song song kiểu khác

    // Đối chiếu: lấy mẫu dày các điểm nguyên trên hai đoạn (đoạn ngắn, tọa độ nhỏ)
    std::mt19937 rng(621);
    for (int t = 0; t < 20000; ++t) {
        Point a{static_cast<long long>(rng() % 7), static_cast<long long>(rng() % 7)}, b{static_cast<long long>(rng() % 7), static_cast<long long>(rng() % 7)};
        Point c{static_cast<long long>(rng() % 7), static_cast<long long>(rng() % 7)}, d{static_cast<long long>(rng() % 7), static_cast<long long>(rng() % 7)};
        // Tham số hóa chính xác bằng số hữu tỉ: kiểm tra mọi t = i / 840 trên đoạn ab có nằm trên cd không
        bool brute = false;
        const long long S = 840;
        for (long long i = 0; i <= S && !brute; ++i) {
            long long px = a.x * (S - i) + b.x * i, py = a.y * (S - i) + b.y * i; // tọa độ nhân S
            Point P{px, py}, C{c.x * S, c.y * S}, D{d.x * S, d.y * S};
            brute = cross(C, D, P) == 0 && on_segment(P, C, D);
        }
        if (brute) assert(segments_intersect(a, b, c, d));
        // (Chiều ngược lại không kiểm được bằng lấy mẫu: giao điểm có thể có mẫu số không chia hết 840)
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
