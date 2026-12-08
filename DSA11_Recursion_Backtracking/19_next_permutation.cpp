/**
 * @file 19_next_permutation.cpp
 * @brief Thuật toán 11.19 - Tự cài next_permutation: hoán vị kế tiếp theo thứ tự từ điển, tại chỗ, O(N).
 *
 * Đề bài    : [1, 2, 3] -> [1, 3, 2]; [3, 2, 1] -> [1, 2, 3] (quay vòng). Không sinh mọi hoán vị.
 * Ý tưởng   : 1) Từ phải sang trái, tìm vị trí i ĐẦU TIÊN có a[i] < a[i+1] (đuôi a[i+1..] đang giảm dần = hoán vị
 *                lớn nhất của chính nó). Không có i -> đây là hoán vị cuối, đảo cả mảng.
 *             2) Từ phải sang, tìm j đầu tiên có a[j] > a[i] (phần tử nhỏ nhất lớn hơn a[i] trong đuôi), swap(a[i], a[j]).
 *             3) Đảo ngược đuôi a[i+1..] (từ giảm dần thành tăng dần = nhỏ nhất).
 *             Xử lý đúng cả khi có phần tử trùng (so sánh nghiêm ngặt).
 * Độ phức tạp: O(N) mỗi lần, O(1) khấu hao
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_next_permutation.cpp -o next_permutation
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

bool my_next_permutation(std::vector<int> &a) {
    int n = static_cast<int>(a.size()), i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) --i;
    if (i < 0) { std::reverse(a.begin(), a.end()); return false; }
    int j = n - 1;
    while (a[j] <= a[i]) --j;
    std::swap(a[i], a[j]);
    std::reverse(a.begin() + i + 1, a.end());
    return true;
}

int main() {
    std::vector<int> a = {1, 2, 3};
    std::cout << "Cac hoan vi theo thu tu:";
    do std::cout << ' ' << a[0] << a[1] << a[2]; while (my_next_permutation(a));
    std::cout << '\n';
    assert(a == std::vector<int>({1, 2, 3})); // Đã quay vòng về đầu

    std::mt19937 rng(519);
    for (int t = 0; t < 2000; ++t) {
        std::vector<int> v(rng() % 7);
        for (int &x : v) x = static_cast<int>(rng() % 4);
        std::vector<int> w = v;
        bool r1 = my_next_permutation(v), r2 = std::next_permutation(w.begin(), w.end());
        assert(r1 == r2 && v == w);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
