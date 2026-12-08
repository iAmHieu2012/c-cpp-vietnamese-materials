/**
 * @file 17_reverse_bits.cpp
 * @brief Thuật toán 12.17 - Đảo thứ tự bit, bit cao nhất, đếm số 0 đầu/cuối, và kiểm tra endianness.
 *
 * Đề bài    : (a) Đảo 32 bit của số không dấu (bit 0 <-> bit 31). (b) Vị trí bit 1 cao nhất (floor(log2 x)).
 *             (c) Máy đang chạy là little-endian hay big-endian?
 * Ý tưởng   : (a) Đổi chỗ song song: đổi hai nửa 16 bit, rồi các khối 8 bit trong mỗi nửa, 4 bit, 2 bit, 1 bit
 *                 -> 5 bước bằng mặt nạ (giống SWAR ở bài 14). Bản ngây thơ duyệt 32 bit để kiểm chứng.
 *             (b) 31 - __builtin_clz(x) (đếm số 0 đầu). Bản tự viết: Binary Search trên vị trí bit.
 *             (c) Ghi số 1 vào uint32_t rồi xem byte ĐẦU TIÊN trong bộ nhớ (qua unsigned char*, hợp lệ theo chuẩn).
 *             Ứng dụng: FFT (đảo bit chỉ số), xử lý giao thức mạng (network byte order là big-endian).
 * Độ phức tạp: O(1) (O(log w))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_reverse_bits.cpp -o reverse_bits
 */

#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <random>

using u32 = std::uint32_t;

u32 reverse_bits(u32 x) {
    x = (x >> 16) | (x << 16);
    x = ((x >> 8) & 0x00FF00FFu) | ((x & 0x00FF00FFu) << 8);
    x = ((x >> 4) & 0x0F0F0F0Fu) | ((x & 0x0F0F0F0Fu) << 4);
    x = ((x >> 2) & 0x33333333u) | ((x & 0x33333333u) << 2);
    x = ((x >> 1) & 0x55555555u) | ((x & 0x55555555u) << 1);
    return x;
}

u32 reverse_bits_naive(u32 x) {
    u32 r = 0;
    for (int i = 0; i < 32; ++i) r |= ((x >> i) & 1u) << (31 - i);
    return r;
}

int highest_bit(u32 x) { // x > 0
    int pos = 0;
    for (int step = 16; step > 0; step >>= 1)
        if (x >> step) { x >>= step; pos += step; }
    return pos;
}

bool is_little_endian() {
    std::uint32_t one = 1;
    unsigned char first;
    std::memcpy(&first, &one, 1);
    return first == 1;
}

int main() {
    std::cout << "reverse_bits(1) = " << reverse_bits(1) << " (= 2^31), highest_bit(1000) = " << highest_bit(1000)
              << ", may nay la " << (is_little_endian() ? "little-endian" : "big-endian") << '\n';
    assert(reverse_bits(1) == 0x80000000u && reverse_bits(43261596u) == 964176192u);
    std::mt19937 rng(617);
    for (int t = 0; t < 1000000; ++t) {
        u32 x = rng();
        assert(reverse_bits(x) == reverse_bits_naive(x) && reverse_bits(reverse_bits(x)) == x);
        if (x) assert(highest_bit(x) == 31 - __builtin_clz(x));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
