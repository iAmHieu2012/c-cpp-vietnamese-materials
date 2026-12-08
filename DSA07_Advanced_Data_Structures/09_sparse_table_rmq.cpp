/**
 * @file 09_sparse_table_rmq.cpp
 * @brief Thuật toán 7.9 - Sparse Table: truy vấn min đoạn (RMQ) trong O(1) trên mảng KHÔNG thay đổi.
 *
 * Đề bài    : Mảng tĩnh N phần tử, rất nhiều truy vấn min(l, r).
 * Ý tưởng   : st[k][i] = min của đoạn [i, i + 2^k). Dựng: st[k][i] = min(st[k-1][i], st[k-1][i + 2^(k-1)]).
 *             Truy vấn [l, r]: lấy k = floor(log2(len)), hai đoạn dài 2^k bắt đầu tại l và kết thúc tại r
 *             PHỦ trọn [l, r] (có thể chồng nhau). Chồng nhau không sao vì min(x, x) = x
 *             -> chỉ dùng được O(1) cho phép "idempotent" (min, max, gcd, and, or), KHÔNG dùng được cho tổng.
 * Độ phức tạp: Dựng O(N log N) | truy vấn O(1) | không hỗ trợ cập nhật
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_sparse_table_rmq.cpp -o sparse_table_rmq
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class SparseTable {
public:
    explicit SparseTable(const std::vector<int> &a) {
        int n = static_cast<int>(a.size());
        lg_.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) lg_[i] = lg_[i / 2] + 1;
        st_.assign(lg_[n] + 1, std::vector<int>(n));
        st_[0] = a;
        for (int k = 1; k <= lg_[n]; ++k)
            for (int i = 0; i + (1 << k) <= n; ++i)
                st_[k][i] = std::min(st_[k - 1][i], st_[k - 1][i + (1 << (k - 1))]);
    }
    int query(int l, int r) const { // [l, r]
        int k = lg_[r - l + 1];
        return std::min(st_[k][l], st_[k][r - (1 << k) + 1]);
    }

private:
    std::vector<int> lg_;
    std::vector<std::vector<int>> st_;
};

int main() {
    std::vector<int> a = {7, 2, 3, 0, 5, 10, 3, 12, 18};
    SparseTable st(a);
    std::cout << "min[0, 4] = " << st.query(0, 4) << ", min[4, 7] = " << st.query(4, 7) << '\n';
    assert(st.query(0, 4) == 0 && st.query(4, 7) == 3 && st.query(7, 8) == 12);

    std::mt19937 rng(179);
    for (int t = 0; t < 50; ++t) {
        std::vector<int> v(1 + rng() % 200);
        for (int &x : v) x = static_cast<int>(rng() % 1000);
        SparseTable s(v);
        for (int q = 0; q < 300; ++q) {
            int l = static_cast<int>(rng() % v.size()), r = static_cast<int>(rng() % v.size());
            if (l > r) std::swap(l, r);
            assert(s.query(l, r) == *std::min_element(v.begin() + l, v.begin() + r + 1));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
