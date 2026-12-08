/**
 * @file 20_kth_permutation.cpp
 * @brief Thuật toán 11.20 - Hoán vị thứ K và thứ hạng của một hoán vị (hệ cơ số giai thừa / Lehmer code).
 *
 * Đề bài    : (a) Hoán vị thứ k (đếm từ 1) của {1..n} theo thứ tự từ điển, không liệt kê k - 1 hoán vị trước.
 *             (b) Ngược lại: cho một hoán vị, nó đứng thứ mấy?
 * Ý tưởng   : Có (n-1)! hoán vị bắt đầu bằng mỗi chữ số -> chữ số đầu là phần tử thứ floor((k-1) / (n-1)!) trong
 *             danh sách còn lại; lặp với k' = (k-1) % (n-1)! + 1 cho các vị trí sau.
 *             (b) rank = 1 + Σ (số phần tử còn lại nhỏ hơn a[i]) * (n-1-i)!.
 *             Đây là biểu diễn k - 1 trong hệ cơ số giai thừa.
 * Độ phức tạp: O(n^2) (O(n log n) với Fenwick để tìm "phần tử thứ x còn lại")
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_kth_permutation.cpp -o kth_permutation
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

std::vector<int> kth_permutation(int n, long long k) {
    std::vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
    std::vector<int> pool(n), res;
    std::iota(pool.begin(), pool.end(), 1);
    --k; // Đổi sang đếm từ 0
    for (int i = n - 1; i >= 0; --i) {
        long long idx = k / fact[i];
        k %= fact[i];
        res.push_back(pool[idx]);
        pool.erase(pool.begin() + idx);
    }
    return res;
}

long long permutation_rank(const std::vector<int> &p) {
    const int n = static_cast<int>(p.size());
    std::vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
    long long rank = 1;
    for (int i = 0; i < n; ++i) {
        int smaller = 0;
        for (int j = i + 1; j < n; ++j) smaller += p[j] < p[i];
        rank += smaller * fact[n - 1 - i];
    }
    return rank;
}

int main() {
    auto p = kth_permutation(4, 9);
    std::cout << "Hoan vi thu 9 cua {1,2,3,4}:";
    for (int x : p) std::cout << ' ' << x;
    std::cout << " | thu hang cua no = " << permutation_rank(p) << '\n';
    assert(p == std::vector<int>({2, 3, 1, 4}) && permutation_rank(p) == 9);
    auto big = kth_permutation(20, 2432902008176640000LL); // 20! = hoán vị cuối cùng
    assert(big.front() == 20 && big.back() == 1 && permutation_rank(big) == 2432902008176640000LL);

    for (int n = 1; n <= 7; ++n) {
        std::vector<int> v(n);
        std::iota(v.begin(), v.end(), 1);
        long long k = 1;
        do {
            assert(kth_permutation(n, k) == v && permutation_rank(v) == k);
            ++k;
        } while (std::next_permutation(v.begin(), v.end()));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
