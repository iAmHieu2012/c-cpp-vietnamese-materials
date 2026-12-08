/**
 * @file 11_manacher.cpp
 * @brief Thuật toán 5.11 - Manacher: mọi palindrome tâm i trong O(N), chuỗi con đối xứng dài nhất, đếm palindrome.
 *
 * Đề bài    : (a) Chuỗi con đối xứng dài nhất trong O(N). (b) Đếm số chuỗi con đối xứng (tính theo vị trí).
 * Ý tưởng   : Chèn '#' giữa các ký tự ("aba" -> "#a#b#a#") để mọi palindrome đều có độ dài lẻ.
 *             d[i] = bán kính palindrome lớn nhất tâm i. Duy trì palindrome [l, r] có r lớn nhất:
 *             nếu i < r thì i đối xứng với j = l + r - i qua tâm, nên d[i] >= min(d[j], r - i + 1).
 *             Chỉ mở rộng tiếp phần vượt r -> r chỉ tăng -> O(N) (cùng tinh thần với Z-Algorithm).
 *             Trên chuỗi đã chèn, d[i] - 1 chính là độ dài palindrome tương ứng trong chuỗi gốc.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_manacher.cpp -o manacher
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// d[i] = bán kính (tính cả tâm) trên chuỗi đã chèn '#', độ dài 2N + 1
std::vector<int> manacher(const std::string &s) {
    std::string t = "#";
    for (char c : s) { t += c; t += '#'; }
    const int n = static_cast<int>(t.size());
    std::vector<int> d(n, 0);
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 1 : std::min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && t[i - k] == t[i + k]) ++k;
        d[i] = k;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    return d;
}

std::string longest_palindrome(const std::string &s) {
    auto d = manacher(s);
    int best = 0, center = 0;
    for (int i = 0; i < static_cast<int>(d.size()); ++i)
        if (d[i] - 1 > best) { best = d[i] - 1; center = i; }
    return s.substr((center - best) / 2, best); // Quy đổi vị trí từ chuỗi chèn về chuỗi gốc
}

long long count_palindromes(const std::string &s) {
    long long total = 0;
    for (int r : manacher(s)) total += r / 2; // Mỗi tâm đóng góp floor(r / 2) palindrome khác rỗng
    return total;
}

int main() {
    std::cout << "forgeeksskeegfor -> " << longest_palindrome("forgeeksskeegfor") << '\n';
    assert(longest_palindrome("forgeeksskeegfor") == "geeksskeeg");
    assert(count_palindromes("aaa") == 6 && count_palindromes("abc") == 3);

    std::mt19937 rng(111);
    for (int t = 0; t < 500; ++t) {
        std::string s(rng() % 25, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        long long cnt = 0;
        size_t best = 0;
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t j = i; j < s.size(); ++j) {
                std::string u = s.substr(i, j - i + 1);
                if (std::string(u.rbegin(), u.rend()) == u) { ++cnt; best = std::max(best, u.size()); }
            }
        std::string got = longest_palindrome(s);
        assert(count_palindromes(s) == cnt && got.size() == best && std::string(got.rbegin(), got.rend()) == got);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
