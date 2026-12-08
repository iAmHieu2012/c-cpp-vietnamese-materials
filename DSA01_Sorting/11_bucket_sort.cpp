/**
 * @file 11_bucket_sort.cpp
 * @brief Thuật toán 1.11 - Bucket Sort cho số thực phân bố đều trong [0, 1).
 *
 * Đề bài    : Sắp xếp N số thực trong [0, 1) (ví dụ kết quả của hàm random).
 * Ý tưởng   : Chia [0, 1) thành N "xô" bằng nhau, phần tử x rơi vào xô floor(x * N).
 *             Sắp xếp từng xô bằng Insertion Sort (mỗi xô trung bình chỉ ~1 phần tử) rồi nối các xô.
 * Độ phức tạp: Trung bình O(N) nếu dữ liệu phân bố đều; xấu nhất O(N^2) khi mọi phần tử dồn vào 1 xô.
 *             Bộ nhớ O(N) | Ổn định: Có (nếu sắp từng xô bằng thuật toán ổn định)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_bucket_sort.cpp -o bucket_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static void insertion_sort(std::vector<double> &a) {
    for (size_t i = 1; i < a.size(); ++i) {
        double key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}

void bucket_sort(std::vector<double> &a) {
    const size_t n = a.size();
    if (n <= 1) return;
    std::vector<std::vector<double>> buckets(n);
    for (double x : a) {
        size_t idx = static_cast<size_t>(x * static_cast<double>(n));
        if (idx >= n) idx = n - 1; // Phòng sai số làm tròn
        buckets[idx].push_back(x);
    }
    size_t k = 0;
    for (auto &b : buckets) {
        insertion_sort(b);
        for (double x : b) a[k++] = x;
    }
}

int main() {
    std::vector<double> demo = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68};
    bucket_sort(demo);
    std::cout << "Bucket Sort: ";
    for (double x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 rng(13);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for (int t = 0; t < 100; ++t) {
        std::vector<double> a(rng() % 2000);
        for (double &x : a) x = dist(rng);
        std::vector<double> expected = a;
        std::sort(expected.begin(), expected.end());
        bucket_sort(a);
        assert(a == expected);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
