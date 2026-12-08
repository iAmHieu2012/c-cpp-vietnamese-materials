/**
 * @file 07_remove_duplicates_in_place.cpp
 * @brief Thuật toán 3.7 - Two Pointers cùng chiều (Fast & Slow): xóa trùng lặp / xóa phần tử tại chỗ.
 *
 * Đề bài    : (a) Mảng đã sắp xếp: xóa các phần tử trùng TẠI CHỖ, trả về độ dài mới.
 *             (b) Biến thể: mỗi giá trị được giữ tối đa 2 lần.
 *             (c) Dồn tất cả số 0 về cuối mảng, giữ nguyên thứ tự các số khác 0 (Move Zeroes).
 * Ý tưởng   : Con trỏ `write` (chậm) đánh dấu vị trí ghi tiếp theo của mảng kết quả,
 *             con trỏ `read` (nhanh) duyệt từng phần tử và quyết định có giữ lại không.
 *             Đây là cách std::unique và std::remove hoạt động.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_remove_duplicates_in_place.cpp -o remove_duplicates
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

size_t remove_duplicates(std::vector<int> &a) {
    if (a.empty()) return 0;
    size_t write = 1;
    for (size_t read = 1; read < a.size(); ++read) {
        if (a[read] != a[write - 1]) a[write++] = a[read];
    }
    return write;
}

// Tổng quát: giữ tối đa k bản sao. So với a[write - k] (phần tử cách k vị trí trong mảng KẾT QUẢ)
size_t remove_duplicates_keep_k(std::vector<int> &a, size_t k) {
    size_t write = 0;
    for (int x : a) {
        if (write < k || x != a[write - k]) a[write++] = x;
    }
    return write;
}

void move_zeroes(std::vector<int> &a) {
    size_t write = 0;
    for (size_t read = 0; read < a.size(); ++read) {
        if (a[read] != 0) std::swap(a[write++], a[read]);
    }
}

int main() {
    std::vector<int> a = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    size_t len = remove_duplicates(a);
    std::cout << "Sau khi xoa trung: ";
    for (size_t i = 0; i < len; ++i) std::cout << a[i] << ' ';
    std::cout << '\n';
    assert(len == 5 && std::vector<int>(a.begin(), a.begin() + 5) == std::vector<int>({0, 1, 2, 3, 4}));

    std::vector<int> b = {1, 1, 1, 2, 2, 3};
    size_t lb = remove_duplicates_keep_k(b, 2);
    assert(lb == 5 && std::vector<int>(b.begin(), b.begin() + 5) == std::vector<int>({1, 1, 2, 2, 3}));

    std::vector<int> z = {0, 1, 0, 3, 12};
    move_zeroes(z);
    assert(z == std::vector<int>({1, 3, 12, 0, 0}));

    std::mt19937 rng(47);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 40);
        for (int &x : v) x = static_cast<int>(rng() % 8);
        std::sort(v.begin(), v.end());
        std::vector<int> expected = v;
        expected.erase(std::unique(expected.begin(), expected.end()), expected.end());
        std::vector<int> w = v;
        size_t n1 = remove_duplicates(w);
        assert(std::vector<int>(w.begin(), w.begin() + n1) == expected);
        std::vector<int> u = v;
        assert(remove_duplicates_keep_k(u, 1) == expected.size());
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
