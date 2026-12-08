/**
 * @file 05_three_sum.cpp
 * @brief Thuật toán 3.5 - Three Sum: tìm mọi bộ ba KHÔNG TRÙNG LẶP có tổng bằng 0.
 *
 * Đề bài    : Liệt kê mọi bộ ba giá trị {a[i], a[j], a[k]} (i, j, k khác nhau) có tổng 0, không lặp bộ.
 * Ý tưởng   : Sắp xếp. Cố định phần tử nhỏ nhất a[i], bài toán còn lại là Two Sum trên mảng đã sắp xếp
 *             a[i+1..n-1] với target = -a[i] -> Two Pointers.
 *             Chống trùng lặp: bỏ qua a[i] bằng a[i-1]; sau khi tìm được một bộ, dịch l và r qua mọi
 *             phần tử trùng giá trị.
 * Độ phức tạp: O(N^2) thời gian | O(1) bộ nhớ phụ (ngoài kết quả)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_three_sum.cpp -o three_sum
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>

std::vector<std::array<int, 3>> three_sum(std::vector<int> a) {
    std::sort(a.begin(), a.end());
    std::vector<std::array<int, 3>> res;
    const int n = static_cast<int>(a.size());
    for (int i = 0; i + 2 < n; ++i) {
        if (i > 0 && a[i] == a[i - 1]) continue; // Trùng phần tử cố định
        if (a[i] > 0) break;                     // Ba số dương không thể có tổng 0
        int l = i + 1, r = n - 1;
        while (l < r) {
            int s = a[i] + a[l] + a[r];
            if (s < 0) ++l;
            else if (s > 0) --r;
            else {
                res.push_back({a[i], a[l], a[r]});
                while (l < r && a[l] == a[l + 1]) ++l;
                while (l < r && a[r] == a[r - 1]) --r;
                ++l;
                --r;
            }
        }
    }
    return res;
}

int main() {
    auto res = three_sum({-1, 0, 1, 2, -1, -4});
    std::cout << "Cac bo ba tong 0: ";
    for (auto &t : res) std::cout << '[' << t[0] << ',' << t[1] << ',' << t[2] << "] ";
    std::cout << '\n';
    assert(res.size() == 2);
    assert(three_sum({0, 0, 0, 0}).size() == 1);

    std::mt19937 rng(45);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 25);
        for (int &x : v) x = static_cast<int>(rng() % 11) - 5;
        std::set<std::array<int, 3>> expected; // Vét cạn O(N^3), set để khử trùng
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j)
                for (size_t k = j + 1; k < v.size(); ++k)
                    if (v[i] + v[j] + v[k] == 0) {
                        std::array<int, 3> b = {v[i], v[j], v[k]};
                        std::sort(b.begin(), b.end());
                        expected.insert(b);
                    }
        auto got = three_sum(v);
        assert(std::set<std::array<int, 3>>(got.begin(), got.end()) == expected && got.size() == expected.size());
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
