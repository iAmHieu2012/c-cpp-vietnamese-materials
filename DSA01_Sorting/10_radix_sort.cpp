/**
 * @file 10_radix_sort.cpp
 * @brief Thuật toán 1.10 - Radix Sort LSD (cơ số 256, theo từng byte) cho số nguyên 32-bit kể cả số âm.
 *
 * Đề bài    : Sắp xếp N số int 32-bit tăng dần.
 * Ý tưởng   : Sắp xếp ổn định (Counting Sort) lần lượt theo byte thấp nhất -> byte cao nhất (LSD).
 *             Vì mỗi lượt ổn định, thứ tự của các byte thấp được giữ lại khi xét byte cao hơn.
 *             Số âm: đảo bit dấu (x ^ 0x80000000) để thứ tự KHÔNG DẤU trùng thứ tự CÓ DẤU.
 * Độ phức tạp: O(d * (N + B)) với d = 4 lượt, B = 256 -> tuyến tính O(N) | Bộ nhớ O(N + B) | Ổn định: Có
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_radix_sort.cpp -o radix_sort
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

void radix_sort(std::vector<int32_t> &a) {
    const size_t n = a.size();
    std::vector<uint32_t> keys(n), buf(n);
    for (size_t i = 0; i < n; ++i) keys[i] = static_cast<uint32_t>(a[i]) ^ 0x80000000u; // Lật bit dấu

    for (int shift = 0; shift < 32; shift += 8) {
        std::array<size_t, 257> count{};
        for (uint32_t k : keys) ++count[((k >> shift) & 0xFF) + 1];
        for (int b = 0; b < 256; ++b) count[b + 1] += count[b];
        for (uint32_t k : keys) buf[count[(k >> shift) & 0xFF]++] = k;
        keys.swap(buf);
    }
    for (size_t i = 0; i < n; ++i) a[i] = static_cast<int32_t>(keys[i] ^ 0x80000000u);
}

int main() {
    std::vector<int32_t> demo = {170, -45, 75, -90, 802, 24, 2, 66};
    radix_sort(demo);
    std::cout << "Radix Sort: ";
    for (int x : demo) std::cout << x << ' ';
    std::cout << '\n';

    std::mt19937 rng(12);
    for (int t = 0; t < 100; ++t) {
        std::vector<int32_t> a(rng() % 1000);
        for (auto &x : a) x = static_cast<int32_t>(rng()); // Toàn dải int32, cả âm lẫn dương
        a.push_back(INT_MIN);
        a.push_back(INT_MAX);
        std::vector<int32_t> expected = a;
        std::sort(expected.begin(), expected.end());
        radix_sort(a);
        assert(a == expected);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
