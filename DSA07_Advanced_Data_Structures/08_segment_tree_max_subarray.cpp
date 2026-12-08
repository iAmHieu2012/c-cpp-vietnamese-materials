/**
 * @file 08_segment_tree_max_subarray.cpp
 * @brief Thuật toán 7.8 - Segment Tree với nút "nhiều thông tin": tổng đoạn con liên tiếp lớn nhất trong [l, r] có cập nhật.
 *
 * Đề bài    : Mảng thay đổi giá trị từng phần tử; hỏi "tổng đoạn con liên tiếp lớn nhất nằm trong [l, r]".
 *             (Kadane O(N) mỗi truy vấn là quá chậm khi có 10^5 truy vấn.)
 * Ý tưởng   : Mỗi nút lưu 4 giá trị của đoạn nó quản lý:
 *               sum  : tổng cả đoạn
 *               pref : tổng tiền tố lớn nhất   suf : tổng hậu tố lớn nhất   best : đáp án trong đoạn
 *             Ghép trái L và phải R:
 *               sum  = L.sum + R.sum
 *               pref = max(L.pref, L.sum + R.pref)     suf = max(R.suf, R.sum + L.suf)
 *               best = max(L.best, R.best, L.suf + R.pref)   (đoạn tốt nhất vắt qua điểm giữa)
 *             Kỹ thuật "thiết kế nút sao cho ghép được" mở rộng Segment Tree cho rất nhiều bài toán.
 * Độ phức tạp: O(log N) mỗi thao tác
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_segment_tree_max_subarray.cpp -o segment_tree_max_subarray
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

struct Info {
    long long sum, pref, suf, best;
};

static Info make_leaf(long long v) { return {v, v, v, v}; }
static Info merge(const Info &L, const Info &R) {
    return {L.sum + R.sum, std::max(L.pref, L.sum + R.pref), std::max(R.suf, R.sum + L.suf),
            std::max({L.best, R.best, L.suf + R.pref})};
}

class MaxSubarrayTree {
public:
    explicit MaxSubarrayTree(const std::vector<long long> &a) : n_(static_cast<int>(a.size())), t_(4 * a.size()) {
        build(1, 0, n_ - 1, a);
    }
    void set(int pos, long long v) { update(1, 0, n_ - 1, pos, v); }
    long long query(int l, int r) const { return ask(1, 0, n_ - 1, l, r).best; }

private:
    void build(int node, int lo, int hi, const std::vector<long long> &a) {
        if (lo == hi) { t_[node] = make_leaf(a[lo]); return; }
        int mid = (lo + hi) / 2;
        build(2 * node, lo, mid, a);
        build(2 * node + 1, mid + 1, hi, a);
        t_[node] = merge(t_[2 * node], t_[2 * node + 1]);
    }
    void update(int node, int lo, int hi, int pos, long long v) {
        if (lo == hi) { t_[node] = make_leaf(v); return; }
        int mid = (lo + hi) / 2;
        if (pos <= mid) update(2 * node, lo, mid, pos, v);
        else update(2 * node + 1, mid + 1, hi, pos, v);
        t_[node] = merge(t_[2 * node], t_[2 * node + 1]);
    }
    Info ask(int node, int lo, int hi, int l, int r) const {
        if (l <= lo && hi <= r) return t_[node];
        int mid = (lo + hi) / 2;
        if (r <= mid) return ask(2 * node, lo, mid, l, r);
        if (l > mid) return ask(2 * node + 1, mid + 1, hi, l, r);
        return merge(ask(2 * node, lo, mid, l, r), ask(2 * node + 1, mid + 1, hi, l, r)); // Không giao hoán!
    }
    int n_;
    std::vector<Info> t_;
};

int main() {
    std::vector<long long> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    MaxSubarrayTree t(a);
    std::cout << "Max subarray [0, 8] = " << t.query(0, 8) << ", [0, 3] = " << t.query(0, 3) << '\n';
    assert(t.query(0, 8) == 6 && t.query(0, 3) == 4 && t.query(7, 7) == -5);

    std::mt19937 rng(178);
    const int n = 80;
    std::vector<long long> v(n);
    for (auto &x : v) x = static_cast<long long>(rng() % 21) - 10;
    MaxSubarrayTree st(v);
    for (int op = 0; op < 5000; ++op) {
        int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
        if (rng() % 2) { v[l] = static_cast<long long>(rng() % 21) - 10; st.set(l, v[l]); continue; }
        if (l > r) std::swap(l, r);
        long long best = LLONG_MIN, cur = 0;
        for (int i = l; i <= r; ++i) { cur = std::max(v[i], cur + v[i]); best = std::max(best, cur); }
        assert(st.query(l, r) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
