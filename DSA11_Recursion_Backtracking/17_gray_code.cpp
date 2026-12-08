/**
 * @file 17_gray_code.cpp
 * @brief Thuật toán 11.17 - Mã Gray n bit: hai mã liên tiếp khác nhau đúng 1 bit (đệ quy "phản chiếu" và công thức i ^ (i >> 1)).
 *
 * Đề bài    : Sinh dãy 2^n số n bit, bắt đầu từ 0, hai số liên tiếp (kể cả cuối -> đầu) khác nhau đúng một bit.
 * Ý tưởng   : - Đệ quy phản chiếu: Gray(n) = Gray(n-1) nối với bản ĐẢO NGƯỢC của Gray(n-1) có bật thêm bit n-1.
 *               Chỗ nối chỉ khác bit n-1; phần còn lại kế thừa tính chất từ Gray(n-1).
 *             - Công thức: g(i) = i ^ (i >> 1). Đảo ngược: b = g; b ^= b >> 1; b ^= b >> 2; ... (prefix XOR).
 * Ứng dụng  : Bộ mã hóa vị trí (rotary encoder) không đọc sai khi nhiều bit đổi cùng lúc, bìa Karnaugh,
 *             liệt kê mọi tập con mà mỗi bước chỉ thêm/bớt một phần tử, giải đố Tháp Hà Nội.
 * Độ phức tạp: O(2^n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_gray_code.cpp -o gray_code
 */

#include <cassert>
#include <iostream>
#include <set>
#include <vector>

std::vector<unsigned> gray_reflect(int n) {
    if (n == 0) return {0};
    auto prev = gray_reflect(n - 1);
    std::vector<unsigned> res = prev;
    for (auto it = prev.rbegin(); it != prev.rend(); ++it) res.push_back(*it | (1u << (n - 1)));
    return res;
}

unsigned to_gray(unsigned i) { return i ^ (i >> 1); }

unsigned from_gray(unsigned g) {
    for (unsigned shift = 1; shift < 32; shift <<= 1) g ^= g >> shift;
    return g;
}

int main() {
    auto g3 = gray_reflect(3);
    std::cout << "Ma Gray 3 bit:";
    for (unsigned x : g3) std::cout << ' ' << ((x >> 2) & 1) << ((x >> 1) & 1) << (x & 1);
    std::cout << '\n';
    for (int n = 0; n <= 16; ++n) {
        auto g = gray_reflect(n);
        assert(g.size() == (1u << n) && std::set<unsigned>(g.begin(), g.end()).size() == g.size());
        for (size_t i = 0; i < g.size(); ++i) {
            assert(g[i] == to_gray(static_cast<unsigned>(i)) && from_gray(g[i]) == i);
            if (n > 0) assert(__builtin_popcount(g[i] ^ g[(i + 1) % g.size()]) == 1); // Vòng tròn
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
