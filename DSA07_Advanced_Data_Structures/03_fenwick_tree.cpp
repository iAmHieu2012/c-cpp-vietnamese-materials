/**
 * @file 03_fenwick_tree.cpp
 * @brief Thuật toán 7.3 - Cây Fenwick (Binary Indexed Tree): cập nhật điểm và tổng tiền tố O(log N).
 *
 * Đề bài    : Mảng N phần tử, xen kẽ hai loại thao tác: add(i, delta) và sum(l, r). N, Q tới 10^5.
 *             Prefix Sum thường: truy vấn O(1) nhưng cập nhật O(N). Fenwick: cả hai O(log N).
 * Ý tưởng   : Đánh số từ 1. Ô t[i] lưu tổng đoạn (i - lowbit(i), i], với lowbit(i) = i & (-i) (bit 1 thấp nhất).
 *             - prefix(i): cộng t[i], rồi i -= lowbit(i) (bỏ bit thấp nhất) cho tới 0.
 *             - add(i, d): cộng d vào t[i], rồi i += lowbit(i) (lên ô "cha" bao trùm i).
 *             Mỗi vòng lặp xóa hoặc đẩy một bit -> tối đa log2(N) bước.
 * Độ phức tạp: O(log N) mỗi thao tác | O(N) bộ nhớ (ít hơn Segment Tree 2-4 lần, code ngắn hơn nhiều)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_fenwick_tree.cpp -o fenwick_tree
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class Fenwick {
public:
    explicit Fenwick(int n) : t_(n + 1, 0) {}
    // Dựng trong O(N) từ mảng có sẵn (đánh số từ 0)
    explicit Fenwick(const std::vector<long long> &a) : t_(a.size() + 1, 0) {
        int n = static_cast<int>(a.size());
        for (int i = 1; i <= n; ++i) {
            t_[i] += a[i - 1];
            int parent = i + (i & -i);
            if (parent <= n) t_[parent] += t_[i];
        }
    }
    void add(int i, long long delta) { // i đánh số từ 0
        for (++i; i < static_cast<int>(t_.size()); i += i & -i) t_[i] += delta;
    }
    long long prefix(int i) const { // tổng a[0..i)
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t_[i];
        return s;
    }
    long long sum(int l, int r) const { return prefix(r + 1) - prefix(l); } // [l, r]

private:
    std::vector<long long> t_;
};

int main() {
    Fenwick f(std::vector<long long>{3, 2, -1, 6, 5, 4, -3, 3, 7, 2, 3});
    std::cout << "Tong [3, 6] = " << f.sum(3, 6) << '\n';
    assert(f.sum(3, 6) == 12);
    f.add(4, 10);
    assert(f.sum(3, 6) == 22 && f.sum(0, 10) == 41); // Tổng ban đầu 31, cộng thêm 10

    std::mt19937 rng(173);
    const int n = 300;
    std::vector<long long> a(n, 0);
    Fenwick g(n);
    for (int op = 0; op < 20000; ++op) {
        if (rng() % 2) {
            int i = static_cast<int>(rng() % n);
            long long d = static_cast<long long>(rng() % 201) - 100;
            a[i] += d;
            g.add(i, d);
        } else {
            int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
            if (l > r) std::swap(l, r);
            long long s = 0;
            for (int i = l; i <= r; ++i) s += a[i];
            assert(g.sum(l, r) == s);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
