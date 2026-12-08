/**
 * @file 25_closest_pair_of_points.cpp
 * @brief Thuật toán 12.25 - Cặp điểm gần nhất (Closest Pair of Points) bằng Chia để trị O(N log N).
 *
 * Đề bài    : N điểm trên mặt phẳng (N tới 10^5). Tìm khoảng cách nhỏ nhất giữa hai điểm. Vét cạn O(N^2) quá chậm.
 * Ý tưởng   : Sắp theo x, chia đôi bằng đường thẳng đứng. d = min(đáp án hai nửa).
 *             Cặp tốt hơn (nếu có) phải vắt qua đường chia và nằm trong dải rộng 2d. Sắp các điểm trong dải theo y;
 *             mỗi điểm chỉ cần so với các điểm phía trên cách nó < d theo y - chứng minh được là tối đa 7 điểm
 *             (đóng gói hình vuông d x d). Trộn theo y kiểu Merge Sort để không sắp lại mỗi tầng -> O(N log N).
 *             So sánh bình phương khoảng cách bằng số nguyên để chính xác tuyệt đối.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 25_closest_pair_of_points.cpp -o closest_pair
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

struct Point {
    long long x, y;
};

static long long dist2(const Point &a, const Point &b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }

// pts[lo, hi) đã sắp theo x; sau khi trả về, đoạn này được sắp theo y
static long long solve(std::vector<Point> &pts, std::vector<Point> &buf, size_t lo, size_t hi) {
    if (hi - lo <= 3) {
        long long best = LLONG_MAX;
        for (size_t i = lo; i < hi; ++i)
            for (size_t j = i + 1; j < hi; ++j) best = std::min(best, dist2(pts[i], pts[j]));
        std::sort(pts.begin() + lo, pts.begin() + hi, [](const Point &a, const Point &b) { return a.y < b.y; });
        return best;
    }
    size_t mid = (lo + hi) / 2;
    long long mid_x = pts[mid].x;
    long long d = std::min(solve(pts, buf, lo, mid), solve(pts, buf, mid, hi));
    std::merge(pts.begin() + lo, pts.begin() + mid, pts.begin() + mid, pts.begin() + hi, buf.begin() + lo,
               [](const Point &a, const Point &b) { return a.y < b.y; });
    std::copy(buf.begin() + lo, buf.begin() + hi, pts.begin() + lo);
    std::vector<Point> strip;
    for (size_t i = lo; i < hi; ++i) {
        long long dx = pts[i].x - mid_x;
        if (dx * dx >= d) continue; // Ngoài dải
        for (size_t k = strip.size(); k-- > 0;) {
            long long dy = pts[i].y - strip[k].y;
            if (dy * dy >= d) break; // Các điểm còn lại trong dải còn xa hơn theo y
            d = std::min(d, dist2(pts[i], strip[k]));
        }
        strip.push_back(pts[i]);
    }
    return d;
}

long long closest_pair_dist2(std::vector<Point> pts) {
    std::sort(pts.begin(), pts.end(), [](const Point &a, const Point &b) { return a.x < b.x || (a.x == b.x && a.y < b.y); });
    std::vector<Point> buf(pts.size());
    return solve(pts, buf, 0, pts.size());
}

int main() {
    std::vector<Point> pts = {{2, 3}, {12, 30}, {40, 50}, {5, 1}, {12, 10}, {3, 4}};
    long long d2 = closest_pair_dist2(pts);
    std::cout << "Khoang cach nho nhat = " << std::sqrt(static_cast<double>(d2)) << " (giua (2,3) va (3,4))\n";
    assert(d2 == 2);

    std::mt19937 rng(625);
    for (int t = 0; t < 300; ++t) {
        std::vector<Point> v(2 + rng() % 60);
        for (auto &p : v) p = {static_cast<long long>(rng() % 1000) - 500, static_cast<long long>(rng() % 1000) - 500};
        long long brute = LLONG_MAX;
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j) brute = std::min(brute, dist2(v[i], v[j]));
        assert(closest_pair_dist2(v) == brute);
    }
    std::vector<Point> big(100000);
    for (auto &p : big) p = {static_cast<long long>(rng() % 1000000000), static_cast<long long>(rng() % 1000000000)};
    std::cout << "100000 diem ngau nhien: khoang cach gan nhat = " << std::sqrt(static_cast<double>(closest_pair_dist2(big))) << '\n';
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
