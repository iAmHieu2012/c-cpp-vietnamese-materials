/**
 * @file 02_selection_sort.cpp
 * @brief Thuật toán 1.2 - Selection Sort (Sắp xếp chọn).
 *
 * Đề bài    : Sắp xếp mảng số nguyên tăng dần.
 * Ý tưởng   : Ở bước i, tìm phần tử nhỏ nhất trong đoạn [i, n) rồi đổi chỗ nó với a[i].
 *             Luôn thực hiện đúng n - 1 lần swap -> hữu ích khi thao tác GHI rất tốn kém (ví dụ bộ nhớ Flash).
 * Độ phức tạp: Thời gian O(N^2) ở mọi trường hợp | Bộ nhớ O(1)
 *             Ổn định: KHÔNG (lệnh swap xa có thể đảo thứ tự hai phần tử bằng nhau, xem test bên dưới)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_selection_sort.cpp -o selection_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

template <typename T, typename Less>
void selection_sort(std::vector<T> &a, Less less) {
    const int n = static_cast<int>(a.size());
    for (int i = 0; i + 1 < n; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < n; ++j) {
            if (less(a[j], a[min_idx])) min_idx = j;
        }
        if (min_idx != i) std::swap(a[i], a[min_idx]);
    }
}

int main() {
    std::vector<int> demo = {64, 25, 12, 22, 11};
    selection_sort(demo, std::less<int>());
    std::cout << "Selection Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 rng(7);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(rng() % 50);
        for (int &x : a) x = static_cast<int>(rng() % 30);
        std::vector<int> expected = a;
        std::sort(expected.begin(), expected.end());
        selection_sort(a, std::less<int>());
        assert(a == expected);
    }

    // Minh họa KHÔNG ổn định: sắp theo key, hai phần tử key = 2 bị đảo thứ tự ban đầu (A trước B)
    std::vector<std::pair<int, char>> items = {{2, 'A'}, {2, 'B'}, {1, 'C'}};
    selection_sort(items, [](const auto &x, const auto &y) { return x.first < y.first; });
    // Bước 0: min là (1,'C') ở vị trí 2 -> swap với (2,'A') => [(1,C), (2,B), (2,A)]
    assert(items[1].second == 'B' && items[2].second == 'A');
    std::cout << "Khong on dinh: (2,A) dung sau (2,B) sau khi sap xep\n";

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
