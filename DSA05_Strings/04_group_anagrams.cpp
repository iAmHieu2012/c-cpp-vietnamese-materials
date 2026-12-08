/**
 * @file 04_group_anagrams.cpp
 * @brief Thuật toán 5.4 - Gom nhóm các từ là anagram của nhau (Hash Map với khóa chuẩn hóa).
 *
 * Đề bài    : ["eat","tea","tan","ate","nat","bat"] -> [["ate","eat","tea"], ["nat","tan"], ["bat"]].
 * Ý tưởng   : Hai từ là anagram khi và chỉ khi có cùng "dạng chuẩn". Dạng chuẩn có thể là:
 *             - Chuỗi đã sắp xếp ("eat" -> "aet"): O(K log K) mỗi từ.
 *             - Chữ ký tần suất 26 chữ cái ("#1#0#0#0#1...") : O(K) mỗi từ.
 *             Dùng dạng chuẩn làm khóa hash map, giá trị là danh sách từ.
 * Độ phức tạp: O(N * K log K) với N từ, mỗi từ dài K
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_group_anagrams.cpp -o group_anagrams
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

std::vector<std::vector<std::string>> group_anagrams(const std::vector<std::string> &words) {
    std::unordered_map<std::string, std::vector<std::string>> groups;
    for (const auto &w : words) {
        std::string key = w;
        std::sort(key.begin(), key.end());
        groups[key].push_back(w);
    }
    std::vector<std::vector<std::string>> res;
    for (auto &[key, list] : groups) {
        std::sort(list.begin(), list.end()); // Chuẩn hóa để in và so sánh dễ
        res.push_back(std::move(list));
    }
    std::sort(res.begin(), res.end());
    return res;
}

int main() {
    auto g = group_anagrams({"eat", "tea", "tan", "ate", "nat", "bat"});
    for (auto &grp : g) {
        std::cout << "[ ";
        for (auto &w : grp) std::cout << w << ' ';
        std::cout << "] ";
    }
    std::cout << '\n';
    std::vector<std::vector<std::string>> expected = {{"ate", "eat", "tea"}, {"bat"}, {"nat", "tan"}};
    assert(g == expected);
    assert(group_anagrams({""}) == std::vector<std::vector<std::string>>({{""}}));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
