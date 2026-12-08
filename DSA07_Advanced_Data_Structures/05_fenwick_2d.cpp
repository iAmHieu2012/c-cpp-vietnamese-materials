/**
 * @file 05_fenwick_2d.cpp
 * @brief Thuật toán 7.5 - Fenwick 2 chiều: cập nhật một ô và tổng hình chữ nhật con, O(log R * log C).
 *
 * Đề bài    : Ma trận R x C thay đổi liên tục (cộng giá trị vào một ô) và hỏi tổng hình chữ nhật.
 *             Prefix Sum 2D (nhóm 3 bài 2) phải dựng lại O(R * C) sau mỗi lần cập nhật.
 * Ý tưởng   : Fenwick lồng Fenwick: vòng ngoài nhảy theo hàng, vòng trong nhảy theo cột với cùng quy tắc lowbit.
 *             Tổng hình chữ nhật dùng bao hàm - loại trừ như Prefix Sum 2D.
 * Độ phức tạp: O(log R * log C) mỗi thao tác | O(R * C) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_fenwick_2d.cpp -o fenwick_2d
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class Fenwick2D {
public:
    Fenwick2D(int r, int c) : R_(r), C_(c), t_(r + 1, std::vector<long long>(c + 1, 0)) {}
    void add(int r, int c, long long v) { // đánh số từ 0
        for (int i = r + 1; i <= R_; i += i & -i)
            for (int j = c + 1; j <= C_; j += j & -j) t_[i][j] += v;
    }
    long long sum(int r1, int c1, int r2, int c2) const {
        return prefix(r2 + 1, c2 + 1) - prefix(r1, c2 + 1) - prefix(r2 + 1, c1) + prefix(r1, c1);
    }

private:
    long long prefix(int r, int c) const { // tổng [0, r) x [0, c)
        long long s = 0;
        for (int i = r; i > 0; i -= i & -i)
            for (int j = c; j > 0; j -= j & -j) s += t_[i][j];
        return s;
    }
    int R_, C_;
    std::vector<std::vector<long long>> t_;
};

int main() {
    Fenwick2D f(4, 5);
    f.add(1, 1, 5);
    f.add(2, 3, 7);
    f.add(3, 4, 1);
    std::cout << "Tong (1,1)-(2,3) = " << f.sum(1, 1, 2, 3) << '\n';
    assert(f.sum(1, 1, 2, 3) == 12 && f.sum(0, 0, 3, 4) == 13);

    std::mt19937 rng(175);
    const int R = 20, C = 15;
    std::vector<std::vector<long long>> a(R, std::vector<long long>(C, 0));
    Fenwick2D g(R, C);
    for (int op = 0; op < 5000; ++op) {
        if (rng() % 2) {
            int r = static_cast<int>(rng() % R), c = static_cast<int>(rng() % C);
            long long v = static_cast<long long>(rng() % 21) - 10;
            a[r][c] += v;
            g.add(r, c, v);
        } else {
            int r1 = static_cast<int>(rng() % R), r2 = static_cast<int>(rng() % R);
            int c1 = static_cast<int>(rng() % C), c2 = static_cast<int>(rng() % C);
            if (r1 > r2) std::swap(r1, r2);
            if (c1 > c2) std::swap(c1, c2);
            long long s = 0;
            for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) s += a[i][j];
            assert(g.sum(r1, c1, r2, c2) == s);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
