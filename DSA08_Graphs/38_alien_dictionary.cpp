/**
 * @file 38_alien_dictionary.cpp
 * @brief Thuật toán 8.38 - Từ điển người ngoài hành tinh: suy ra thứ tự chữ cái từ danh sách từ đã sắp xếp.
 *
 * Đề bài    : Danh sách từ đã được sắp theo thứ tự từ điển của một bảng chữ cái lạ. Suy ra một thứ tự chữ cái
 *             hợp lệ; trả về "" nếu mâu thuẫn.
 * Ý tưởng   : So từng cặp từ KỀ NHAU: ký tự khác nhau ĐẦU TIÊN cho một ràng buộc a < b -> cạnh a -> b.
 *             Sau đó sắp xếp topo (Kahn). Có chu trình -> mâu thuẫn.
 *             Trường hợp đặc biệt: từ dài đứng trước tiền tố của chính nó ("abc" trước "ab") -> không hợp lệ.
 * Độ phức tạp: O(tổng độ dài các từ + 26^2)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 38_alien_dictionary.cpp -o alien_dictionary
 */

#include <array>
#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

std::string alien_order(const std::vector<std::string> &words) {
    std::array<std::array<bool, 26>, 26> edge{};
    std::array<bool, 26> present{};
    std::array<int, 26> indeg{};
    for (auto &w : words) for (char c : w) present[c - 'a'] = true;
    for (size_t i = 0; i + 1 < words.size(); ++i) {
        const std::string &a = words[i], &b = words[i + 1];
        size_t k = 0;
        while (k < a.size() && k < b.size() && a[k] == b[k]) ++k;
        if (k == a.size() || k == b.size()) {
            if (a.size() > b.size()) return ""; // "abc" đứng trước "ab"
            continue;
        }
        int x = a[k] - 'a', y = b[k] - 'a';
        if (!edge[x][y]) { edge[x][y] = true; ++indeg[y]; }
    }
    std::queue<int> q;
    int total = 0;
    for (int c = 0; c < 26; ++c) if (present[c]) { ++total; if (!indeg[c]) q.push(c); }
    std::string order;
    while (!q.empty()) {
        int c = q.front();
        q.pop();
        order += static_cast<char>('a' + c);
        for (int d = 0; d < 26; ++d)
            if (edge[c][d] && --indeg[d] == 0) q.push(d);
    }
    return static_cast<int>(order.size()) == total ? order : "";
}

static bool consistent(const std::vector<std::string> &words, const std::string &order) {
    std::array<int, 26> rank{};
    for (size_t i = 0; i < order.size(); ++i) rank[order[i] - 'a'] = static_cast<int>(i);
    for (size_t i = 0; i + 1 < words.size(); ++i) {
        const std::string &a = words[i], &b = words[i + 1];
        size_t k = 0;
        while (k < a.size() && k < b.size() && a[k] == b[k]) ++k;
        if (k < a.size() && k < b.size() && rank[a[k] - 'a'] > rank[b[k] - 'a']) return false;
    }
    return true;
}

int main() {
    std::vector<std::string> w = {"wrt", "wrf", "er", "ett", "rftt"};
    std::string o = alien_order(w);
    std::cout << "Thu tu chu cai: " << o << '\n';
    assert(o.size() == 5 && consistent(w, o)); // Ràng buộc: t < f, w < e, r < t, e < r
    assert(alien_order({"z", "x", "z"}).empty()); // z < x và x < z: mâu thuẫn
    assert(alien_order({"abc", "ab"}).empty());
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
