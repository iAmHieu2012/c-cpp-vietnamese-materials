/**
 * @file 04_fenwick_range_update.cpp
 * @brief Thuật toán 7.4 - Fenwick hai cây: cộng một giá trị vào CẢ ĐOẠN và hỏi tổng đoạn, đều O(log N).
 *
 * Đề bài    : Thao tác range_add(l, r, v) và range_sum(l, r).
 * Ý tưởng   : Dùng mảng hiệu d (nhóm 3, bài 3): range_add chỉ sửa d[l] += v, d[r+1] -= v.
 *             Tổng tiền tố a[1..x] = Σ_{i<=x} Σ_{j<=i} d[j] = (x + 1) * Σ d[j] - Σ j * d[j].
 *             -> Hai cây Fenwick: B1 lưu d[j], B2 lưu j * d[j].
 *             Biến thể đơn giản hơn: chỉ cần range_add + point_query thì một cây Fenwick trên d là đủ.
 * Độ phức tạp: O(log N) mỗi thao tác
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_fenwick_range_update.cpp -o fenwick_range_update
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class RangeFenwick {
public:
    explicit RangeFenwick(int n) : n_(n), b1_(n + 2, 0), b2_(n + 2, 0) {}
    void range_add(int l, int r, long long v) { // [l, r], đánh số từ 0
        add(l + 1, v);
        add(r + 2, -v);
    }
    long long range_sum(int l, int r) const { return prefix(r + 1) - prefix(l); }

private:
    void add(int i, long long v) {
        for (int j = i; j <= n_ + 1; j += j & -j) {
            b1_[j] += v;
            b2_[j] += v * i;
        }
    }
    long long prefix(int x) const { // tổng a[1..x]
        long long s1 = 0, s2 = 0;
        for (int j = x; j > 0; j -= j & -j) { s1 += b1_[j]; s2 += b2_[j]; }
        return (x + 1) * s1 - s2;
    }
    int n_;
    std::vector<long long> b1_, b2_;
};

int main() {
    RangeFenwick f(10);
    f.range_add(2, 5, 3);
    f.range_add(4, 8, 2);
    std::cout << "Tong [0, 9] = " << f.range_sum(0, 9) << ", tong [4, 5] = " << f.range_sum(4, 5) << '\n';
    assert(f.range_sum(0, 9) == 22 && f.range_sum(4, 5) == 10);

    std::mt19937 rng(174);
    const int n = 200;
    std::vector<long long> a(n, 0);
    RangeFenwick g(n);
    for (int op = 0; op < 20000; ++op) {
        int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
        if (l > r) std::swap(l, r);
        if (rng() % 2) {
            long long v = static_cast<long long>(rng() % 21) - 10;
            for (int i = l; i <= r; ++i) a[i] += v;
            g.range_add(l, r, v);
        } else {
            long long s = 0;
            for (int i = l; i <= r; ++i) s += a[i];
            assert(g.range_sum(l, r) == s);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
