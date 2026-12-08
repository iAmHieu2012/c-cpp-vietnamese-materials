/**
 * @file 06_naive_pattern_search.cpp
 * @brief Thuật toán 5.6 - Tìm mọi vị trí xuất hiện của mẫu P trong văn bản T: cách vét cạn (Naive).
 *
 * Đề bài    : Liệt kê mọi vị trí i mà T[i .. i+M-1] == P (N = |T|, M = |P|).
 * Ý tưởng   : Thử từng vị trí bắt đầu, so sánh từng ký tự, dừng ở ký tự sai đầu tiên.
 *             Đây là mốc để so sánh với KMP, Z, Rabin-Karp ở các bài sau.
 * Độ phức tạp: Xấu nhất O(N * M), ví dụ T = "aaaa...a", P = "aa...ab".
 *             Trung bình với văn bản ngẫu nhiên lại rất nhanh (thường sai ngay ký tự đầu).
 *             std::string::find dùng ý tưởng tương tự (đã tối ưu bằng memchr/memcmp).
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_naive_pattern_search.cpp -o naive_pattern_search
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

std::vector<size_t> naive_search(const std::string &text, const std::string &pat) {
    std::vector<size_t> res;
    if (pat.empty() || pat.size() > text.size()) return res;
    for (size_t i = 0; i + pat.size() <= text.size(); ++i) {
        size_t j = 0;
        while (j < pat.size() && text[i + j] == pat[j]) ++j;
        if (j == pat.size()) res.push_back(i);
    }
    return res;
}

// Cách dùng std::string::find để liệt kê mọi vị trí (kể cả chồng lấn)
std::vector<size_t> find_all_stl(const std::string &text, const std::string &pat) {
    std::vector<size_t> res;
    if (pat.empty()) return res;
    for (size_t pos = text.find(pat); pos != std::string::npos; pos = text.find(pat, pos + 1)) res.push_back(pos);
    return res;
}

int main() {
    auto r = naive_search("AABAACAADAABAABA", "AABA");
    std::cout << "\"AABA\" xuat hien tai: ";
    for (size_t p : r) std::cout << p << ' ';
    std::cout << '\n';
    assert(r == std::vector<size_t>({0, 9, 12}));
    assert(naive_search("aaaa", "aa") == std::vector<size_t>({0, 1, 2})); // Chồng lấn
    assert(naive_search("abc", "abcd").empty());
    assert(naive_search("AABAACAADAABAABA", "AABA") == find_all_stl("AABAACAADAABAABA", "AABA"));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
