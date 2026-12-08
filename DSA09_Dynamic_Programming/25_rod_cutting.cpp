/**
 * @file 25_rod_cutting.cpp
 * @brief Thuật toán 9.25 - Cắt thanh sắt (Rod Cutting) để bán được nhiều tiền nhất, có in cách cắt.
 *
 * Đề bài    : Thanh dài n, đoạn dài i bán được price[i]. Cắt thế nào để tổng tiền lớn nhất? (Ví dụ mở đầu chương DP của CLRS.)
 * Ý tưởng   : best[len] = max over k (độ dài đoạn ĐẦU TIÊN) của price[k] + best[len - k].
 *             Đây chính là Unbounded Knapsack (bài 9.7) với "vật" = các độ dài đoạn.
 *             first_cut[len] lưu k tốt nhất để in cách cắt.
 * Độ phức tạp: O(n^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 25_rod_cutting.cpp -o rod_cutting
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

long long rod_cutting(const std::vector<int> &price, int n, std::vector<int> &pieces) { // price[i] = giá đoạn dài i
    std::vector<long long> best(n + 1, 0);
    std::vector<int> first_cut(n + 1, 0);
    for (int len = 1; len <= n; ++len)
        for (int k = 1; k <= len && k < static_cast<int>(price.size()); ++k)
            if (price[k] + best[len - k] > best[len]) { best[len] = price[k] + best[len - k]; first_cut[len] = k; }
    pieces.clear();
    for (int len = n; len > 0 && first_cut[len] > 0; len -= first_cut[len]) pieces.push_back(first_cut[len]);
    return best[n];
}

int main() {
    std::vector<int> price = {0, 1, 5, 8, 9, 10, 17, 17, 20, 24, 30}; // Bảng giá trong CLRS
    std::vector<int> pieces;
    for (int n : {4, 7, 10}) {
        long long v = rod_cutting(price, n, pieces);
        std::cout << "Thanh dai " << n << ": ban duoc " << v << ", cat thanh:";
        for (int p : pieces) std::cout << ' ' << p;
        std::cout << '\n';
    }
    assert(rod_cutting(price, 4, pieces) == 10 && pieces == std::vector<int>({2, 2}));
    assert(rod_cutting(price, 7, pieces) == 18 && rod_cutting(price, 10, pieces) == 30);
    // Kết quả CLRS cho n = 1..10
    std::vector<long long> expected = {0, 1, 5, 8, 10, 13, 17, 18, 22, 25, 30};
    for (int n = 0; n <= 10; ++n) assert(rod_cutting(price, n, pieces) == expected[n]);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
