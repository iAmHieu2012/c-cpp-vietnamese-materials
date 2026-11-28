/**
 * @file 06_counting_and_radix_sort.cpp
 * @brief Bài 4.2: Nhóm sắp xếp tuyến tính không dựa trên so sánh (Counting Sort hỗ trợ số âm & Radix Sort LSD ổn định).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 06_counting_and_radix_sort.cpp -o 06_counting_and_radix_sort
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void printArray(const std::string &label, const std::vector<int> &a) {
    std::cout << "  " << label << ": ";
    for (int x : a) std::cout << x << " ";
    std::cout << "\n";
}

// ============================================================================
// 1. COUNTING SORT (HỖ TRỢ CẢ SỐ ÂM BẰNG OFFSET MIN_VAL) - O(N + K) | STABLE
// ============================================================================
void countingSort(std::vector<int> &a) {
    if (a.size() <= 1) return;

    auto [minIt, maxIt] = std::minmax_element(a.begin(), a.end());
    int minVal = *minIt;
    int maxVal = *maxIt;
    int range = maxVal - minVal + 1;

    std::vector<int> cnt(range, 0);
    std::vector<int> out(a.size());

    for (int x : a) ++cnt[x - minVal];
    for (int i = 1; i < range; ++i) cnt[i] += cnt[i - 1];

    // Duyệt ngược từ cuối về đầu để giữ nguyên thứ tự tương đối (Stable Sort)
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
        out[--cnt[a[i] - minVal]] = a[i];
    }
    a = std::move(out);
}

// ============================================================================
// 2. RADIX SORT (LSD - DÙNG COUNTING SORT LÀM HÀM CON THEO TỪNG CHỮ SỐ)
// Độ phức tạp: O(d * (N + 10)) Time | O(N + 10) Space | Stable
// ============================================================================
void countingSortByDigit(std::vector<int> &a, int exp) {
    std::vector<int> out(a.size());
    int cnt[10] = {0};

    for (int x : a) ++cnt[(x / exp) % 10];
    for (int i = 1; i < 10; ++i) cnt[i] += cnt[i - 1];

    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
        int digit = (a[i] / exp) % 10;
        out[--cnt[digit]] = a[i];
    }
    a = std::move(out);
}

void radixSortLSD(std::vector<int> &a) {
    if (a.size() <= 1) return;
    int maxVal = *std::max_element(a.begin(), a.end());

    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        countingSortByDigit(a, exp);
    }
}

int main() {
    std::cout << "=== NON-COMPARISON LINEAR SORTS: COUNTING SORT & RADIX SORT ===\n\n";

    std::vector<int> a1 = {4, -2, 2, 8, -5, 3, 3, 1, -2};
    printArray("Mang ban dau (co so am)", a1);
    countingSort(a1);
    printArray("Counting Sort O(N + K) ", a1);

    std::cout << "\n";

    std::vector<int> a2 = {170, 45, 75, 90, 802, 24, 2, 66};
    printArray("Mang ban dau           ", a2);
    radixSortLSD(a2);
    printArray("Radix Sort LSD Stable  ", a2);

    return 0;
}
