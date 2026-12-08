/**
 * @file 05_fast_power_mod.cpp
 * @brief Thuật toán 12.5 - Lũy thừa nhanh (Binary Exponentiation) a^b mod m, và nhân modulo không tràn số.
 *
 * Đề bài    : Tính a^b mod m với b tới 10^18 (nhân b lần là không thể).
 * Ý tưởng   : a^b = (a^(b/2))^2 nếu b chẵn, a * a^(b-1) nếu b lẻ. Bản lặp: duyệt các bit của b,
 *             bình phương a mỗi bước, nhân vào kết quả khi bit đang xét bằng 1. O(log b) phép nhân.
 *             Nếu m lớn (tới 10^18) thì a * b tràn 64 bit -> dùng __int128 (GCC/Clang) hoặc nhân kiểu "nhân Ấn Độ".
 *             Cùng ý tưởng dùng cho lũy thừa ma trận (bài 10) và mọi phép toán có tính kết hợp.
 * Độ phức tạp: O(log b)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_fast_power_mod.cpp -o fast_power
 */

#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>

using u64 = std::uint64_t;

u64 mul_mod(u64 a, u64 b, u64 m) { return static_cast<u64>(static_cast<unsigned __int128>(a) * b % m); }

u64 power_mod(u64 a, u64 b, u64 m) {
    u64 result = 1 % m;
    a %= m;
    while (b > 0) {
        if (b & 1) result = mul_mod(result, a, m);
        a = mul_mod(a, a, m);
        b >>= 1;
    }
    return result;
}

// Nhân modulo không cần __int128: cộng dồn kiểu nhân đôi (O(log b))
u64 mul_mod_slow(u64 a, u64 b, u64 m) {
    u64 r = 0;
    a %= m;
    while (b) {
        if (b & 1) r = (r >= m - a) ? r - (m - a) : r + a; // r + a mod m, không tràn
        a = (a >= m - a) ? a - (m - a) : a + a;
        b >>= 1;
    }
    return r;
}

int main() {
    std::cout << "2^10 mod 1000 = " << power_mod(2, 10, 1000) << ", 3^(10^18) mod (10^9+7) = "
              << power_mod(3, 1000000000000000000ULL, 1000000007) << '\n';
    assert(power_mod(2, 10, 1000) == 24 && power_mod(5, 0, 7) == 1 && power_mod(7, 5, 1) == 0);
    // Định lý Fermat nhỏ: a^(p-1) = 1 mod p với p nguyên tố
    const u64 P = 1000000007ULL;
    std::mt19937_64 rng(605);
    for (int t = 0; t < 10000; ++t) {
        u64 a = 1 + rng() % (P - 1);
        assert(power_mod(a, P - 1, P) == 1);
        u64 m = 1 + rng(), x = rng(), y = rng();
        assert(mul_mod(x, y, m) == mul_mod_slow(x, y, m));
    }
    for (u64 a = 0; a < 20; ++a) // Đối chiếu nhân lặp
        for (u64 b = 0; b < 20; ++b) {
            u64 naive = 1 % 97;
            for (u64 k = 0; k < b; ++k) naive = naive * a % 97;
            assert(power_mod(a, b, 97) == naive);
        }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
