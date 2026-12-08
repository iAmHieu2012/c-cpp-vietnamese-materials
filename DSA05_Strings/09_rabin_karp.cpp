/**
 * @file 09_rabin_karp.cpp
 * @brief Thuật toán 5.9 - Rabin-Karp: tìm mẫu bằng Rolling Hash (băm cuộn).
 *
 * Đề bài    : Tìm mọi vị trí của P trong T.
 * Ý tưởng   : Băm đa thức h(s) = s[0]*B^(M-1) + s[1]*B^(M-2) + ... + s[M-1]  (mod MOD).
 *             Khi trượt cửa sổ sang phải 1 ô, cập nhật O(1):
 *                 h_new = (h_old - s[i]*B^(M-1)) * B + s[i+M]
 *             So hash trước, chỉ khi hash bằng nhau mới so sánh chuỗi thật (tránh sai do va chạm hash).
 *             Ưu điểm lớn: tìm NHIỀU mẫu cùng độ dài một lúc (cho hash của các mẫu vào set).
 * Độ phức tạp: Trung bình O(N + M); xấu nhất O(N * M) nếu va chạm liên tục (rất hiếm với MOD lớn)
 * Lưu ý     : Phép nhân hai số < 2^31 vừa long long; MOD = 1e9+7, B = 131. Luôn cộng MOD trước khi % để không âm.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_rabin_karp.cpp -o rabin_karp
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::vector<size_t> rabin_karp(const std::string &text, const std::string &pat) {
    const long long MOD = 1000000007LL, B = 131;
    std::vector<size_t> res;
    const size_t n = text.size(), m = pat.size();
    if (m == 0 || m > n) return res;
    long long hp = 0, ht = 0, power = 1; // power = B^(m-1)
    for (size_t i = 0; i < m; ++i) {
        hp = (hp * B + static_cast<unsigned char>(pat[i])) % MOD;
        ht = (ht * B + static_cast<unsigned char>(text[i])) % MOD;
        if (i + 1 < m) power = power * B % MOD;
    }
    for (size_t i = 0;; ++i) {
        if (hp == ht && text.compare(i, m, pat) == 0) res.push_back(i); // Xác nhận khi hash trùng
        if (i + m >= n) break;
        ht = (ht - static_cast<unsigned char>(text[i]) * power % MOD + MOD) % MOD;
        ht = (ht * B + static_cast<unsigned char>(text[i + m])) % MOD;
    }
    return res;
}

int main() {
    auto r = rabin_karp("GEEKS FOR GEEKS", "GEEK");
    std::cout << "\"GEEK\" xuat hien tai: ";
    for (size_t p : r) std::cout << p << ' ';
    std::cout << '\n';
    assert(r == std::vector<size_t>({0, 10}));

    std::mt19937 rng(109);
    for (int t = 0; t < 1000; ++t) {
        std::string text(rng() % 50, 'a'), pat(1 + rng() % 5, 'a');
        for (char &c : text) c = static_cast<char>('a' + rng() % 3);
        for (char &c : pat) c = static_cast<char>('a' + rng() % 3);
        std::vector<size_t> expected;
        for (size_t i = 0; i + pat.size() <= text.size(); ++i)
            if (text.compare(i, pat.size(), pat) == 0) expected.push_back(i);
        assert(rabin_karp(text, pat) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
