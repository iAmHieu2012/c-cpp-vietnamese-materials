/**
 * @file 12_tim_sort_simplified.cpp
 * @brief Thuật toán 1.12 - TimSort giản lược: Insertion Sort cho các "run" nhỏ + Merge các run.
 *
 * Đề bài    : Sắp xếp ổn định, thật nhanh với dữ liệu thực tế (thường đã sắp xếp một phần).
 * Ý tưởng   : TimSort (Python list.sort, Java Arrays.sort cho Object) kết hợp hai thuật toán:
 *             1) Chia mảng thành các khúc dài RUN = 32, sắp mỗi khúc bằng Insertion Sort (rất nhanh với mảng nhỏ).
 *             2) Trộn các khúc như Merge Sort Bottom-up: 32 -> 64 -> 128 -> ...
 *             TimSort thật còn phát hiện run tự nhiên (đoạn đã tăng/giảm sẵn), quy tắc ngăn xếp run
 *             và "galloping mode"; bản này chỉ giữ ý tưởng cốt lõi để dễ học.
 * Độ phức tạp: O(N log N) xấu nhất | Bộ nhớ O(N) | Ổn định: Có
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_tim_sort_simplified.cpp -o tim_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

constexpr size_t RUN = 32;

template <typename T, typename Less>
static void insertion_sort(std::vector<T> &a, size_t lo, size_t hi, Less less) { // [lo, hi)
    for (size_t i = lo + 1; i < hi; ++i) {
        T key = a[i];
        size_t j = i;
        while (j > lo && less(key, a[j - 1])) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}

template <typename T, typename Less>
void tim_sort(std::vector<T> &a, Less less) {
    const size_t n = a.size();
    for (size_t lo = 0; lo < n; lo += RUN) insertion_sort(a, lo, std::min(lo + RUN, n), less);

    std::vector<T> tmp(n);
    for (size_t width = RUN; width < n; width *= 2) {
        for (size_t lo = 0; lo + width < n; lo += 2 * width) {
            size_t mid = lo + width, hi = std::min(lo + 2 * width, n);
            // std::merge ổn định: khi bằng nhau lấy từ dãy thứ nhất trước
            std::merge(a.begin() + lo, a.begin() + mid, a.begin() + mid, a.begin() + hi, tmp.begin() + lo, less);
            std::copy(tmp.begin() + lo, tmp.begin() + hi, a.begin() + lo);
        }
    }
}

int main() {
    std::mt19937 rng(14);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> a(rng() % 1000);
        for (int &x : a) x = static_cast<int>(rng() % 500);
        std::vector<int> expected = a;
        std::sort(expected.begin(), expected.end());
        tim_sort(a, std::less<int>());
        assert(a == expected);
    }

    // Kiểm tra tính ổn định: sắp theo key, value là thứ tự ban đầu -> trong cùng key value phải tăng dần
    std::vector<std::pair<int, int>> items(5000);
    for (int i = 0; i < 5000; ++i) items[i] = {static_cast<int>(rng() % 10), i};
    tim_sort(items, [](const auto &x, const auto &y) { return x.first < y.first; });
    for (size_t i = 1; i < items.size(); ++i) {
        assert(items[i - 1].first < items[i].first ||
               (items[i - 1].first == items[i].first && items[i - 1].second < items[i].second));
    }
    std::cout << "TimSort: 5000 phan tu, on dinh\n";

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
