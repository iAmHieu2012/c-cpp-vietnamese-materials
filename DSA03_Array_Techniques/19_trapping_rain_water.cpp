/**
 * @file 19_trapping_rain_water.cpp
 * @brief Thuật toán 3.19 - Hứng nước mưa (Trapping Rain Water): Prefix max và Two Pointers.
 *
 * Đề bài    : N cột rộng 1, cao h[i]. Sau mưa, tổng lượng nước đọng lại giữa các cột là bao nhiêu?
 * Ý tưởng   : Nước trên cột i = min(cao nhất bên trái, cao nhất bên phải) - h[i].
 *             - Cách 1: tính trước mảng left_max và right_max -> O(N) bộ nhớ.
 *             - Cách 2 (Two Pointers): nếu left_max < right_max thì nước ở cột trái bị chặn bởi left_max
 *               (dù bên phải còn cột nào chưa xét, right_max thật chỉ có thể lớn hơn) -> chốt cột trái, tiến vào.
 * Độ phức tạp: O(N) thời gian | cách 2 chỉ dùng O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_trapping_rain_water.cpp -o trapping_rain_water
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long trap_prefix(const std::vector<int> &h) {
    const size_t n = h.size();
    if (n == 0) return 0;
    std::vector<int> lmax(n), rmax(n);
    lmax[0] = h[0];
    for (size_t i = 1; i < n; ++i) lmax[i] = std::max(lmax[i - 1], h[i]);
    rmax[n - 1] = h[n - 1];
    for (size_t i = n - 1; i-- > 0;) rmax[i] = std::max(rmax[i + 1], h[i]);
    long long water = 0;
    for (size_t i = 0; i < n; ++i) water += std::min(lmax[i], rmax[i]) - h[i];
    return water;
}

long long trap_two_pointers(const std::vector<int> &h) {
    int l = 0, r = static_cast<int>(h.size()) - 1, lmax = 0, rmax = 0;
    long long water = 0;
    while (l < r) {
        lmax = std::max(lmax, h[l]);
        rmax = std::max(rmax, h[r]);
        if (lmax < rmax) water += lmax - h[l++];
        else water += rmax - h[r--];
    }
    return water;
}

int main() {
    std::vector<int> h = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    std::cout << "Luong nuoc: " << trap_two_pointers(h) << '\n';
    assert(trap_prefix(h) == 6 && trap_two_pointers(h) == 6);
    assert(trap_two_pointers({4, 2, 0, 3, 2, 5}) == 9);

    std::mt19937 rng(59);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 30);
        for (int &x : v) x = static_cast<int>(rng() % 10);
        assert(trap_prefix(v) == trap_two_pointers(v));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
