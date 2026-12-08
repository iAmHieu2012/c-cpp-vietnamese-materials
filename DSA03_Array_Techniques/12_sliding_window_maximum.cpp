/**
 * @file 12_sliding_window_maximum.cpp
 * @brief Thuật toán 3.12 - Giá trị lớn nhất của mọi cửa sổ độ dài K bằng hàng đợi đơn điệu (Monotonic Deque).
 *
 * Đề bài    : Với mỗi cửa sổ a[i..i+K-1], in phần tử lớn nhất.
 * Ý tưởng   : Deque lưu CHỈ SỐ, giá trị tương ứng GIẢM dần từ đầu tới cuối.
 *             - Khi thêm a[i]: bỏ các phần tử cuối nhỏ hơn hoặc bằng a[i] (chúng không bao giờ còn là max,
 *               vì a[i] vừa lớn hơn vừa ở lâu hơn trong cửa sổ).
 *             - Bỏ phần tử đầu nếu chỉ số đã ra khỏi cửa sổ.
 *             - Đầu deque luôn là max của cửa sổ hiện tại.
 * Độ phức tạp: O(N) vì mỗi chỉ số vào và ra deque tối đa một lần (thay vì O(N * K))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_sliding_window_maximum.cpp -o sliding_window_maximum
 */

#include <algorithm>
#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <vector>

std::vector<int> max_sliding_window(const std::vector<int> &a, size_t k) {
    std::deque<size_t> dq;
    std::vector<int> res;
    for (size_t i = 0; i < a.size(); ++i) {
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() + k <= i) dq.pop_front(); // Chỉ số dq.front() <= i - k đã ra khỏi cửa sổ
        if (i + 1 >= k) res.push_back(a[dq.front()]);
    }
    return res;
}

int main() {
    std::vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    auto r = max_sliding_window(a, 3);
    std::cout << "Max moi cua so do dai 3: ";
    for (int x : r) std::cout << x << ' ';
    std::cout << '\n';
    assert(r == std::vector<int>({3, 3, 5, 5, 6, 7}));

    std::mt19937 rng(52);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(1 + rng() % 40);
        for (int &x : v) x = static_cast<int>(rng() % 20);
        size_t k = 1 + rng() % v.size();
        std::vector<int> expected;
        for (size_t i = 0; i + k <= v.size(); ++i)
            expected.push_back(*std::max_element(v.begin() + i, v.begin() + i + k));
        assert(max_sliding_window(v, k) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
