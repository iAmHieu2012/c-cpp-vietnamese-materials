/**
 * @file 04_shell_sort.cpp
 * @brief Thuật toán 1.4 - Shell Sort (dãy bước nhảy Knuth: 1, 4, 13, 40, ...).
 *
 * Đề bài    : Sắp xếp mảng số nguyên tăng dần.
 * Ý tưởng   : Insertion Sort chậm vì mỗi lần chỉ dời phần tử 1 ô. Shell Sort chạy Insertion Sort
 *             trên các dãy con cách nhau `gap` ô để đưa phần tử đi xa nhanh, rồi giảm dần gap về 1.
 *             Lượt cuối (gap = 1) chính là Insertion Sort, nhưng lúc này mảng đã "gần sắp xếp" nên rất nhanh.
 * Độ phức tạp: Phụ thuộc dãy gap. Với dãy Knuth: xấu nhất O(N^1.5) | Bộ nhớ O(1) | Ổn định: Không
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_shell_sort.cpp -o shell_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

void shell_sort(std::vector<int> &a) {
    const size_t n = a.size();
    size_t gap = 1;
    while (gap < n / 3) gap = 3 * gap + 1; // Gap lớn nhất của dãy Knuth: (3^k - 1) / 2

    for (; gap >= 1; gap /= 3) {
        // Insertion Sort với bước nhảy gap
        for (size_t i = gap; i < n; ++i) {
            int key = a[i];
            size_t j = i;
            while (j >= gap && a[j - gap] > key) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = key;
        }
    }
}

int main() {
    std::vector<int> demo = {35, 33, 42, 10, 14, 19, 27, 44};
    shell_sort(demo);
    std::cout << "Shell Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 rng(11);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(rng() % 500);
        for (int &x : a) x = static_cast<int>(rng() % 1000);
        std::vector<int> expected = a;
        std::sort(expected.begin(), expected.end());
        shell_sort(a);
        assert(a == expected);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
