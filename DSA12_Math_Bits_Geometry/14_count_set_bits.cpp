/**
 * @file 14_count_set_bits.cpp
 * @brief Thuật toán 12.14 - Đếm bit 1 (popcount): Kernighan, SWAR song song, bảng tra, và DP cho mọi số 0..N.
 *
 * Đề bài    : (a) Đếm số bit 1 của x (Hamming weight). (b) Mảng popcount cho mọi số 0..N (Counting Bits).
 *             (c) Khoảng cách Hamming giữa hai số = popcount(a ^ b).
 * Ý tưởng   : - Kernighan: x &= x - 1 xóa một bit 1 mỗi vòng -> số vòng = số bit 1.
 *             - SWAR: cộng song song các nhóm 2, 4, 8 bit trong cùng một thanh ghi (không vòng lặp).
 *             - DP: bits[i] = bits[i >> 1] + (i & 1).
 *             - Thực tế: __builtin_popcount (GCC/Clang) hoặc std::popcount (C++20) -> một lệnh POPCNT của CPU.
 * Độ phức tạp: Kernighan O(số bit 1) | SWAR O(1) | DP O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_count_set_bits.cpp -o count_set_bits
 */

#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

int popcount_kernighan(std::uint32_t x) {
    int c = 0;
    for (; x; x &= x - 1) ++c;
    return c;
}

int popcount_swar(std::uint32_t x) {
    x = x - ((x >> 1) & 0x55555555u);                // Mỗi nhóm 2 bit chứa số bit 1 của nó
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u); // Nhóm 4 bit
    x = (x + (x >> 4)) & 0x0F0F0F0Fu;                // Nhóm 8 bit
    return static_cast<int>((x * 0x01010101u) >> 24); // Cộng 4 byte vào byte cao nhất
}

std::vector<int> counting_bits(int n) {
    std::vector<int> bits(n + 1, 0);
    for (int i = 1; i <= n; ++i) bits[i] = bits[i >> 1] + (i & 1);
    return bits;
}

int hamming_distance(std::uint32_t a, std::uint32_t b) { return popcount_swar(a ^ b); }

int main() {
    std::cout << "popcount(0b1011) = " << popcount_kernighan(0b1011) << ", Hamming(1, 4) = " << hamming_distance(1, 4) << '\n';
    assert(popcount_kernighan(0) == 0 && popcount_swar(0xFFFFFFFFu) == 32 && hamming_distance(1, 4) == 2);
    auto bits = counting_bits(1 << 16);
    for (std::uint32_t i = 0; i <= (1u << 16); ++i) assert(bits[i] == __builtin_popcount(i));
    std::mt19937 rng(614);
    for (int t = 0; t < 1000000; ++t) {
        std::uint32_t x = rng();
        int ref = __builtin_popcount(x);
        assert(popcount_kernighan(x) == ref && popcount_swar(x) == ref);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
