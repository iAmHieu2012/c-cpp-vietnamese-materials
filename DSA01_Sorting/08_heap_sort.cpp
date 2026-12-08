/**
 * @file 08_heap_sort.cpp
 * @brief Thuật toán 1.8 - Heap Sort (dùng Max-Heap ngay trên mảng).
 *
 * Đề bài    : Sắp xếp mảng số nguyên tăng dần, chỉ dùng O(1) bộ nhớ phụ và bảo đảm O(N log N).
 * Ý tưởng   : 1) Build Max-Heap từ dưới lên (sift_down các nút từ n/2 - 1 về 0) -> O(N).
 *             2) Lặp: đổi gốc (lớn nhất) với phần tử cuối vùng heap, thu nhỏ heap 1 ô, sift_down gốc.
 *             Con của nút i (đánh số từ 0) là 2i+1 và 2i+2.
 * Độ phức tạp: O(N log N) mọi trường hợp | Bộ nhớ O(1) | Ổn định: Không
 * Ứng dụng  : Là "lưới an toàn" của Introsort (std::sort) khi Quick Sort đệ quy quá sâu.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_heap_sort.cpp -o heap_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

// Đẩy a[i] xuống cho đến khi nó lớn hơn hoặc bằng cả hai con (trong vùng heap [0, n))
static void sift_down(std::vector<int> &a, size_t i, size_t n) {
    while (true) {
        size_t largest = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[largest]) largest = l;
        if (r < n && a[r] > a[largest]) largest = r;
        if (largest == i) return;
        std::swap(a[i], a[largest]);
        i = largest;
    }
}

void heap_sort(std::vector<int> &a) {
    const size_t n = a.size();
    for (size_t i = n / 2; i-- > 0;) sift_down(a, i, n); // Build heap: lá không cần sift
    for (size_t end = n; end > 1; --end) {
        std::swap(a[0], a[end - 1]); // Phần tử lớn nhất về cuối
        sift_down(a, 0, end - 1);
    }
}

int main() {
    std::vector<int> demo = {12, 11, 13, 5, 6, 7};
    heap_sort(demo);
    std::cout << "Heap Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 rng(8);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(rng() % 300);
        for (int &x : a) x = static_cast<int>(rng() % 200) - 100;
        std::vector<int> expected = a;
        std::sort(expected.begin(), expected.end());
        heap_sort(a);
        assert(a == expected);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
