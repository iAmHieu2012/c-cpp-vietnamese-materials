/**
 * @file 05_merge_sort.cpp
 * @brief Thuật toán 1.5 - Merge Sort: bản đệ quy Top-down và bản vòng lặp Bottom-up.
 *
 * Đề bài    : Sắp xếp mảng số nguyên tăng dần.
 * Ý tưởng   : Chia để trị (Divide & Conquer): chia đôi mảng, sắp xếp từng nửa, rồi TRỘN (merge)
 *             hai nửa đã sắp xếp bằng hai con trỏ.
 *             Bottom-up: trộn các đoạn độ dài 1, 2, 4, 8, ... -> không đệ quy, không lo tràn stack.
 * Độ phức tạp: Thời gian O(N log N) ở MỌI trường hợp | Bộ nhớ O(N) cho mảng tạm | Ổn định: Có
 * Ứng dụng  : std::stable_sort, sắp xếp danh sách liên kết, sắp xếp ngoài (External Sort) cho file lớn.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_merge_sort.cpp -o merge_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

// Trộn hai đoạn đã sắp xếp a[lo, mid) và a[mid, hi) vào tmp rồi chép ngược lại
static void merge(std::vector<int> &a, std::vector<int> &tmp, size_t lo, size_t mid, size_t hi) {
    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        // '<=' : khi bằng nhau lấy phần tử bên TRÁI trước -> ổn định
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    std::copy(tmp.begin() + lo, tmp.begin() + hi, a.begin() + lo);
}

static void merge_sort_rec(std::vector<int> &a, std::vector<int> &tmp, size_t lo, size_t hi) {
    if (hi - lo <= 1) return;
    size_t mid = lo + (hi - lo) / 2;
    merge_sort_rec(a, tmp, lo, mid);
    merge_sort_rec(a, tmp, mid, hi);
    if (a[mid - 1] <= a[mid]) return; // Tối ưu: hai nửa đã nối tiếp đúng thứ tự
    merge(a, tmp, lo, mid, hi);
}

void merge_sort_top_down(std::vector<int> &a) {
    std::vector<int> tmp(a.size()); // Cấp phát MỘT lần, dùng lại cho mọi lần merge
    merge_sort_rec(a, tmp, 0, a.size());
}

void merge_sort_bottom_up(std::vector<int> &a) {
    const size_t n = a.size();
    std::vector<int> tmp(n);
    for (size_t width = 1; width < n; width *= 2) {
        for (size_t lo = 0; lo + width < n; lo += 2 * width) {
            merge(a, tmp, lo, lo + width, std::min(lo + 2 * width, n));
        }
    }
}

int main() {
    std::vector<int> demo = {38, 27, 43, 3, 9, 82, 10};
    merge_sort_top_down(demo);
    std::cout << "Merge Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 rng(5);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(rng() % 300);
        for (int &x : a) x = static_cast<int>(rng() % 100) - 50;
        std::vector<int> expected = a, b = a;
        std::sort(expected.begin(), expected.end());
        merge_sort_top_down(a);
        merge_sort_bottom_up(b);
        assert(a == expected && b == expected);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
