/**
 * @file 01_prefix_sum_1d.cpp
 * @brief Thuật toán 3.1 - Mảng cộng dồn 1 chiều (Prefix Sum): trả lời tổng đoạn [l, r] trong O(1).
 *
 * Đề bài    : Cho mảng N phần tử và Q truy vấn "tổng các phần tử từ l đến r". N, Q tới 10^5.
 * Ý tưởng   : pre[i] = a[0] + ... + a[i-1] (pre[0] = 0, mảng dài N + 1).
 *             Tổng đoạn [l, r] = pre[r + 1] - pre[l]. Dùng N + 1 phần tử giúp khỏi xét riêng l = 0.
 * Độ phức tạp: Tiền xử lý O(N), mỗi truy vấn O(1). Vét cạn tốn O(N * Q) = 10^10 -> quá chậm.
 * Lưu ý     : Dùng long long cho mảng cộng dồn vì tổng có thể vượt INT_MAX.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_prefix_sum_1d.cpp -o prefix_sum_1d
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

class PrefixSum {
public:
    explicit PrefixSum(const std::vector<int> &a) : pre_(a.size() + 1, 0) {
        for (size_t i = 0; i < a.size(); ++i) pre_[i + 1] = pre_[i] + a[i];
    }
    long long sum(size_t l, size_t r) const { return pre_[r + 1] - pre_[l]; } // [l, r] đóng

private:
    std::vector<long long> pre_;
};

int main() {
    std::vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    PrefixSum ps(a);
    std::cout << "Tong doan [2, 5] = " << ps.sum(2, 5) << '\n'; // 4 + 1 + 5 + 9 = 19
    assert(ps.sum(2, 5) == 19 && ps.sum(0, 7) == 31 && ps.sum(3, 3) == 1);

    std::vector<int> big(100000, 2000000000 / 100000 * 10); // tổng 2 * 10^10 > INT_MAX
    assert(PrefixSum(big).sum(0, 99999) == 20000000000LL);

    std::mt19937 rng(41);
    std::vector<int> v(200);
    for (int &x : v) x = static_cast<int>(rng() % 201) - 100;
    PrefixSum pv(v);
    for (int t = 0; t < 1000; ++t) {
        size_t l = rng() % 200, r = rng() % 200;
        if (l > r) std::swap(l, r);
        assert(pv.sum(l, r) == std::accumulate(v.begin() + l, v.begin() + r + 1, 0LL));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
