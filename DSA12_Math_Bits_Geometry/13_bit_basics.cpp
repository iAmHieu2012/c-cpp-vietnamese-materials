/**
 * @file 13_bit_basics.cpp
 * @brief Thuật toán 12.13 - Thao tác bit cơ bản: bật/tắt/đảo/kiểm tra bit, lowbit, lũy thừa của 2, đổi chỗ không biến tạm.
 *
 * Đề bài    : Bộ công cụ bit dùng hằng ngày trong lập trình hệ thống và thi đấu.
 * Ý tưởng   :   x | (1 << k)   bật bit k          x & ~(1 << k)   tắt bit k
 *               x ^ (1 << k)   đảo bit k          (x >> k) & 1    đọc bit k
 *               x & -x         bit 1 thấp nhất (lowbit, dùng trong Fenwick)
 *               x & (x - 1)    xóa bit 1 thấp nhất  -> x là lũy thừa của 2 <=> x > 0 && (x & (x-1)) == 0
 *               a ^= b; b ^= a; a ^= b   đổi chỗ (chỉ để biết, thực tế dùng std::swap)
 * Bẫy       : 1 << 31 với int là Undefined Behavior (tràn số có dấu) -> dùng 1u << k hoặc 1ULL << k.
 *             Dịch số lượng >= độ rộng kiểu (x << 64 với uint64_t) cũng là UB.
 *             C++20 có <bit>: std::popcount, std::has_single_bit, std::countr_zero, std::bit_ceil.
 * Độ phức tạp: O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_bit_basics.cpp -o bit_basics
 */

#include <bitset>
#include <cassert>
#include <cstdint>
#include <iostream>

using u32 = std::uint32_t;

constexpr u32 set_bit(u32 x, int k) { return x | (1u << k); }
constexpr u32 clear_bit(u32 x, int k) { return x & ~(1u << k); }
constexpr u32 toggle_bit(u32 x, int k) { return x ^ (1u << k); }
constexpr bool test_bit(u32 x, int k) { return (x >> k) & 1u; }
constexpr u32 lowbit(u32 x) { return x & (~x + 1); } // = x & -x, viết kiểu không dấu cho rõ
constexpr bool is_power_of_two(u32 x) { return x && !(x & (x - 1)); }

u32 next_power_of_two(u32 x) { // Lũy thừa của 2 nhỏ nhất >= x (x >= 1)
    --x;
    x |= x >> 1; x |= x >> 2; x |= x >> 4; x |= x >> 8; x |= x >> 16; // Lan bit cao nhất xuống mọi bit thấp
    return x + 1;
}

int main() {
    u32 x = 0b1011'0100;
    std::cout << "x            = " << std::bitset<8>(x) << '\n'
              << "set bit 0    = " << std::bitset<8>(set_bit(x, 0)) << '\n'
              << "clear bit 2  = " << std::bitset<8>(clear_bit(x, 2)) << '\n'
              << "toggle bit 7 = " << std::bitset<8>(toggle_bit(x, 7)) << '\n'
              << "lowbit       = " << std::bitset<8>(lowbit(x)) << '\n';
    static_assert(set_bit(0b100, 0) == 0b101 && clear_bit(0b111, 1) == 0b101 && toggle_bit(0b1, 0) == 0);
    static_assert(test_bit(0b100, 2) && !test_bit(0b100, 1) && lowbit(0b1100) == 0b100);
    static_assert(is_power_of_two(1) && is_power_of_two(1024) && !is_power_of_two(0) && !is_power_of_two(12));
    assert(next_power_of_two(17) == 32 && next_power_of_two(32) == 32 && next_power_of_two(1) == 1);
    for (u32 v = 1; v <= 100000; ++v) {
        u32 p = next_power_of_two(v);
        assert(is_power_of_two(p) && p >= v && p / 2 < v);
        assert(lowbit(v) == (1u << __builtin_ctz(v)));
    }
    int a = 5, b = 9;
    a ^= b; b ^= a; a ^= b;
    assert(a == 9 && b == 5);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
