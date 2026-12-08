/**
 * @file 03_monte_carlo_estimation.cpp
 * @brief Thuật toán 18.3 - Phương pháp Monte Carlo: ước lượng số π và diện tích hình phức tạp bằng điểm ngẫu nhiên.
 *
 * Đề bài    : (a) Ước lượng π. (b) Ước lượng diện tích phần giao của nhiều hình tròn (khó tính bằng công thức).
 * Ý tưởng   : Gieo N điểm đều trong một vùng đã biết diện tích S; tỉ lệ điểm rơi vào hình cần đo ≈ diện tích hình / S.
 *             (a) Điểm trong hình vuông [0,1]^2, rơi vào góc tư hình tròn bán kính 1 với xác suất π/4.
 *             Sai số giảm theo 1/sqrt(N): muốn thêm MỘT chữ số chính xác cần gấp 100 lần số điểm.
 *             Monte Carlo cho kết quả GẦN ĐÚNG với xác suất cao (khác Las Vegas: luôn đúng, thời gian ngẫu nhiên, như Quick Sort).
 * Độ phức tạp: O(N), sai số ~ O(1/sqrt N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 03_monte_carlo_estimation.cpp -o monte_carlo
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

double estimate_pi(long long samples, std::mt19937_64 &rng) {
    std::uniform_real_distribution<double> u(0.0, 1.0);
    long long inside = 0;
    for (long long i = 0; i < samples; ++i) {
        double x = u(rng), y = u(rng);
        inside += x * x + y * y <= 1.0;
    }
    return 4.0 * static_cast<double>(inside) / static_cast<double>(samples);
}

struct Circle {
    double x, y, r;
};

// Diện tích phần chung của MỌI hình tròn (gieo điểm trong hình chữ nhật bao của hình tròn đầu tiên)
double intersection_area(const std::vector<Circle> &cs, long long samples, std::mt19937_64 &rng) {
    const Circle &c0 = cs[0];
    std::uniform_real_distribution<double> ux(c0.x - c0.r, c0.x + c0.r), uy(c0.y - c0.r, c0.y + c0.r);
    long long inside = 0;
    for (long long i = 0; i < samples; ++i) {
        double x = ux(rng), y = uy(rng);
        bool all = true;
        for (const Circle &c : cs) all = all && (x - c.x) * (x - c.x) + (y - c.y) * (y - c.y) <= c.r * c.r;
        inside += all;
    }
    return 4.0 * c0.r * c0.r * static_cast<double>(inside) / static_cast<double>(samples);
}

int main() {
    std::mt19937_64 rng(1803);
    const double PI = std::acos(-1.0);
    for (long long n : {1000LL, 100000LL, 10000000LL}) {
        double est = estimate_pi(n, rng);
        std::cout << "N = " << n << ": pi ~ " << est << " (sai so " << std::fabs(est - PI) << ")\n";
    }
    assert(std::fabs(estimate_pi(10000000, rng) - PI) < 0.003);

    // Hai hình tròn bán kính 1, tâm cách nhau 1: diện tích giao = 2π/3 - sqrt(3)/2
    double exact = 2 * PI / 3 - std::sqrt(3.0) / 2;
    double est = intersection_area({{0, 0, 1}, {1, 0, 1}}, 4000000, rng);
    std::cout << "Dien tich giao hai hinh tron: uoc luong " << est << ", chinh xac " << exact << '\n';
    assert(std::fabs(est - exact) < 0.01);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
