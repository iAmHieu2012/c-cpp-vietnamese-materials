/**
 * @file 06_combination_sum.cpp
 * @brief Thuật toán 11.6 - Combination Sum I (dùng lại không giới hạn) và II (mỗi số một lần, mảng có trùng).
 *
 * Đề bài    : Liệt kê các tổ hợp có tổng đúng target.
 *             (I) candidates phân biệt, mỗi số dùng nhiều lần: [2,3,6,7], 7 -> [2,2,3], [7].
 *             (II) candidates có thể trùng, mỗi phần tử dùng tối đa 1 lần, không lặp tổ hợp.
 * Ý tưởng   : Sắp xếp tăng dần để CẮT NHÁNH: khi candidates[i] > phần còn lại thì mọi số sau cũng lớn hơn -> break.
 *             (I) đệ quy tiếp từ i (cho phép dùng lại). (II) đệ quy từ i + 1 và bỏ trùng trong cùng tầng như bài 11.2.
 * Độ phức tạp: Hàm mũ (phụ thuộc số lời giải), cắt nhánh giúp rất nhiều trong thực tế
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_combination_sum.cpp -o combination_sum
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>

using Combos = std::vector<std::vector<int>>;

static void search(const std::vector<int> &c, size_t start, int remain, bool reuse, std::vector<int> &cur, Combos &out) {
    if (remain == 0) { out.push_back(cur); return; }
    for (size_t i = start; i < c.size(); ++i) {
        if (c[i] > remain) break;                              // Cắt nhánh nhờ đã sắp xếp
        if (!reuse && i > start && c[i] == c[i - 1]) continue; // Bỏ trùng (bài II)
        cur.push_back(c[i]);
        search(c, reuse ? i : i + 1, remain - c[i], reuse, cur, out);
        cur.pop_back();
    }
}

Combos combination_sum(std::vector<int> c, int target, bool reuse) {
    std::sort(c.begin(), c.end());
    Combos out;
    std::vector<int> cur;
    search(c, 0, target, reuse, cur, out);
    return out;
}

int main() {
    auto r1 = combination_sum({2, 3, 6, 7}, 7, true);
    auto r2 = combination_sum({10, 1, 2, 7, 6, 1, 5}, 8, false);
    std::cout << "Combination Sum I: " << r1.size() << " to hop, II: " << r2.size() << " to hop\n";
    assert(r1 == Combos({{2, 2, 3}, {7}}));
    assert(r2 == Combos({{1, 1, 6}, {1, 2, 5}, {1, 7}, {2, 6}}));

    std::mt19937 rng(506);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> c(1 + rng() % 8);
        for (int &x : c) x = 1 + static_cast<int>(rng() % 6);
        int target = 1 + static_cast<int>(rng() % 12);
        std::set<std::vector<int>> expected; // Vét cạn mọi tập con (bài II)
        for (int mask = 0; mask < (1 << c.size()); ++mask) {
            std::vector<int> s;
            int sum = 0;
            for (size_t i = 0; i < c.size(); ++i) if (mask >> i & 1) { s.push_back(c[i]); sum += c[i]; }
            std::sort(s.begin(), s.end());
            if (sum == target) expected.insert(s);
        }
        auto got = combination_sum(c, target, false);
        assert(got.size() == expected.size() && std::set<std::vector<int>>(got.begin(), got.end()) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
