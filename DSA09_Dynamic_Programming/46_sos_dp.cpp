/**
 * @file 46_sos_dp.cpp
 * @brief Thuật toán 9.46 - SOS DP (Sum over Subsets): với MỌI mask, tính tổng f[sub] trên mọi tập con sub của mask.
 *
 * Đề bài    : Cho f trên 2^B mask. Tính F[mask] = Σ f[sub] với sub ⊆ mask, cho mọi mask.
 *             Ứng dụng: đếm số cặp (i, j) có a[i] & a[j] == a[i] (a[i] là tập con của a[j]),
 *             đếm số phần tử "tương thích" (a[i] & a[j] == 0) cho mỗi phần tử.
 * Ý tưởng   : Duyệt mọi tập con của mọi mask tốn O(3^B). SOS DP coi mask là điểm trong khối lập phương B chiều
 *             và làm "prefix sum theo từng chiều": với mỗi bit b, F[mask] += F[mask ^ (1 << b)] nếu bit b bật.
 *             Giống prefix sum 2D (nhóm 3) mở rộng lên B chiều, mỗi chiều chỉ có 2 giá trị.
 * Độ phức tạp: O(B * 2^B) thay vì O(3^B)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 46_sos_dp.cpp -o sos_dp
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

std::vector<long long> sum_over_subsets(std::vector<long long> f, int B) {
    for (int b = 0; b < B; ++b)
        for (int mask = 0; mask < (1 << B); ++mask)
            if (mask >> b & 1) f[mask] += f[mask ^ (1 << b)];
    return f;
}

// Với mỗi i: số j mà a[i] & a[j] == 0 (a[j] là tập con của phần bù của a[i])
std::vector<long long> count_disjoint(const std::vector<int> &a, int B) {
    std::vector<long long> f(1 << B, 0);
    for (int x : a) ++f[x];
    auto F = sum_over_subsets(f, B);
    std::vector<long long> res;
    int full = (1 << B) - 1;
    for (int x : a) res.push_back(F[full ^ x]);
    return res;
}

int main() {
    std::mt19937 rng(346);
    const int B = 10;
    std::vector<long long> f(1 << B);
    for (auto &x : f) x = static_cast<long long>(rng() % 100);
    auto F = sum_over_subsets(f, B);
    for (int mask = 0; mask < (1 << B); mask += 7) { // Đối chiếu bằng duyệt mọi tập con O(3^B)
        long long s = 0;
        for (int sub = mask;; sub = (sub - 1) & mask) { s += f[sub]; if (sub == 0) break; }
        assert(F[mask] == s);
    }
    std::vector<int> a = {1, 2, 3, 4}; // 001, 010, 011, 100
    auto d = count_disjoint(a, 3);
    std::cout << "So phan tu roi nhau voi 1, 2, 3, 4:";
    for (long long x : d) std::cout << ' ' << x;
    std::cout << '\n';
    assert(d == std::vector<long long>({2, 2, 1, 3})); // 1 rời {2, 4}; 2 rời {1, 4}; 3 rời {4}; 4 rời {1, 2, 3}
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
