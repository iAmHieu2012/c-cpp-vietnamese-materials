/**
 * @file 31_decode_ways.cpp
 * @brief Thuật toán 9.31 - Đếm số cách giải mã chuỗi số thành chữ cái (A=1, ..., Z=26).
 *
 * Đề bài    : "226" -> "BZ" (2 26), "VF" (22 6), "BBF" (2 2 6) -> 3 cách. Chuỗi có thể có số 0.
 * Ý tưởng   : ways[i] = số cách giải mã s[0..i).
 *             - s[i-1] khác '0' -> có thể giải mã riêng 1 chữ số: ways[i] += ways[i-1].
 *             - s[i-2..i-1] là số 10..26 -> giải mã 2 chữ số: ways[i] += ways[i-2].
 *             Bẫy: "06" KHÔNG hợp lệ (số 0 đứng đầu), "0" đứng một mình cũng không hợp lệ.
 *             Giống leo cầu thang (bài 9.2) nhưng có điều kiện cho mỗi bước.
 * Độ phức tạp: O(N) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 31_decode_ways.cpp -o decode_ways
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>

long long num_decodings(const std::string &s) {
    long long prev2 = 1, prev1 = 1; // ways[i-2], ways[i-1]; ways[0] = 1 (chuỗi rỗng)
    for (size_t i = 1; i <= s.size(); ++i) {
        long long cur = 0;
        if (s[i - 1] != '0') cur += prev1;
        if (i >= 2) {
            int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
            if (two >= 10 && two <= 26) cur += prev2;
        }
        prev2 = prev1;
        prev1 = cur;
    }
    return s.empty() ? 0 : prev1;
}

static long long brute(const std::string &s, size_t i) {
    if (i == s.size()) return 1;
    if (s[i] == '0') return 0;
    long long r = brute(s, i + 1);
    if (i + 1 < s.size() && (s[i] - '0') * 10 + (s[i + 1] - '0') <= 26) r += brute(s, i + 2);
    return r;
}

int main() {
    std::cout << "\"226\" -> " << num_decodings("226") << " cach\n";
    assert(num_decodings("12") == 2 && num_decodings("226") == 3 && num_decodings("06") == 0);
    assert(num_decodings("10") == 1 && num_decodings("100") == 0 && num_decodings("27") == 1);

    std::mt19937 rng(331);
    for (int t = 0; t < 2000; ++t) {
        std::string s(1 + rng() % 12, '0');
        for (char &c : s) c = static_cast<char>('0' + rng() % 4); // Nhiều số 0, 1, 2 để có nhiều ca khó
        assert(num_decodings(s) == brute(s, 0));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
