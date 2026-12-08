/**
 * @file 15_merge_k_sorted_arrays.cpp
 * @brief Thuật toán 1.15 - Trộn K mảng đã sắp xếp bằng Min-Heap (priority_queue).
 *
 * Đề bài    : Cho K mảng đã sắp xếp, tổng cộng N phần tử. Trộn thành một mảng sắp xếp.
 * Ý tưởng   : Heap luôn chứa phần tử ĐẦU TIÊN chưa dùng của mỗi mảng (tối đa K phần tử).
 *             Lấy phần tử nhỏ nhất ra, rồi đẩy phần tử kế tiếp của CÙNG mảng đó vào heap.
 * Độ phức tạp: O(N log K) | Bộ nhớ O(K) cho heap (+ O(N) cho kết quả)
 *             (Nối hết rồi sort sẽ là O(N log N); trộn lần lượt từng cặp là O(N * K))
 * Ứng dụng  : External Sort (trộn các file đã sắp xếp), gộp log từ nhiều server theo thời gian.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_merge_k_sorted_arrays.cpp -o merge_k_sorted_arrays
 */

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <tuple>
#include <vector>

std::vector<int> merge_k_sorted(const std::vector<std::vector<int>> &arrays) {
    // (giá trị, chỉ số mảng, chỉ số phần tử trong mảng)
    using Item = std::tuple<int, size_t, size_t>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> heap; // greater -> Min-Heap
    for (size_t k = 0; k < arrays.size(); ++k) {
        if (!arrays[k].empty()) heap.emplace(arrays[k][0], k, 0);
    }
    std::vector<int> result;
    while (!heap.empty()) {
        auto [value, k, i] = heap.top();
        heap.pop();
        result.push_back(value);
        if (i + 1 < arrays[k].size()) heap.emplace(arrays[k][i + 1], k, i + 1);
    }
    return result;
}

int main() {
    std::vector<std::vector<int>> demo = {{1, 4, 7}, {2, 5, 8}, {0, 3, 6, 9}, {}};
    auto merged = merge_k_sorted(demo);
    std::cout << "Tron 4 mang: ";
    for (int x : merged) std::cout << x << ' ';
    std::cout << '\n';
    assert(merged == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9}));

    std::mt19937 rng(16);
    for (int t = 0; t < 100; ++t) {
        std::vector<std::vector<int>> arrays(rng() % 10);
        std::vector<int> all;
        for (auto &arr : arrays) {
            arr.resize(rng() % 30);
            for (int &x : arr) x = static_cast<int>(rng() % 100);
            std::sort(arr.begin(), arr.end());
            all.insert(all.end(), arr.begin(), arr.end());
        }
        std::sort(all.begin(), all.end());
        assert(merge_k_sorted(arrays) == all);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
