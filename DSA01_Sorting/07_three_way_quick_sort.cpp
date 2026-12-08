/**
 * @file 07_three_way_quick_sort.cpp
 * @brief Thuật toán 1.7 - 3-way Quick Sort (phân hoạch Dijkstra: < pivot | == pivot | > pivot).
 *
 * Đề bài    : Sắp xếp mảng có RẤT NHIỀU phần tử trùng nhau (ví dụ điểm thi 0..10 của 1 triệu thí sinh).
 * Ý tưởng   : Quick Sort thường vẫn đệ quy vào các phần tử bằng pivot. Phân hoạch 3 ngăn gom tất cả
 *             phần tử == pivot vào giữa và KHÔNG xử lý chúng nữa.
 *             Bất biến: a[lo..lt) < pivot, a[lt..i) == pivot, a(gt..hi] > pivot, a[i..gt] chưa xét.
 * Độ phức tạp: O(N log N) trung bình; O(N * K) với K giá trị khác nhau (tiến về O(N) khi K nhỏ) | Ổn định: Không
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_three_way_quick_sort.cpp -o three_way_quick_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static std::mt19937 rng(1);

void quick_sort_3way(std::vector<int> &a, int lo, int hi) {
    if (lo >= hi) return;
    std::swap(a[lo], a[std::uniform_int_distribution<int>(lo, hi)(rng)]);
    int pivot = a[lo];
    int lt = lo, i = lo, gt = hi;
    while (i <= gt) {
        if (a[i] < pivot)      std::swap(a[lt++], a[i++]);
        else if (a[i] > pivot) std::swap(a[i], a[gt--]); // Không tăng i: phần tử mới đổi về chưa được xét
        else                   ++i;
    }
    quick_sort_3way(a, lo, lt - 1);
    quick_sort_3way(a, gt + 1, hi);
}

int main() {
    std::vector<int> demo = {4, 9, 4, 4, 1, 9, 4, 4, 9, 4, 4, 1, 4};
    quick_sort_3way(demo, 0, static_cast<int>(demo.size()) - 1);
    std::cout << "3-way Quick Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 gen(77);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(gen() % 300);
        for (int &x : a) x = static_cast<int>(gen() % 5);
        std::vector<int> expected = a;
        std::sort(expected.begin(), expected.end());
        quick_sort_3way(a, 0, static_cast<int>(a.size()) - 1);
        assert(a == expected);
    }
    // 1 triệu phần tử chỉ gồm giá trị 0..10: Quick Sort 2 ngăn kiểu Lomuto sẽ suy biến, 3 ngăn thì không
    std::vector<int> scores(1000000);
    for (int &x : scores) x = static_cast<int>(gen() % 11);
    quick_sort_3way(scores, 0, static_cast<int>(scores.size()) - 1);
    assert(std::is_sorted(scores.begin(), scores.end()));

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
