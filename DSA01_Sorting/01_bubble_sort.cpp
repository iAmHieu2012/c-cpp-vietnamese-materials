/**
 * @file 01_bubble_sort.cpp
 * @brief Thuật toán 1.1 - Bubble Sort (Sắp xếp nổi bọt).
 *
 * Đề bài    : Sắp xếp mảng số nguyên tăng dần.
 * Ý tưởng   : Duyệt nhiều lượt, mỗi lượt so sánh từng cặp kề nhau và đổi chỗ nếu sai thứ tự.
 *             Sau lượt thứ i, phần tử lớn thứ i đã "nổi" về đúng vị trí cuối mảng.
 *             Cờ `swapped` giúp dừng sớm nếu một lượt không đổi chỗ lần nào (mảng đã sắp xếp).
 * Độ phức tạp: Thời gian O(N^2), tốt nhất O(N) khi mảng đã sắp xếp | Bộ nhớ O(1) | Ổn định: Có
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_bubble_sort.cpp -o bubble_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

void bubble_sort(std::vector<int> &a) {
    const int n = static_cast<int>(a.size());
    for (int pass = 0; pass + 1 < n; ++pass) {
        bool swapped = false;
        // n - 1 - pass phần tử cuối đã đúng vị trí -> không cần xét lại
        for (int j = 0; j + 1 < n - pass; ++j) {
            if (a[j] > a[j + 1]) { // Dùng '>' (không phải '>=') để giữ tính ổn định
                std::swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; // Dừng sớm
    }
}

int main() {
    std::vector<int> demo = {5, 1, 4, 2, 8};
    bubble_sort(demo);
    std::cout << "Bubble Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    // Kiểm thử: so khớp với std::sort trên các mảng ngẫu nhiên và trường hợp biên
    std::mt19937 rng(42);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(rng() % 50);
        for (int &x : a) x = static_cast<int>(rng() % 100) - 50;
        std::vector<int> expected = a;
        std::sort(expected.begin(), expected.end());
        bubble_sort(a);
        assert(a == expected);
    }
    std::vector<int> empty;
    bubble_sort(empty);
    assert(empty.empty());

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
