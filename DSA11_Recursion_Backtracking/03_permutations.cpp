/**
 * @file 03_permutations.cpp
 * @brief Thuật toán 11.3 - Sinh mọi hoán vị: quay lui với mảng đánh dấu và bằng cách hoán đổi tại chỗ.
 *
 * Đề bài    : Liệt kê n! hoán vị của n phần tử phân biệt.
 * Ý tưởng   : - Đánh dấu: ở vị trí k, thử mọi phần tử chưa dùng; dùng xong thì bỏ đánh dấu. Ra thứ tự từ điển.
 *             - Hoán đổi: ở vị trí k, lần lượt đổi a[k] với a[i] (i >= k), đệ quy k + 1, rồi đổi lại. Không cần mảng phụ.
 *             Số hoán vị tăng cực nhanh: 10! = 3.6 triệu, 13! = 6.2 tỷ -> quay lui chỉ khả thi với n nhỏ.
 * Độ phức tạp: O(n * n!)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_permutations.cpp -o permutations
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <set>
#include <utility>
#include <vector>

using Perms = std::vector<std::vector<int>>;

static void by_marking(const std::vector<int> &a, std::vector<bool> &used, std::vector<int> &cur, Perms &out) {
    if (cur.size() == a.size()) { out.push_back(cur); return; }
    for (size_t i = 0; i < a.size(); ++i) {
        if (used[i]) continue;
        used[i] = true;
        cur.push_back(a[i]);
        by_marking(a, used, cur, out);
        cur.pop_back();
        used[i] = false;
    }
}

static void by_swapping(std::vector<int> &a, size_t k, Perms &out) {
    if (k == a.size()) { out.push_back(a); return; }
    for (size_t i = k; i < a.size(); ++i) {
        std::swap(a[k], a[i]);
        by_swapping(a, k + 1, out);
        std::swap(a[k], a[i]); // Khôi phục
    }
}

int main() {
    std::vector<int> a = {1, 2, 3};
    Perms p1, p2;
    std::vector<bool> used(3, false);
    std::vector<int> cur;
    by_marking(a, used, cur, p1);
    by_swapping(a, 0, p2);
    std::cout << "Hoan vi cua {1,2,3}:";
    for (auto &p : p1) std::cout << ' ' << p[0] << p[1] << p[2];
    std::cout << '\n';
    assert(p1.size() == 6 && std::is_sorted(p1.begin(), p1.end())); // Thứ tự từ điển

    for (int n = 0; n <= 7; ++n) {
        std::vector<int> v(n);
        std::iota(v.begin(), v.end(), 0);
        Perms x, y, ref;
        std::vector<bool> u(n, false);
        std::vector<int> c;
        by_marking(v, u, c, x);
        by_swapping(v, 0, y);
        do ref.push_back(v); while (std::next_permutation(v.begin(), v.end()));
        assert(x == ref && std::set<std::vector<int>>(y.begin(), y.end()) == std::set<std::vector<int>>(ref.begin(), ref.end()));
        assert(y.size() == ref.size());
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
