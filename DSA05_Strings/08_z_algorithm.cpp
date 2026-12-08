/**
 * @file 08_z_algorithm.cpp
 * @brief Thuật toán 5.8 - Z-Algorithm: mảng Z và ứng dụng tìm mẫu, đếm chu kỳ chuỗi.
 *
 * Đề bài    : z[i] = độ dài tiền tố chung dài nhất của s và s[i..]. Dùng để tìm P trong T.
 * Ý tưởng   : Duy trì "hộp Z" [l, r) = đoạn khớp với tiền tố có r lớn nhất đã biết.
 *             Với i < r: s[i..r) giống s[i-l .. r-l) nên z[i] >= min(r - i, z[i - l]) -> khởi đầu từ đó,
 *             chỉ so tiếp phần vượt quá r. Con trỏ r chỉ tăng -> tổng O(N).
 *             Tìm mẫu: tính Z của P + '$' + T; vị trí có z == |P| là một lần khớp.
 *             Chu kỳ nhỏ nhất: độ dài p nhỏ nhất mà p | N và z[p] == N - p ("abcabcabc" có chu kỳ 3).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_z_algorithm.cpp -o z_algorithm
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::vector<int> z_function(const std::string &s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> z(n, 0);
    if (n) z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}

std::vector<size_t> z_search(const std::string &text, const std::string &pat) {
    std::vector<size_t> res;
    if (pat.empty()) return res;
    std::string s = pat + '\x01' + text; // Ký tự phân cách không xuất hiện trong dữ liệu
    std::vector<int> z = z_function(s);
    for (size_t i = pat.size() + 1; i < s.size(); ++i)
        if (z[i] >= static_cast<int>(pat.size())) res.push_back(i - pat.size() - 1);
    return res;
}

int smallest_period(const std::string &s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> z = z_function(s);
    for (int p = 1; p < n; ++p)
        if (n % p == 0 && z[p] == n - p) return p;
    return n;
}

int main() {
    auto z = z_function("aabxaab");
    std::cout << "Z(\"aabxaab\") = ";
    for (int x : z) std::cout << x << ' ';
    std::cout << '\n';
    assert(z == std::vector<int>({7, 1, 0, 0, 3, 1, 0}));
    assert(smallest_period("abcabcabc") == 3 && smallest_period("abcab") == 5 && smallest_period("aaaa") == 1);

    std::mt19937 rng(108);
    for (int t = 0; t < 1000; ++t) {
        std::string text(rng() % 40, 'a'), pat(1 + rng() % 4, 'a');
        for (char &c : text) c = static_cast<char>('a' + rng() % 2);
        for (char &c : pat) c = static_cast<char>('a' + rng() % 2);
        std::vector<size_t> expected;
        for (size_t i = 0; i + pat.size() <= text.size(); ++i)
            if (text.compare(i, pat.size(), pat) == 0) expected.push_back(i);
        assert(z_search(text, pat) == expected);
        auto zt = z_function(text);
        for (size_t i = 1; i < text.size(); ++i) { // Đối chiếu định nghĩa
            int k = 0;
            while (i + k < text.size() && text[k] == text[i + k]) ++k;
            assert(zt[i] == k);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
