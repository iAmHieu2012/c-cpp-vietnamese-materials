/**
 * @file 15_persistent_segment_tree.cpp
 * @brief Thuật toán 7.15 - Persistent Segment Tree: phần tử nhỏ thứ K trong đoạn [l, r] của mảng tĩnh.
 *
 * Đề bài    : Mảng N phần tử, Q truy vấn "phần tử nhỏ thứ k trong a[l..r]" (k từ 1). Mỗi truy vấn O(log N).
 * Ý tưởng   : "Bền vững" (Persistent) = giữ lại MỌI phiên bản cũ sau khi cập nhật.
 *             Mỗi lần cập nhật chỉ thay đổi O(log N) nút trên đường từ gốc tới lá -> tạo bản sao các nút đó,
 *             còn lại DÙNG CHUNG với phiên bản trước. Mỗi phiên bản chỉ tốn thêm O(log N) bộ nhớ.
 *             Ở đây: cây đếm theo GIÁ TRỊ (đã nén); phiên bản i = cây sau khi thêm a[0..i).
 *             Số phần tử có giá trị trong một nhánh trong đoạn [l, r] = cnt(version r+1) - cnt(version l).
 *             Đi từ gốc: nếu số lượng bên trái >= k thì đi trái, ngược lại đi phải với k trừ đi.
 * Độ phức tạp: Dựng O(N log N) bộ nhớ và thời gian | truy vấn O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_persistent_segment_tree.cpp -o persistent_segment_tree
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class KthInRange {
    struct Node {
        int left = 0, right = 0, cnt = 0; // Chỉ số nút con trong pool_, 0 = nút rỗng dùng chung
    };

public:
    explicit KthInRange(const std::vector<int> &a) : vals_(a), pool_(1) {
        std::sort(vals_.begin(), vals_.end());
        vals_.erase(std::unique(vals_.begin(), vals_.end()), vals_.end());
        m_ = static_cast<int>(vals_.size());
        roots_.push_back(0);
        for (int x : a) {
            int r = static_cast<int>(std::lower_bound(vals_.begin(), vals_.end(), x) - vals_.begin());
            roots_.push_back(insert(roots_.back(), 0, m_ - 1, r));
        }
    }
    int kth(int l, int r, int k) const { // a[l..r], k từ 1
        int u = roots_[l], v = roots_[r + 1], lo = 0, hi = m_ - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            int left_cnt = pool_[pool_[v].left].cnt - pool_[pool_[u].left].cnt;
            if (k <= left_cnt) { u = pool_[u].left; v = pool_[v].left; hi = mid; }
            else { k -= left_cnt; u = pool_[u].right; v = pool_[v].right; lo = mid + 1; }
        }
        return vals_[lo];
    }
    size_t node_count() const { return pool_.size(); }

private:
    int insert(int prev, int lo, int hi, int pos) {
        int cur = static_cast<int>(pool_.size());
        pool_.push_back(pool_[prev]); // Sao chép nút cũ (có thể làm pool_ cấp phát lại -> dùng chỉ số, không dùng tham chiếu)
        ++pool_[cur].cnt;
        if (lo < hi) {
            int mid = (lo + hi) / 2;
            if (pos <= mid) { int c = insert(pool_[prev].left, lo, mid, pos); pool_[cur].left = c; }
            else { int c = insert(pool_[prev].right, mid + 1, hi, pos); pool_[cur].right = c; }
        }
        return cur;
    }
    std::vector<int> vals_;
    int m_ = 0;
    std::vector<Node> pool_;
    std::vector<int> roots_;
};

int main() {
    std::vector<int> a = {1, 5, 2, 6, 3, 7, 4};
    KthInRange t(a);
    std::cout << "Nho thu 3 trong a[1..5] = {5,2,6,3,7}: " << t.kth(1, 5, 3) << '\n';
    assert(t.kth(1, 5, 3) == 5 && t.kth(0, 6, 1) == 1 && t.kth(0, 6, 7) == 7 && t.kth(2, 2, 1) == 2);

    std::mt19937 rng(185);
    for (int test = 0; test < 30; ++test) {
        int n = 1 + static_cast<int>(rng() % 150);
        std::vector<int> v(n);
        for (int &x : v) x = static_cast<int>(rng() % 50) - 25;
        KthInRange kt(v);
        for (int q = 0; q < 200; ++q) {
            int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
            if (l > r) std::swap(l, r);
            int k = 1 + static_cast<int>(rng() % (r - l + 1));
            std::vector<int> seg(v.begin() + l, v.begin() + r + 1);
            std::nth_element(seg.begin(), seg.begin() + k - 1, seg.end());
            assert(kt.kth(l, r, k) == seg[k - 1]);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
