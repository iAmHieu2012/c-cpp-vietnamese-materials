/**
 * @file 13_string_compression.cpp
 * @brief Thuật toán 5.13 - Nén chuỗi Run-Length Encoding (RLE) và giải nén.
 *
 * Đề bài    : (a) Nén "aaabccdddd" -> "a3bc2d4" (nhóm dài 1 không ghi số). Nếu bản nén không ngắn hơn thì giữ nguyên.
 *             (b) Giải nén "a3bc2d4" (số có thể nhiều chữ số, ví dụ "x12").
 * Ý tưởng   : Two Pointers: i đánh dấu đầu nhóm, j chạy tới hết nhóm ký tự giống s[i]; ghi ký tự và độ dài j - i.
 *             Giải nén: đọc ký tự, rồi đọc mọi chữ số liền sau để ra số lần lặp (mặc định 1).
 * Độ phức tạp: O(N)
 * Ứng dụng  : Nén ảnh đơn sắc (fax, BMP RLE), nén dữ liệu có nhiều giá trị lặp liên tiếp.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_string_compression.cpp -o string_compression
 */

#include <cassert>
#include <cctype>
#include <iostream>
#include <random>
#include <string>

std::string rle_encode(const std::string &s) {
    std::string out;
    for (size_t i = 0, j; i < s.size(); i = j) {
        j = i;
        while (j < s.size() && s[j] == s[i]) ++j;
        out += s[i];
        if (j - i > 1) out += std::to_string(j - i);
    }
    return out.size() < s.size() ? out : s;
}

std::string rle_decode(const std::string &s) {
    std::string out;
    for (size_t i = 0; i < s.size();) {
        char c = s[i++];
        size_t count = 0;
        while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) count = count * 10 + (s[i++] - '0');
        out.append(count ? count : 1, c);
    }
    return out;
}

int main() {
    std::cout << "aaabccdddd -> " << rle_encode("aaabccdddd") << '\n';
    assert(rle_encode("aaabccdddd") == "a3bc2d4");
    assert(rle_encode("abc") == "abc");           // Không ngắn hơn -> giữ nguyên
    assert(rle_decode("a3bc2d4") == "aaabccdddd");
    assert(rle_decode("x12") == std::string(12, 'x'));

    std::mt19937 rng(113);
    for (int t = 0; t < 1000; ++t) {
        std::string s;
        int groups = static_cast<int>(rng() % 6);
        for (int g = 0; g < groups; ++g) s.append(1 + rng() % 15, static_cast<char>('a' + rng() % 3));
        assert(rle_decode(rle_encode(s)) == s); // Chuỗi chỉ gồm chữ cái nên giải mã luôn đúng
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
