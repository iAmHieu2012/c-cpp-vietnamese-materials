/**
 * @file 02_prefix_sum_2d.cpp
 * @brief Thuật toán 3.2 - Mảng cộng dồn 2 chiều: tổng hình chữ nhật con trong O(1).
 *
 * Đề bài    : Ma trận R x C, nhiều truy vấn "tổng hình chữ nhật từ (r1, c1) tới (r2, c2)".
 * Ý tưởng   : P[i][j] = tổng hình chữ nhật [0, i) x [0, j). Theo nguyên lý bao hàm - loại trừ:
 *                 P[i+1][j+1] = a[i][j] + P[i][j+1] + P[i+1][j] - P[i][j]
 *                 sum(r1, c1, r2, c2) = P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1]
 *             (trừ hai dải thừa, cộng lại góc trên-trái bị trừ hai lần).
 * Độ phức tạp: Tiền xử lý O(R * C), truy vấn O(1)
 * Ứng dụng  : Xử lý ảnh (Integral Image trong nhận diện khuôn mặt Viola-Jones), bản đồ mật độ.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_prefix_sum_2d.cpp -o prefix_sum_2d
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class PrefixSum2D {
public:
    explicit PrefixSum2D(const std::vector<std::vector<int>> &a)
        : p_(a.size() + 1, std::vector<long long>(a.empty() ? 1 : a[0].size() + 1, 0)) {
        for (size_t i = 0; i < a.size(); ++i)
            for (size_t j = 0; j < a[i].size(); ++j)
                p_[i + 1][j + 1] = a[i][j] + p_[i][j + 1] + p_[i + 1][j] - p_[i][j];
    }
    long long sum(size_t r1, size_t c1, size_t r2, size_t c2) const {
        return p_[r2 + 1][c2 + 1] - p_[r1][c2 + 1] - p_[r2 + 1][c1] + p_[r1][c1];
    }

private:
    std::vector<std::vector<long long>> p_;
};

int main() {
    std::vector<std::vector<int>> a = {
        {3, 0, 1, 4, 2},
        {5, 6, 3, 2, 1},
        {1, 2, 0, 1, 5},
        {4, 1, 0, 1, 7},
    };
    PrefixSum2D ps(a);
    std::cout << "Tong hinh chu nhat (1,1)-(2,3) = " << ps.sum(1, 1, 2, 3) << '\n'; // 6+3+2+2+0+1 = 14
    assert(ps.sum(1, 1, 2, 3) == 14 && ps.sum(0, 0, 0, 0) == 3);

    std::mt19937 rng(42);
    int R = 15, C = 12;
    std::vector<std::vector<int>> m(R, std::vector<int>(C));
    for (auto &row : m) for (int &x : row) x = static_cast<int>(rng() % 21) - 10;
    PrefixSum2D pm(m);
    for (int t = 0; t < 500; ++t) {
        size_t r1 = rng() % R, r2 = rng() % R, c1 = rng() % C, c2 = rng() % C;
        if (r1 > r2) std::swap(r1, r2);
        if (c1 > c2) std::swap(c1, c2);
        long long s = 0;
        for (size_t i = r1; i <= r2; ++i) for (size_t j = c1; j <= c2; ++j) s += m[i][j];
        assert(pm.sum(r1, c1, r2, c2) == s);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
