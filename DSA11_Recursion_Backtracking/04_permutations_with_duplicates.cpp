/**
 * @file 04_permutations_with_duplicates.cpp
 * @brief Thuật toán 11.4 - Hoán vị KHÔNG LẶP khi mảng có phần tử trùng (Permutations II).
 *
 * Đề bài    : {1, 1, 2} -> 112, 121, 211 (3 hoán vị, không phải 3! = 6).
 * Ý tưởng   : Sắp xếp, rồi khi chọn phần tử cho một vị trí: bỏ qua a[i] nếu a[i] == a[i-1] VÀ a[i-1] CHƯA được dùng.
 *             Quy tắc này buộc các phần tử bằng nhau luôn được dùng theo thứ tự xuất hiện -> mỗi hoán vị
 *             chỉ sinh đúng một lần, cắt nhánh ngay thay vì sinh rồi lọc bằng set.
 *             Số hoán vị = n! / (c1! c2! ... ) với ci là số lần lặp của từng giá trị.
 * Độ phức tạp: O(n * số hoán vị khác nhau)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_permutations_with_duplicates.cpp -o permutations_unique
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

static void gen(const std::vector<int> &a, std::vector<bool> &used, std::vector<int> &cur, std::vector<std::vector<int>> &out) {
    if (cur.size() == a.size()) { out.push_back(cur); return; }
    for (size_t i = 0; i < a.size(); ++i) {
        if (used[i] || (i > 0 && a[i] == a[i - 1] && !used[i - 1])) continue;
        used[i] = true;
        cur.push_back(a[i]);
        gen(a, used, cur, out);
        cur.pop_back();
        used[i] = false;
    }
}

std::vector<std::vector<int>> unique_permutations(std::vector<int> a) {
    std::sort(a.begin(), a.end());
    std::vector<std::vector<int>> out;
    std::vector<bool> used(a.size(), false);
    std::vector<int> cur;
    gen(a, used, cur, out);
    return out;
}

int main() {
    auto p = unique_permutations({1, 1, 2});
    std::cout << "Hoan vi khong lap cua {1,1,2}:";
    for (auto &x : p) std::cout << ' ' << x[0] << x[1] << x[2];
    std::cout << '\n';
    assert(p.size() == 3);
    assert(unique_permutations({1, 1, 2, 2}).size() == 6); // 4! / (2! 2!)

    std::mt19937 rng(504);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> v(rng() % 8);
        for (int &x : v) x = static_cast<int>(rng() % 3);
        std::vector<int> s = v;
        std::sort(s.begin(), s.end());
        std::vector<std::vector<int>> ref;
        do ref.push_back(s); while (std::next_permutation(s.begin(), s.end())); // next_permutation tự bỏ trùng
        assert(unique_permutations(v) == ref);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
