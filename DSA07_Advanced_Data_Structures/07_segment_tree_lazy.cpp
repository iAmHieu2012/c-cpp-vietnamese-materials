/**
 * @file 07_segment_tree_lazy.cpp
 * @brief Thuật toán 7.7 - Segment Tree Lazy Propagation: cộng cả đoạn và hỏi tổng/min đoạn, đều O(log N).
 *
 * Đề bài    : range_add(l, r, v) và query_sum(l, r), query_min(l, r) trên mảng N phần tử.
 * Ý tưởng   : Cộng v vào đoạn [l, r] mà cập nhật từng lá sẽ tốn O(N). "Lười": khi một nút nằm TRỌN trong
 *             đoạn cần cộng, chỉ cập nhật giá trị của nút đó và ghi chú lazy[node] += v ("con của tôi còn nợ v"),
 *             không đi xuống tiếp. Lần sau có thao tác cần đi qua nút này thì mới đẩy (push) phần nợ xuống hai con.
 *             Mỗi nút lưu cả sum và min; cộng v vào đoạn dài len thì sum += v * len, min += v.
 * Độ phức tạp: O(log N) mỗi thao tác | 4N nút
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_segment_tree_lazy.cpp -o segment_tree_lazy
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

class LazySegTree {
public:
    explicit LazySegTree(const std::vector<long long> &a)
        : n_(static_cast<int>(a.size())), sum_(4 * a.size()), mn_(4 * a.size()), lazy_(4 * a.size(), 0) {
        build(1, 0, n_ - 1, a);
    }
    void range_add(int l, int r, long long v) { update(1, 0, n_ - 1, l, r, v); }
    long long query_sum(int l, int r) { return qsum(1, 0, n_ - 1, l, r); }
    long long query_min(int l, int r) { return qmin(1, 0, n_ - 1, l, r); }

private:
    void build(int node, int lo, int hi, const std::vector<long long> &a) {
        if (lo == hi) { sum_[node] = mn_[node] = a[lo]; return; }
        int mid = (lo + hi) / 2;
        build(2 * node, lo, mid, a);
        build(2 * node + 1, mid + 1, hi, a);
        pull(node);
    }
    void pull(int node) {
        sum_[node] = sum_[2 * node] + sum_[2 * node + 1];
        mn_[node] = std::min(mn_[2 * node], mn_[2 * node + 1]);
    }
    void apply(int node, int lo, int hi, long long v) {
        sum_[node] += v * (hi - lo + 1);
        mn_[node] += v;
        lazy_[node] += v;
    }
    void push(int node, int lo, int hi) { // Trả "nợ" cho hai con
        if (lazy_[node] == 0) return;
        int mid = (lo + hi) / 2;
        apply(2 * node, lo, mid, lazy_[node]);
        apply(2 * node + 1, mid + 1, hi, lazy_[node]);
        lazy_[node] = 0;
    }
    void update(int node, int lo, int hi, int l, int r, long long v) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { apply(node, lo, hi, v); return; } // Nằm trọn: dừng ở đây
        push(node, lo, hi);
        int mid = (lo + hi) / 2;
        update(2 * node, lo, mid, l, r, v);
        update(2 * node + 1, mid + 1, hi, l, r, v);
        pull(node);
    }
    long long qsum(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return sum_[node];
        push(node, lo, hi);
        int mid = (lo + hi) / 2;
        return qsum(2 * node, lo, mid, l, r) + qsum(2 * node + 1, mid + 1, hi, l, r);
    }
    long long qmin(int node, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return LLONG_MAX;
        if (l <= lo && hi <= r) return mn_[node];
        push(node, lo, hi);
        int mid = (lo + hi) / 2;
        return std::min(qmin(2 * node, lo, mid, l, r), qmin(2 * node + 1, mid + 1, hi, l, r));
    }
    int n_;
    std::vector<long long> sum_, mn_, lazy_;
};

int main() {
    LazySegTree st({1, 3, 5, 7, 9, 11});
    st.range_add(1, 4, 10);
    std::cout << "Sau khi cong 10 vao [1, 4]: sum[0, 5] = " << st.query_sum(0, 5)
              << ", min[1, 3] = " << st.query_min(1, 3) << '\n';
    assert(st.query_sum(0, 5) == 76 && st.query_min(1, 3) == 13 && st.query_min(0, 5) == 1);

    std::mt19937 rng(177);
    const int n = 123;
    std::vector<long long> a(n);
    for (auto &x : a) x = static_cast<long long>(rng() % 100);
    LazySegTree t(a);
    for (int op = 0; op < 20000; ++op) {
        int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
        if (l > r) std::swap(l, r);
        int kind = static_cast<int>(rng() % 3);
        if (kind == 0) {
            long long v = static_cast<long long>(rng() % 21) - 10;
            for (int i = l; i <= r; ++i) a[i] += v;
            t.range_add(l, r, v);
        } else if (kind == 1) {
            long long s = 0;
            for (int i = l; i <= r; ++i) s += a[i];
            assert(t.query_sum(l, r) == s);
        } else {
            assert(t.query_min(l, r) == *std::min_element(a.begin() + l, a.begin() + r + 1));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
