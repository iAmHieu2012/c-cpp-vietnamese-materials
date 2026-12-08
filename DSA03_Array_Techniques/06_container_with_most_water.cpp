/**
 * @file 06_container_with_most_water.cpp
 * @brief Thuật toán 3.6 - Container With Most Water (Two Pointers từ hai đầu).
 *
 * Đề bài    : N cột cao h[i]. Chọn hai cột làm thành bể, lượng nước = min(h[i], h[j]) * (j - i). Tìm lớn nhất.
 * Ý tưởng   : Bắt đầu với hai cột ngoài cùng (chiều rộng lớn nhất). Luôn dịch cột THẤP hơn vào trong:
 *             giữ cột thấp mà dịch cột cao thì chiều rộng giảm, chiều cao vẫn bị chặn bởi cột thấp
 *             -> không bao giờ tốt hơn, nên loại cột thấp là an toàn.
 * Độ phức tạp: O(N) thay vì O(N^2) của cách thử mọi cặp
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_container_with_most_water.cpp -o container_with_most_water
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

long long max_area(const std::vector<int> &h) {
    int l = 0, r = static_cast<int>(h.size()) - 1;
    long long best = 0;
    while (l < r) {
        best = std::max(best, 1LL * std::min(h[l], h[r]) * (r - l));
        if (h[l] < h[r]) ++l;
        else --r;
    }
    return best;
}

int main() {
    std::vector<int> h = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    std::cout << "Luong nuoc lon nhat: " << max_area(h) << '\n';
    assert(max_area(h) == 49); // Cột 1 (cao 8) và cột 8 (cao 7): 7 * 7

    std::mt19937 rng(46);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 40);
        for (int &x : v) x = static_cast<int>(rng() % 50);
        long long best = 0;
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j)
                best = std::max(best, 1LL * std::min(v[i], v[j]) * static_cast<long long>(j - i));
        assert(max_area(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
