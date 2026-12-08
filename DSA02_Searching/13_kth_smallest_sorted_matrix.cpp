/**
 * @file 13_kth_smallest_sorted_matrix.cpp
 * @brief Thuật toán 2.13 - Phần tử nhỏ thứ K trong ma trận có hàng và cột đều tăng dần.
 *
 * Đề bài    : Ma trận N x N, mỗi hàng và mỗi cột tăng dần. Tìm phần tử nhỏ thứ K (đếm từ 1).
 *             Kèm bài phụ: tìm một giá trị trong ma trận dạng này (Search a 2D Matrix II).
 * Ý tưởng   : Binary Search trên GIÁ TRỊ: với mỗi v, đếm số phần tử <= v trong O(N) bằng cách đi từ
 *             góc trái-dưới (gặp phần tử <= v thì cả cột phía trên cũng <= v -> cộng và sang phải,
 *             ngược lại đi lên). Tìm v nhỏ nhất có count(v) >= K -> v chắc chắn là phần tử của ma trận.
 *             Tìm giá trị: đi từ góc phải-trên, lớn hơn target thì sang trái, nhỏ hơn thì xuống -> O(N + M).
 * Độ phức tạp: O(N log(max - min))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_kth_smallest_sorted_matrix.cpp -o kth_smallest_sorted_matrix
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

using Matrix = std::vector<std::vector<int>>;

static long long count_less_equal(const Matrix &m, int v) {
    int n = static_cast<int>(m.size()), row = n - 1, col = 0;
    long long cnt = 0;
    while (row >= 0 && col < n) {
        if (m[row][col] <= v) { cnt += row + 1; ++col; }
        else --row;
    }
    return cnt;
}

int kth_smallest(const Matrix &m, long long k) {
    int n = static_cast<int>(m.size());
    int lo = m[0][0], hi = m[n - 1][n - 1];
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (count_less_equal(m, mid) >= k) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

bool search_matrix(const Matrix &m, int target) {
    int row = 0, col = static_cast<int>(m[0].size()) - 1;
    while (row < static_cast<int>(m.size()) && col >= 0) {
        if (m[row][col] == target) return true;
        if (m[row][col] > target) --col;
        else ++row;
    }
    return false;
}

int main() {
    Matrix m = {{1, 5, 9}, {10, 11, 13}, {12, 13, 15}};
    std::cout << "Phan tu nho thu 8: " << kth_smallest(m, 8) << '\n';
    assert(kth_smallest(m, 8) == 13 && kth_smallest(m, 1) == 1 && kth_smallest(m, 9) == 15);
    assert(search_matrix(m, 11) && !search_matrix(m, 14));

    std::mt19937 rng(33);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + static_cast<int>(rng() % 8);
        Matrix a(n, std::vector<int>(n));
        for (int i = 0; i < n; ++i)   // a[i][j] >= a[i-1][j] và a[i][j-1]
            for (int j = 0; j < n; ++j) {
                int base = std::max(i ? a[i - 1][j] : -20, j ? a[i][j - 1] : -20);
                a[i][j] = base + static_cast<int>(rng() % 4);
            }
        std::vector<int> all;
        for (auto &row : a) all.insert(all.end(), row.begin(), row.end());
        std::sort(all.begin(), all.end());
        for (int k = 1; k <= n * n; ++k) assert(kth_smallest(a, k) == all[k - 1]);
        int target = static_cast<int>(rng() % 60) - 20;
        assert(search_matrix(a, target) == std::binary_search(all.begin(), all.end(), target));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
