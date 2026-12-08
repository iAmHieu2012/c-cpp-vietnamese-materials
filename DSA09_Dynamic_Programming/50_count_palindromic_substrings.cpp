/**
 * @file 50_count_palindromic_substrings.cpp
 * @brief Thuật toán 9.50 - Đếm chuỗi con đối xứng và truy vấn "s[l..r] có đối xứng không?" O(1) bằng bảng DP.
 *
 * Đề bài    : (a) Đếm số chuỗi con LIÊN TIẾP là palindrome (tính theo vị trí): "aaa" -> 6.
 *             (b) Trả lời nhiều truy vấn "s[l..r] có phải palindrome?" trong O(1).
 * Ý tưởng   : pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i+1][j-1]). Duyệt i GIẢM dần để pal[i+1][..] đã có.
 *             Đếm = số ô true. Bảng O(N^2) bộ nhớ trả lời mọi truy vấn O(1).
 *             (Chỉ cần đếm thì "mở rộng từ tâm" O(1) bộ nhớ hoặc Manacher O(N) ở nhóm 5 tốt hơn.)
 *             Bảng pal này cũng là bước tiền xử lý cho bài 9.28.
 * Độ phức tạp: O(N^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 50_count_palindromic_substrings.cpp -o count_palindromic_substrings
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

class PalindromeTable {
public:
    explicit PalindromeTable(const std::string &s) : n_(static_cast<int>(s.size())), pal_(n_, std::vector<bool>(n_, false)) {
        for (int i = n_ - 1; i >= 0; --i)
            for (int j = i; j < n_; ++j)
                if (s[i] == s[j] && (j - i < 2 || pal_[i + 1][j - 1])) { pal_[i][j] = true; ++count_; }
    }
    bool is_palindrome(int l, int r) const { return pal_[l][r]; }
    long long count() const { return count_; }

private:
    int n_;
    std::vector<std::vector<bool>> pal_;
    long long count_ = 0;
};

int main() {
    PalindromeTable t("abaab");
    std::cout << "\"abaab\" co " << t.count() << " chuoi con doi xung; s[1..4] = \"baab\" doi xung? " << t.is_palindrome(1, 4) << '\n';
    assert(PalindromeTable("aaa").count() == 6 && PalindromeTable("abc").count() == 3);
    assert(t.count() == 8 && t.is_palindrome(1, 4) && !t.is_palindrome(0, 4));

    std::mt19937 rng(350);
    for (int k = 0; k < 300; ++k) {
        std::string s(1 + rng() % 20, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        PalindromeTable p(s);
        long long cnt = 0;
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t j = i; j < s.size(); ++j) {
                std::string u = s.substr(i, j - i + 1);
                bool pal = std::string(u.rbegin(), u.rend()) == u;
                cnt += pal;
                assert(p.is_palindrome(static_cast<int>(i), static_cast<int>(j)) == pal);
            }
        assert(p.count() == cnt);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
