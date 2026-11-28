/**
 * @file 05_heap_sort.cpp
 * @brief Bài 4.2: Thuật toán Heap Sort dựa trên so sánh (Build Max-Heap O(N), Sift-Down tại chỗ O(1) bộ nhớ).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 05_heap_sort.cpp -o 05_heap_sort
 */

#include <iostream>
#include <string>
#include <utility>
#include <vector>

void printArray(const std::string &label, const std::vector<int> &a) {
    std::cout << "  " << label << ": ";
    for (int x : a) std::cout << x << " ";
    std::cout << "\n";
}

// ============================================================================
// 1. SIFT-DOWN KHỬ ĐỆ QUY (ĐẢM BẢO O(1) BỘ NHỚ PHỤ THỰC SỰ, KHÔNG TỐN CALL STACK)
// ============================================================================
void siftDownIterative(std::vector<int> &a, int heapSize, int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < heapSize && a[left] > a[largest]) largest = left;
        if (right < heapSize && a[right] > a[largest]) largest = right;

        if (largest != i) {
            std::swap(a[i], a[largest]);
            i = largest;
        } else {
            break;
        }
    }
}

// ============================================================================
// 2. HEAP SORT - O(N log N) MỌI TRƯỜNG HỢP | O(1) AUXILIARY SPACE | UNSTABLE
// ============================================================================
void heapSort(std::vector<int> &a, bool traceSteps = false) {
    int n = static_cast<int>(a.size());
    if (n <= 1) return;

    // Bước 1: Xây dựng Max-Heap từ các nút không phải lá (Floyd's Algorithm: O(N))
    for (int i = n / 2 - 1; i >= 0; --i) {
        siftDownIterative(a, n, i);
    }
    if (traceSteps) printArray("Sau Build Max-Heap", a);

    // Bước 2: Rút từng phần tử lớn nhất ở đỉnh a[0] về cuối mảng và vun lại đống
    for (int end = n - 1; end > 0; --end) {
        std::swap(a[0], a[end]);
        siftDownIterative(a, end, 0);
        if (traceSteps) {
            printArray("Rut dinh -> vi tri " + std::to_string(end), a);
        }
    }
}

int main() {
    std::cout << "=== HEAP SORT (COMPARISON SORT - O(N log N), O(1) SPACE) ===\n\n";

    std::vector<int> arr = {38, 27, 43, 3, 9, 82, 10};
    printArray("Mang ban dau      ", arr);
    heapSort(arr, true);
    printArray("Mang sau Heap Sort", arr);

    return 0;
}
