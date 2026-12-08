/**
 * @file 16_fenwick_order_statistics.cpp
 * @brief Thuật toán 7.16 - Fenwick làm "tập hợp có thứ tự": thêm/xóa, hạng của x, phần tử nhỏ thứ K bằng Binary Lifting.
 *
 * Đề bài    : Tập hợp các số trong [0, MAXV) (có thể trùng), hỗ trợ: insert, erase, rank(x) = số phần tử < x,
 *             kth(k) = phần tử nhỏ thứ k (k từ 1). Đây là thứ std::set KHÔNG làm được trong O(log N).
 * Ý tưởng   : Fenwick đếm tần suất theo giá trị. rank(x) = prefix(x).
 *             kth(k): thay vì Binary Search bên ngoài (O(log^2)), "đi xuống" trên cây Fenwick:
 *             thử nhảy pos + 2^j từ bit cao xuống thấp; nếu t[pos + 2^j] < k thì nhận bước nhảy và trừ k.
 *             Cấu trúc cây Fenwick bảo đảm t[pos + 2^j] là tổng đúng của đoạn (pos, pos + 2^j].
 * Độ phức tạp: O(log MAXV) mỗi thao tác
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_fenwick_order_statistics.cpp -o fenwick_order_statistics
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class OrderedMultiset {
public:
    explicit OrderedMultiset(int max_value) : n_(max_value), t_(max_value + 1, 0) {
        LOG_ = 1;
        while ((1 << LOG_) <= n_) ++LOG_;
    }
    void insert(int x) { add(x + 1, 1); ++size_; }
    void erase(int x) { add(x + 1, -1); --size_; } // Giả sử x đang có trong tập
    int rank(int x) const { // số phần tử < x
        int s = 0;
        for (int i = x; i > 0; i -= i & -i) s += t_[i];
        return s;
    }
    int kth(int k) const { // phần tử nhỏ thứ k (1 <= k <= size)
        int pos = 0;
        for (int j = LOG_; j >= 0; --j) {
            int next = pos + (1 << j);
            if (next <= n_ && t_[next] < k) {
                pos = next;
                k -= t_[next];
            }
        }
        return pos; // pos + 1 là chỉ số Fenwick (từ 1) -> giá trị = pos
    }
    int size() const { return size_; }

private:
    void add(int i, int d) {
        for (; i <= n_; i += i & -i) t_[i] += d;
    }
    int n_, LOG_, size_ = 0;
    std::vector<int> t_;
};

int main() {
    OrderedMultiset s(100);
    for (int x : {50, 10, 30, 10, 70}) s.insert(x);
    std::cout << "Nho thu 3 = " << s.kth(3) << ", so phan tu < 40 = " << s.rank(40) << '\n';
    assert(s.kth(1) == 10 && s.kth(2) == 10 && s.kth(3) == 30 && s.kth(5) == 70 && s.rank(40) == 3);
    s.erase(10);
    assert(s.kth(2) == 30 && s.size() == 4);

    std::mt19937 rng(186);
    OrderedMultiset m(1000);
    std::vector<int> ref;
    for (int op = 0; op < 20000; ++op) {
        int kind = static_cast<int>(rng() % 4);
        if (kind == 0 || ref.empty()) {
            int x = static_cast<int>(rng() % 1000);
            m.insert(x);
            ref.insert(std::upper_bound(ref.begin(), ref.end(), x), x);
        } else if (kind == 1) {
            int x = ref[rng() % ref.size()];
            m.erase(x);
            ref.erase(std::lower_bound(ref.begin(), ref.end(), x));
        } else if (kind == 2) {
            int k = 1 + static_cast<int>(rng() % ref.size());
            assert(m.kth(k) == ref[k - 1]);
        } else {
            int x = static_cast<int>(rng() % 1001);
            assert(m.rank(x) == std::lower_bound(ref.begin(), ref.end(), x) - ref.begin());
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
