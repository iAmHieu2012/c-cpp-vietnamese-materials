/**
 * @file 13_kadane_max_subarray.cpp
 * @brief Thuật toán 3.13 - Thuật toán Kadane: tổng đoạn con liên tiếp lớn nhất (có truy vết vị trí).
 *
 * Đề bài    : Tìm đoạn con liên tiếp KHÁC RỖNG có tổng lớn nhất, in tổng và vị trí [l, r].
 * Ý tưởng   : cur = tổng lớn nhất của đoạn KẾT THÚC tại i. Hoặc nối tiếp đoạn trước (cur + a[i]),
 *             hoặc bắt đầu lại từ a[i] -> cur = max(a[i], cur + a[i]). Nói cách khác: nếu tổng tích lũy
 *             đã âm thì vứt bỏ vì nó chỉ kéo tổng phía sau xuống.
 *             Đây là quy hoạch động với bộ nhớ O(1).
 * Bẫy       : Khởi tạo best = a[0] (không phải 0), nếu không mảng toàn số âm sẽ trả về 0 sai.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_kadane_max_subarray.cpp -o kadane
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

struct Result {
    long long sum;
    size_t l, r;
};

Result kadane(const std::vector<int> &a) {
    Result best{a[0], 0, 0};
    long long cur = a[0];
    size_t start = 0;
    for (size_t i = 1; i < a.size(); ++i) {
        if (cur < 0) { cur = a[i]; start = i; } // Bắt đầu đoạn mới tại i
        else cur += a[i];
        if (cur > best.sum) best = {cur, start, i};
    }
    return best;
}

int main() {
    std::vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    Result r = kadane(a);
    std::cout << "Tong lon nhat = " << r.sum << " tai doan [" << r.l << ", " << r.r << "]\n";
    assert(r.sum == 6 && r.l == 3 && r.r == 6); // 4, -1, 2, 1
    assert(kadane({-3, -1, -2}).sum == -1);      // Toàn số âm

    std::mt19937 rng(53);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(1 + rng() % 30);
        for (int &x : v) x = static_cast<int>(rng() % 21) - 10;
        long long best = LLONG_MIN;
        for (size_t i = 0; i < v.size(); ++i) {
            long long s = 0;
            for (size_t j = i; j < v.size(); ++j) best = std::max(best, s += v[j]);
        }
        Result got = kadane(v);
        long long check = 0;
        for (size_t i = got.l; i <= got.r; ++i) check += v[i];
        assert(got.sum == best && check == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
