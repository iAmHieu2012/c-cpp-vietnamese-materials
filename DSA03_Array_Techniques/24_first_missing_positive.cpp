/**
 * @file 24_first_missing_positive.cpp
 * @brief Thuật toán 3.24 - Số nguyên dương nhỏ nhất bị thiếu, O(N) thời gian và O(1) bộ nhớ (Cyclic Sort).
 *
 * Đề bài    : Mảng số nguyên chưa sắp xếp (có số âm, số 0, số trùng). Tìm số nguyên dương nhỏ nhất
 *             KHÔNG có trong mảng.
 * Ý tưởng   : Đáp án luôn nằm trong [1, N + 1]. Dùng chính mảng làm bảng đánh dấu:
 *             đưa mỗi giá trị v thuộc [1, N] về đúng "nhà" của nó là vị trí v - 1 (bằng swap liên tục).
 *             Sau đó vị trí i đầu tiên có a[i] != i + 1 cho đáp án i + 1.
 *             Mỗi swap đặt đúng chỗ ít nhất 1 phần tử -> tổng số swap <= N.
 * Bẫy       : Điều kiện a[a[i] - 1] != a[i] (không phải a[i] != i + 1) để tránh lặp vô hạn khi có số trùng.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ (sửa mảng đầu vào)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 24_first_missing_positive.cpp -o first_missing_positive
 */

#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <utility>
#include <vector>

int first_missing_positive(std::vector<int> a) {
    const int n = static_cast<int>(a.size());
    for (int i = 0; i < n; ++i) {
        while (a[i] >= 1 && a[i] <= n && a[a[i] - 1] != a[i]) std::swap(a[i], a[a[i] - 1]);
    }
    for (int i = 0; i < n; ++i) if (a[i] != i + 1) return i + 1;
    return n + 1;
}

int main() {
    std::cout << "{3, 4, -1, 1} -> " << first_missing_positive({3, 4, -1, 1}) << '\n';
    assert(first_missing_positive({3, 4, -1, 1}) == 2);
    assert(first_missing_positive({1, 2, 0}) == 3);
    assert(first_missing_positive({7, 8, 9, 11, 12}) == 1);
    assert(first_missing_positive({1, 1}) == 2);
    assert(first_missing_positive({}) == 1);

    std::mt19937 rng(64);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 20);
        for (int &x : v) x = static_cast<int>(rng() % 25) - 5;
        std::set<int> s(v.begin(), v.end());
        int expected = 1;
        while (s.count(expected)) ++expected;
        assert(first_missing_positive(v) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
