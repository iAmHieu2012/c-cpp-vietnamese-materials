/**
 * @file 02_power_set.cpp
 * @brief Thuật toán 11.2 - Sinh mọi tập con (Power Set): quay lui "chọn / không chọn", bitmask, và tập con khi có phần tử trùng.
 *
 * Đề bài    : (a) Liệt kê 2^n tập con của n phần tử phân biệt.
 *             (b) Subsets II: mảng có phần tử TRÙNG, liệt kê tập con không lặp lại.
 * Ý tưởng   : (a) Quay lui: tại phần tử i, nhánh 1 không lấy, nhánh 2 lấy. Hoặc mỗi số mask 0..2^n - 1 là một tập con.
 *             (b) Sắp xếp; trong cùng MỘT tầng đệ quy, bỏ qua phần tử bằng phần tử ngay trước nó
 *                 (i > start && a[i] == a[i-1]) -> chỉ phần tử đầu tiên của một nhóm trùng được làm "điểm rẽ".
 *             Khuôn mẫu quay lui: chọn -> đệ quy -> HỦY chọn (pop_back).
 * Độ phức tạp: O(n * 2^n)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_power_set.cpp -o power_set
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>

using Sets = std::vector<std::vector<int>>;

static void backtrack(const std::vector<int> &a, size_t start, std::vector<int> &cur, Sets &out) {
    out.push_back(cur); // Mỗi nút của cây đệ quy là một tập con
    for (size_t i = start; i < a.size(); ++i) {
        if (i > start && a[i] == a[i - 1]) continue; // Bỏ nhánh trùng (cần a đã sắp xếp)
        cur.push_back(a[i]);
        backtrack(a, i + 1, cur, out);
        cur.pop_back();
    }
}

Sets subsets(std::vector<int> a) {
    std::sort(a.begin(), a.end());
    Sets out;
    std::vector<int> cur;
    backtrack(a, 0, cur, out);
    return out;
}

Sets subsets_bitmask(const std::vector<int> &a) {
    Sets out;
    for (int mask = 0; mask < (1 << a.size()); ++mask) {
        std::vector<int> s;
        for (size_t i = 0; i < a.size(); ++i) if (mask >> i & 1) s.push_back(a[i]);
        out.push_back(s);
    }
    return out;
}

int main() {
    auto s = subsets({1, 2, 2});
    std::cout << "Tap con cua {1, 2, 2}:";
    for (auto &x : s) {
        std::cout << " {";
        for (size_t i = 0; i < x.size(); ++i) std::cout << (i ? "," : "") << x[i];
        std::cout << '}';
    }
    std::cout << '\n';
    assert(s.size() == 6);
    assert(subsets({1, 2, 3}).size() == 8 && subsets_bitmask({1, 2, 3}).size() == 8);

    std::mt19937 rng(502);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> v(rng() % 9);
        for (int &x : v) x = static_cast<int>(rng() % 4);
        std::set<std::vector<int>> expected;
        for (auto x : subsets_bitmask(v)) { std::sort(x.begin(), x.end()); expected.insert(x); }
        auto got = subsets(v);
        assert(got.size() == expected.size() && std::set<std::vector<int>>(got.begin(), got.end()) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
