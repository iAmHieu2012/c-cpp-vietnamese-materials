/**
 * @file 03_difference_array.cpp
 * @brief Thuật toán 3.3 - Mảng hiệu (Difference Array): cộng một giá trị vào cả đoạn [l, r] trong O(1).
 *
 * Đề bài    : Mảng N phần tử ban đầu bằng 0, thực hiện Q thao tác "cộng v vào mọi phần tử của [l, r]",
 *             sau đó in mảng kết quả. Ví dụ: đặt phòng khách sạn, đếm số người ở mỗi ngày.
 * Ý tưởng   : Phép ngược của Prefix Sum. Lưu d[i] = a[i] - a[i-1]. Cộng v vào [l, r] chỉ làm thay đổi
 *             d[l] += v và d[r+1] -= v. Cuối cùng cộng dồn d để thu lại a.
 * Độ phức tạp: Mỗi cập nhật O(1), dựng lại mảng O(N) -> tổng O(N + Q) thay vì O(N * Q)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_difference_array.cpp -o difference_array
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class RangeAdder {
public:
    explicit RangeAdder(size_t n) : d_(n + 1, 0) {}
    void add(size_t l, size_t r, long long v) { d_[l] += v; d_[r + 1] -= v; }
    std::vector<long long> build() const {
        std::vector<long long> a(d_.size() - 1);
        long long run = 0;
        for (size_t i = 0; i < a.size(); ++i) a[i] = (run += d_[i]);
        return a;
    }

private:
    std::vector<long long> d_;
};

// Bài ứng dụng: các chuyến bay đặt chỗ [first, last, seats] (đánh số chuyến từ 1) -> số ghế mỗi chuyến
std::vector<long long> corp_flight_bookings(const std::vector<std::vector<int>> &bookings, int n) {
    RangeAdder ra(n);
    for (const auto &b : bookings) ra.add(b[0] - 1, b[1] - 1, b[2]);
    return ra.build();
}

int main() {
    auto seats = corp_flight_bookings({{1, 2, 10}, {2, 3, 20}, {2, 5, 25}}, 5);
    std::cout << "So ghe moi chuyen bay: ";
    for (long long s : seats) std::cout << s << ' ';
    std::cout << '\n';
    assert(seats == std::vector<long long>({10, 55, 45, 25, 25}));

    std::mt19937 rng(43);
    const size_t n = 50;
    RangeAdder ra(n);
    std::vector<long long> naive(n, 0);
    for (int t = 0; t < 300; ++t) {
        size_t l = rng() % n, r = rng() % n;
        if (l > r) std::swap(l, r);
        long long v = static_cast<long long>(rng() % 21) - 10;
        ra.add(l, r, v);
        for (size_t i = l; i <= r; ++i) naive[i] += v;
    }
    assert(ra.build() == naive);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
