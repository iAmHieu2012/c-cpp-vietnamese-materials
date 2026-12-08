/**
 * @file 08_dutch_national_flag.cpp
 * @brief Thuật toán 3.8 - Bài toán Lá cờ Hà Lan (Sort Colors): sắp xếp mảng chỉ gồm 0, 1, 2 trong MỘT lượt.
 *
 * Đề bài    : Mảng chỉ chứa 0, 1, 2. Sắp xếp tại chỗ, chỉ duyệt một lần, không dùng Counting Sort.
 * Ý tưởng   : Ba con trỏ (Edsger Dijkstra): a[0, low) toàn 0, a[low, mid) toàn 1, a(high, n-1] toàn 2,
 *             a[mid, high] chưa xét.
 *             - a[mid] == 0: đổi với a[low], tăng cả low và mid.
 *             - a[mid] == 1: tăng mid.
 *             - a[mid] == 2: đổi với a[high], giảm high (KHÔNG tăng mid vì phần tử vừa đổi về chưa xét).
 *             Chính là phân hoạch 3 ngăn của 3-way Quick Sort.
 * Độ phức tạp: O(N) một lượt | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_dutch_national_flag.cpp -o dutch_national_flag
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

void sort_colors(std::vector<int> &a) {
    int low = 0, mid = 0, high = static_cast<int>(a.size()) - 1;
    while (mid <= high) {
        if (a[mid] == 0) std::swap(a[low++], a[mid++]);
        else if (a[mid] == 1) ++mid;
        else std::swap(a[mid], a[high--]);
    }
}

int main() {
    std::vector<int> a = {2, 0, 2, 1, 1, 0};
    sort_colors(a);
    std::cout << "Sau khi sap xep: ";
    for (int x : a) std::cout << x << ' ';
    std::cout << '\n';
    assert(a == std::vector<int>({0, 0, 1, 1, 2, 2}));

    std::mt19937 rng(48);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 50);
        for (int &x : v) x = static_cast<int>(rng() % 3);
        std::vector<int> expected = v;
        std::sort(expected.begin(), expected.end());
        sort_colors(v);
        assert(v == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
