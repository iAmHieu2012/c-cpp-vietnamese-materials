/**
 * @file 06_quick_sort.cpp
 * @brief Thuật toán 1.6 - Quick Sort với hai cách phân hoạch: Lomuto và Hoare (pivot ngẫu nhiên).
 *
 * Đề bài    : Sắp xếp mảng số nguyên tăng dần.
 * Ý tưởng   : Chọn pivot, phân hoạch (partition) mảng thành [<= pivot | >= pivot], rồi đệ quy hai bên.
 *             - Lomuto: dễ hiểu, pivot nằm ĐÚNG vị trí cuối cùng sau phân hoạch; chậm khi nhiều phần tử trùng.
 *             - Hoare : hai con trỏ chạy từ hai đầu vào giữa, ít swap hơn ~3 lần; pivot KHÔNG chắc ở đúng chỗ.
 *             Pivot ngẫu nhiên tránh trường hợp xấu O(N^2) khi mảng đầu vào đã sắp xếp.
 *             Đệ quy vào nửa NHỎ hơn trước, vòng lặp cho nửa lớn -> độ sâu stack O(log N).
 * Độ phức tạp: Trung bình O(N log N), xấu nhất O(N^2) | Bộ nhớ O(log N) | Ổn định: Không
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_quick_sort.cpp -o quick_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static std::mt19937 rng(2024);

static int random_index(int lo, int hi) { // ngẫu nhiên trong [lo, hi]
    return std::uniform_int_distribution<int>(lo, hi)(rng);
}

// ---------------- Lomuto ----------------
// Đưa pivot về cuối; i là ranh giới: a[lo..i) < pivot
static int lomuto_partition(std::vector<int> &a, int lo, int hi) {
    std::swap(a[random_index(lo, hi)], a[hi]);
    int pivot = a[hi], i = lo;
    for (int j = lo; j < hi; ++j) {
        if (a[j] < pivot) std::swap(a[i++], a[j]);
    }
    std::swap(a[i], a[hi]); // Đặt pivot vào đúng vị trí cuối cùng
    return i;
}

void quick_sort_lomuto(std::vector<int> &a, int lo, int hi) {
    while (lo < hi) {
        int p = lomuto_partition(a, lo, hi);
        if (p - lo < hi - p) { quick_sort_lomuto(a, lo, p - 1); lo = p + 1; }
        else                 { quick_sort_lomuto(a, p + 1, hi); hi = p - 1; }
    }
}

// ---------------- Hoare ----------------
// Trả về j sao cho mọi phần tử a[lo..j] <= mọi phần tử a[j+1..hi]
static int hoare_partition(std::vector<int> &a, int lo, int hi) {
    int pivot = a[random_index(lo, hi)];
    int i = lo - 1, j = hi + 1;
    while (true) {
        do { ++i; } while (a[i] < pivot);
        do { --j; } while (a[j] > pivot);
        if (i >= j) return j;
        std::swap(a[i], a[j]);
    }
}

void quick_sort_hoare(std::vector<int> &a, int lo, int hi) {
    while (lo < hi) {
        int p = hoare_partition(a, lo, hi);
        // LƯU Ý: với Hoare, hai đoạn là [lo, p] và [p+1, hi] (KHÔNG bỏ p ra như Lomuto)
        if (p - lo < hi - p) { quick_sort_hoare(a, lo, p); lo = p + 1; }
        else                 { quick_sort_hoare(a, p + 1, hi); hi = p; }
    }
}

int main() {
    std::vector<int> demo = {10, 7, 8, 9, 1, 5};
    quick_sort_hoare(demo, 0, static_cast<int>(demo.size()) - 1);
    std::cout << "Quick Sort (Hoare): ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 gen(9);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(gen() % 400);
        for (int &x : a) x = static_cast<int>(gen() % 50); // Nhiều phần tử trùng
        std::vector<int> expected = a, b = a;
        std::sort(expected.begin(), expected.end());
        quick_sort_lomuto(a, 0, static_cast<int>(a.size()) - 1);
        quick_sort_hoare(b, 0, static_cast<int>(b.size()) - 1);
        assert(a == expected && b == expected);
    }
    // Mảng đã sắp xếp 100000 phần tử: pivot ngẫu nhiên giữ được O(N log N)
    std::vector<int> sorted_big(100000);
    for (int i = 0; i < 100000; ++i) sorted_big[i] = i;
    quick_sort_hoare(sorted_big, 0, 99999);
    assert(std::is_sorted(sorted_big.begin(), sorted_big.end()));

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
