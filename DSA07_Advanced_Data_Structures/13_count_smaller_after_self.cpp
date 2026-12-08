/**
 * @file 13_count_smaller_after_self.cpp
 * @brief Thuật toán 7.13 - Đếm số phần tử nhỏ hơn ở BÊN PHẢI mỗi vị trí (Fenwick + nén tọa độ).
 *
 * Đề bài    : counts[i] = số j > i có a[j] < a[i]. Ví dụ [5, 2, 6, 1] -> [2, 1, 1, 0].
 *             Tổng các counts chính là số cặp nghịch thế (nhóm 1, bài 13).
 * Ý tưởng   : Duyệt từ PHẢI sang TRÁI. Fenwick đếm "đã gặp bao nhiêu phần tử có giá trị v".
 *             counts[i] = prefix(rank(a[i]) - 1) = số phần tử đã gặp (tức bên phải) có giá trị nhỏ hơn.
 *             Giá trị có thể lớn (10^9) hoặc âm -> NÉN TỌA ĐỘ: thay mỗi giá trị bằng thứ hạng của nó trong dãy đã sắp xếp.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_count_smaller_after_self.cpp -o count_smaller_after_self
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

std::vector<int> count_smaller(const std::vector<int> &a) {
    std::vector<int> sorted(a);
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    const int m = static_cast<int>(sorted.size());
    std::vector<int> bit(m + 1, 0), res(a.size());
    for (size_t k = a.size(); k-- > 0;) {
        int r = static_cast<int>(std::lower_bound(sorted.begin(), sorted.end(), a[k]) - sorted.begin()) + 1; // 1..m
        int cnt = 0;
        for (int i = r - 1; i > 0; i -= i & -i) cnt += bit[i]; // Số giá trị có hạng < r
        res[k] = cnt;
        for (int i = r; i <= m; i += i & -i) ++bit[i];
    }
    return res;
}

int main() {
    auto r = count_smaller({5, 2, 6, 1});
    std::cout << "[5, 2, 6, 1] -> ";
    for (int x : r) std::cout << x << ' ';
    std::cout << '\n';
    assert(r == std::vector<int>({2, 1, 1, 0}));
    assert(count_smaller({-1000000000, 1000000000, -1000000000}) == std::vector<int>({0, 1, 0}));

    std::mt19937 rng(183);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 60);
        for (int &x : v) x = static_cast<int>(rng() % 30) - 15;
        std::vector<int> expected(v.size(), 0);
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j) expected[i] += v[j] < v[i];
        assert(count_smaller(v) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
