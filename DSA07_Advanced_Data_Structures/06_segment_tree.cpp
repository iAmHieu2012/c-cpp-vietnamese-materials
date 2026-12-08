/**
 * @file 06_segment_tree.cpp
 * @brief Thuật toán 7.6 - Segment Tree tổng quát (template theo phép kết hợp): gán điểm, truy vấn đoạn O(log N).
 *
 * Đề bài    : Mảng thay đổi liên tục; hỏi tổng / min / max / gcd của đoạn [l, r].
 *             Fenwick chỉ tiện cho phép có "phép ngược" (tổng: trừ được). Min/max không trừ được -> cần Segment Tree.
 * Ý tưởng   : Cây nhị phân đầy đủ, mỗi nút quản lý một đoạn, giá trị nút = combine(con trái, con phải).
 *             Bản từ dưới lên (bottom-up, kiểu "iterative"): lá ở t[n..2n), nút i có con 2i và 2i + 1.
 *             Truy vấn [l, r): hai con trỏ đi lên, lấy nút khi nó là con phải (l) / con trái (r).
 *             Phép combine cần có tính KẾT HỢP và phần tử đơn vị (identity): 0 cho tổng, +vô cực cho min...
 *             Nếu combine không giao hoán (ví dụ ghép chuỗi), phải giữ riêng kết quả bên trái và bên phải.
 * Độ phức tạp: Dựng O(N) | cập nhật và truy vấn O(log N) | bộ nhớ 2N
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_segment_tree.cpp -o segment_tree
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

template <typename T, typename Combine>
class SegmentTree {
public:
    SegmentTree(const std::vector<T> &a, T identity, Combine f)
        : n_(static_cast<int>(a.size())), id_(identity), f_(f), t_(2 * a.size(), identity) {
        for (int i = 0; i < n_; ++i) t_[n_ + i] = a[i];
        for (int i = n_ - 1; i > 0; --i) t_[i] = f_(t_[2 * i], t_[2 * i + 1]);
    }
    void set(int pos, T value) {
        for (t_[pos += n_] = value; pos > 1; pos /= 2) t_[pos / 2] = f_(t_[pos & ~1], t_[pos | 1]);
    }
    T query(int l, int r) const { // [l, r] đóng
        T left = id_, right = id_;
        for (l += n_, r += n_ + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) left = f_(left, t_[l++]);
            if (r & 1) right = f_(t_[--r], right);
        }
        return f_(left, right);
    }

private:
    int n_;
    T id_;
    Combine f_;
    std::vector<T> t_;
};

int main() {
    std::vector<long long> a = {5, 2, 8, 1, 9, 3, 7};
    auto mn = [](long long x, long long y) { return std::min(x, y); };
    SegmentTree<long long, decltype(mn)> st_min(a, LLONG_MAX, mn);
    SegmentTree<long long, std::plus<long long>> st_sum(a, 0, std::plus<long long>());
    std::cout << "min[1, 4] = " << st_min.query(1, 4) << ", sum[1, 4] = " << st_sum.query(1, 4) << '\n';
    assert(st_min.query(1, 4) == 1 && st_sum.query(1, 4) == 20);
    st_min.set(3, 10);
    assert(st_min.query(1, 4) == 2);

    auto g = [](long long x, long long y) { return std::gcd(x, y); };
    SegmentTree<long long, decltype(g)> st_gcd({12, 18, 24, 9}, 0, g); // gcd(0, x) = x
    assert(st_gcd.query(0, 2) == 6 && st_gcd.query(0, 3) == 3);

    std::mt19937 rng(176);
    const int n = 157; // N không phải lũy thừa của 2 vẫn chạy đúng
    std::vector<long long> v(n);
    for (auto &x : v) x = static_cast<long long>(rng() % 1000);
    auto mx = [](long long x, long long y) { return std::max(x, y); };
    SegmentTree<long long, decltype(mx)> st(v, LLONG_MIN, mx);
    for (int op = 0; op < 20000; ++op) {
        int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
        if (rng() % 2) { v[l] = static_cast<long long>(rng() % 1000); st.set(l, v[l]); }
        else {
            if (l > r) std::swap(l, r);
            assert(st.query(l, r) == *std::max_element(v.begin() + l, v.begin() + r + 1));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
