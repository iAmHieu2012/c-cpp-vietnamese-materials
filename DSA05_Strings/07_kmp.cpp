/**
 * @file 07_kmp.cpp
 * @brief Thuật toán 5.7 - Knuth-Morris-Pratt (KMP): tìm mẫu trong O(N + M) với mảng tiền tố (prefix function).
 *
 * Đề bài    : Tìm mọi vị trí xuất hiện của P trong T, bảo đảm O(N + M) ở MỌI trường hợp.
 * Ý tưởng   : pi[i] = độ dài tiền tố thực sự dài nhất của P[0..i] đồng thời là hậu tố của P[0..i].
 *             Ví dụ P = "ABABC": pi = [0, 0, 1, 2, 0].
 *             Khi so sai ở P[j], không lùi con trỏ văn bản mà nhảy j = pi[j - 1]: phần đã khớp có
 *             hậu tố trùng với tiền tố của P nên không cần so lại.
 *             Mẹo: tính pi của chuỗi P + '#' + T, vị trí nào có pi == M là một lần khớp.
 * Độ phức tạp: O(N + M) thời gian | O(M) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_kmp.cpp -o kmp
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::vector<int> prefix_function(const std::string &p) {
    std::vector<int> pi(p.size(), 0);
    for (size_t i = 1; i < p.size(); ++i) {
        int k = pi[i - 1];
        while (k > 0 && p[i] != p[k]) k = pi[k - 1]; // Lùi về tiền tố-hậu tố ngắn hơn
        if (p[i] == p[k]) ++k;
        pi[i] = k;
    }
    return pi;
}

std::vector<size_t> kmp_search(const std::string &text, const std::string &pat) {
    std::vector<size_t> res;
    if (pat.empty()) return res;
    std::vector<int> pi = prefix_function(pat);
    int j = 0; // số ký tự của pat đang khớp
    for (size_t i = 0; i < text.size(); ++i) {
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) ++j;
        if (j == static_cast<int>(pat.size())) {
            res.push_back(i + 1 - pat.size());
            j = pi[j - 1]; // Tiếp tục tìm lần khớp chồng lấn
        }
    }
    return res;
}

int main() {
    auto pi = prefix_function("ABABCABAB");
    std::cout << "pi(\"ABABCABAB\") = ";
    for (int x : pi) std::cout << x << ' ';
    std::cout << '\n';
    assert(pi == std::vector<int>({0, 0, 1, 2, 0, 1, 2, 3, 4}));
    assert(kmp_search("ABABDABACDABABCABAB", "ABABCABAB") == std::vector<size_t>({10}));
    assert(kmp_search("aaaaa", "aa") == std::vector<size_t>({0, 1, 2, 3}));

    std::mt19937 rng(107);
    for (int t = 0; t < 1000; ++t) {
        std::string text(rng() % 40, 'a'), pat(1 + rng() % 4, 'a');
        for (char &c : text) c = static_cast<char>('a' + rng() % 2);
        for (char &c : pat) c = static_cast<char>('a' + rng() % 2);
        std::vector<size_t> expected;
        for (size_t i = 0; i + pat.size() <= text.size(); ++i)
            if (text.compare(i, pat.size(), pat) == 0) expected.push_back(i);
        assert(kmp_search(text, pat) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
