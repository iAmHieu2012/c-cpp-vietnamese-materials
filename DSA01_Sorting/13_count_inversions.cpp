/**
 * @file 13_count_inversions.cpp
 * @brief Thuật toán 1.13 - Đếm số cặp nghịch thế (Inversions) bằng Merge Sort.
 *
 * Đề bài    : Đếm số cặp (i, j) với i < j và a[i] > a[j]. Đây là "độ lộn xộn" của mảng,
 *             cũng chính là số lần swap mà Bubble Sort phải làm.
 * Ý tưởng   : Trong bước merge, khi lấy a[j] từ nửa PHẢI trước a[i] của nửa TRÁI, thì a[j] nhỏ hơn
 *             TẤT CẢ phần tử còn lại của nửa trái (mid - i phần tử) -> cộng mid - i vào kết quả.
 * Độ phức tạp: O(N log N) thay vì O(N^2) của cách duyệt mọi cặp | Bộ nhớ O(N)
 * Lưu ý     : Kết quả có thể tới N(N-1)/2 ~ 5 * 10^9 khi N = 10^5 -> phải dùng long long.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_count_inversions.cpp -o count_inversions
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static long long sort_count(std::vector<int> &a, std::vector<int> &tmp, size_t lo, size_t hi) {
    if (hi - lo <= 1) return 0;
    size_t mid = lo + (hi - lo) / 2;
    long long inv = sort_count(a, tmp, lo, mid) + sort_count(a, tmp, mid, hi);
    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            inv += static_cast<long long>(mid - i); // a[j] nhỏ hơn mọi phần tử a[i..mid)
            tmp[k++] = a[j++];
        }
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (k = lo; k < hi; ++k) a[k] = tmp[k];
    return inv;
}

long long count_inversions(std::vector<int> a) { // Nhận bản sao vì thuật toán sắp xếp lại mảng
    std::vector<int> tmp(a.size());
    return sort_count(a, tmp, 0, a.size());
}

static long long brute_force(const std::vector<int> &a) {
    long long cnt = 0;
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = i + 1; j < a.size(); ++j)
            if (a[i] > a[j]) ++cnt;
    return cnt;
}

int main() {
    std::vector<int> demo = {8, 4, 2, 1};
    std::cout << "So nghich the cua {8, 4, 2, 1} = " << count_inversions(demo) << '\n'; // 6
    assert(count_inversions(demo) == 6);
    assert(count_inversions({1, 2, 3}) == 0);
    assert(count_inversions({2, 2, 2}) == 0); // Bằng nhau không tính

    std::mt19937 rng(15);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(rng() % 200);
        for (int &x : a) x = static_cast<int>(rng() % 50);
        assert(count_inversions(a) == brute_force(a));
    }
    // Mảng giảm dần 100000 phần tử: N(N-1)/2 = 4 999 950 000 > INT_MAX
    std::vector<int> desc(100000);
    for (int i = 0; i < 100000; ++i) desc[i] = 100000 - i;
    assert(count_inversions(desc) == 4999950000LL);

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
