/**
 * @file 10_sqrt_decomposition.cpp
 * @brief Thuật toán 7.10 - Chia căn (Sqrt Decomposition): cộng đoạn và tổng đoạn trong O(sqrt N).
 *
 * Đề bài    : range_add(l, r, v) và range_sum(l, r).
 * Ý tưởng   : Chia mảng thành các khối kích thước B ~ sqrt(N). Mỗi khối lưu tổng và một "lazy" chung.
 *             Một đoạn [l, r] = vài phần tử lẻ ở khối đầu + các khối NGUYÊN ở giữa + vài phần tử lẻ ở khối cuối.
 *             Khối nguyên xử lý O(1) qua tổng/lazy của khối; phần lẻ xử lý từng phần tử.
 *             -> Mỗi thao tác O(N/B + B) = O(sqrt N) khi B = sqrt N.
 *             Chậm hơn Segment Tree nhưng ý tưởng rất linh hoạt (dùng được khi phép toán khó "ghép" theo cây).
 * Độ phức tạp: O(sqrt N) mỗi thao tác
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_sqrt_decomposition.cpp -o sqrt_decomposition
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

class SqrtDecomposition {
public:
    explicit SqrtDecomposition(const std::vector<long long> &a)
        : a_(a), B_(std::max(1, static_cast<int>(std::sqrt(a.size())))),
          sum_((a.size() + B_ - 1) / B_, 0), lazy_(sum_.size(), 0) {
        for (size_t i = 0; i < a.size(); ++i) sum_[i / B_] += a[i];
    }
    void range_add(int l, int r, long long v) {
        int bl = l / B_, br = r / B_;
        if (bl == br) { for (int i = l; i <= r; ++i) { a_[i] += v; sum_[bl] += v; } return; }
        for (int i = l; i < (bl + 1) * B_; ++i) { a_[i] += v; sum_[bl] += v; }
        for (int b = bl + 1; b < br; ++b) lazy_[b] += v; // Khối nguyên: chỉ ghi lazy
        for (int i = br * B_; i <= r; ++i) { a_[i] += v; sum_[br] += v; }
    }
    long long range_sum(int l, int r) const {
        long long s = 0;
        int bl = l / B_, br = r / B_;
        if (bl == br) { for (int i = l; i <= r; ++i) s += a_[i] + lazy_[bl]; return s; }
        for (int i = l; i < (bl + 1) * B_; ++i) s += a_[i] + lazy_[bl];
        for (int b = bl + 1; b < br; ++b) s += sum_[b] + lazy_[b] * block_len(b);
        for (int i = br * B_; i <= r; ++i) s += a_[i] + lazy_[br];
        return s;
    }

private:
    long long block_len(int b) const { return std::min<long long>(B_, static_cast<long long>(a_.size()) - 1LL * b * B_); }
    std::vector<long long> a_;
    int B_;
    std::vector<long long> sum_, lazy_;
};

int main() {
    SqrtDecomposition sd({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
    sd.range_add(2, 8, 5);
    std::cout << "Tong [0, 9] sau khi cong 5 vao [2, 8] = " << sd.range_sum(0, 9) << '\n';
    assert(sd.range_sum(0, 9) == 90 && sd.range_sum(3, 3) == 9);

    std::mt19937 rng(180);
    for (int t = 0; t < 20; ++t) {
        int n = 1 + static_cast<int>(rng() % 150);
        std::vector<long long> a(n);
        for (auto &x : a) x = static_cast<long long>(rng() % 100);
        SqrtDecomposition s(a);
        for (int op = 0; op < 2000; ++op) {
            int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
            if (l > r) std::swap(l, r);
            if (rng() % 2) {
                long long v = static_cast<long long>(rng() % 21) - 10;
                for (int i = l; i <= r; ++i) a[i] += v;
                s.range_add(l, r, v);
            } else {
                long long e = 0;
                for (int i = l; i <= r; ++i) e += a[i];
                assert(s.range_sum(l, r) == e);
            }
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
