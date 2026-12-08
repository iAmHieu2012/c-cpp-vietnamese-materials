/**
 * @file 17_next_greater_element.cpp
 * @brief Thuật toán 3.17 - Ngăn xếp đơn điệu (Monotonic Stack): phần tử lớn hơn kế tiếp, số ngày chờ ấm hơn.
 *
 * Đề bài    : (a) Với mỗi a[i], tìm phần tử đầu tiên BÊN PHẢI lớn hơn a[i] (không có thì -1).
 *             (b) Daily Temperatures: cần chờ bao nhiêu ngày để có nhiệt độ cao hơn hôm nay.
 *             (c) Mảng vòng tròn: phần tử bên phải được phép quay lại đầu mảng.
 * Ý tưởng   : Stack lưu chỉ số các phần tử CHƯA tìm được đáp án, giá trị giảm dần từ đáy lên đỉnh.
 *             Gặp a[i] lớn hơn đỉnh stack -> a[i] là đáp án của đỉnh, pop ra; lặp lại rồi push i.
 *             Mảng vòng: duyệt 2N bước với chỉ số i % N.
 * Độ phức tạp: O(N) vì mỗi chỉ số push/pop đúng một lần
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_next_greater_element.cpp -o next_greater_element
 */

#include <cassert>
#include <iostream>
#include <random>
#include <stack>
#include <vector>

std::vector<int> next_greater(const std::vector<int> &a, bool circular = false) {
    const size_t n = a.size();
    std::vector<int> res(n, -1);
    std::stack<size_t> st;
    for (size_t k = 0; k < (circular ? 2 * n : n); ++k) {
        size_t i = k % n;
        while (!st.empty() && a[st.top()] < a[i]) {
            res[st.top()] = a[i];
            st.pop();
        }
        if (k < n) st.push(i); // Vòng thứ hai chỉ dùng để trả lời, không push lại
    }
    return res;
}

std::vector<int> daily_temperatures(const std::vector<int> &t) {
    std::vector<int> wait(t.size(), 0);
    std::stack<size_t> st;
    for (size_t i = 0; i < t.size(); ++i) {
        while (!st.empty() && t[st.top()] < t[i]) {
            wait[st.top()] = static_cast<int>(i - st.top());
            st.pop();
        }
        st.push(i);
    }
    return wait;
}

int main() {
    auto r = next_greater({4, 5, 2, 25});
    std::cout << "Next greater cua {4, 5, 2, 25}: ";
    for (int x : r) std::cout << x << ' ';
    std::cout << '\n';
    assert(r == std::vector<int>({5, 25, 25, -1}));
    assert(next_greater({1, 2, 1}, true) == std::vector<int>({2, -1, 2}));
    assert(daily_temperatures({73, 74, 75, 71, 69, 72, 76, 73}) == std::vector<int>({1, 1, 4, 2, 1, 1, 0, 0}));

    std::mt19937 rng(57);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(1 + rng() % 30);
        for (int &x : v) x = static_cast<int>(rng() % 10);
        std::vector<int> e1(v.size(), -1), e2(v.size(), -1);
        for (size_t i = 0; i < v.size(); ++i) {
            for (size_t j = i + 1; j < v.size(); ++j) if (v[j] > v[i]) { e1[i] = v[j]; break; }
            for (size_t d = 1; d < v.size(); ++d) {
                size_t j = (i + d) % v.size();
                if (v[j] > v[i]) { e2[i] = v[j]; break; }
            }
        }
        assert(next_greater(v) == e1 && next_greater(v, true) == e2);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
