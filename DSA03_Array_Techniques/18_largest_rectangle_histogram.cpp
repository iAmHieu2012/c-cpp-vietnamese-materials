/**
 * @file 18_largest_rectangle_histogram.cpp
 * @brief Thuật toán 3.18 - Hình chữ nhật lớn nhất trong biểu đồ cột (Largest Rectangle in Histogram).
 *
 * Đề bài    : Biểu đồ N cột, rộng 1, cao h[i]. Tìm diện tích hình chữ nhật lớn nhất nằm trong biểu đồ.
 * Ý tưởng   : Với mỗi cột i làm CHIỀU CAO, hình chữ nhật mở rộng sang hai bên tới khi gặp cột thấp hơn.
 *             Stack đơn điệu TĂNG: khi cột i thấp hơn đỉnh stack, cột ở đỉnh không mở rộng sang phải
 *             được nữa -> pop và tính diện tích; biên trái chính là phần tử ngay dưới nó trong stack.
 *             Thêm cột cao 0 ở cuối để xả hết stack.
 * Độ phức tạp: O(N)
 * Ứng dụng  : Bước con của bài "hình chữ nhật toàn số 1 lớn nhất trong ma trận nhị phân" (xem nhóm DP).
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_largest_rectangle_histogram.cpp -o largest_rectangle
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <stack>
#include <vector>

long long largest_rectangle(const std::vector<int> &h) {
    std::stack<int> st; // chỉ số, chiều cao tăng dần
    long long best = 0;
    const int n = static_cast<int>(h.size());
    for (int i = 0; i <= n; ++i) {
        int cur = (i == n) ? 0 : h[i]; // Cột "lính canh" cao 0
        while (!st.empty() && h[st.top()] >= cur) {
            int height = h[st.top()];
            st.pop();
            int left = st.empty() ? -1 : st.top(); // Cột thấp hơn gần nhất bên trái
            best = std::max(best, 1LL * height * (i - left - 1));
        }
        st.push(i);
    }
    return best;
}

int main() {
    std::vector<int> h = {2, 1, 5, 6, 2, 3};
    std::cout << "Dien tich lon nhat: " << largest_rectangle(h) << '\n';
    assert(largest_rectangle(h) == 10); // Hai cột 5, 6 -> 5 * 2

    std::mt19937 rng(58);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 30);
        for (int &x : v) x = static_cast<int>(rng() % 10);
        long long best = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            int mn = v[i];
            for (size_t j = i; j < v.size(); ++j) {
                mn = std::min(mn, v[j]);
                best = std::max(best, 1LL * mn * static_cast<long long>(j - i + 1));
            }
        }
        assert(largest_rectangle(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
