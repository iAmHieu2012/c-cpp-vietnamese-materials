/**
 * @file 11_mo_algorithm.cpp
 * @brief Thuật toán 7.11 - Thuật toán Mo: trả lời OFFLINE các truy vấn đoạn "số giá trị phân biệt trong [l, r]".
 *
 * Đề bài    : Mảng tĩnh N phần tử, Q truy vấn: có bao nhiêu giá trị khác nhau trong a[l..r]?
 *             Không có cấu trúc "ghép" đơn giản như tổng/min -> Segment Tree thường khó dùng.
 * Ý tưởng   : Biết được tất cả truy vấn từ trước (offline), ta được quyền xử lý theo thứ tự tùy ý.
 *             Duy trì một cửa sổ [cur_l, cur_r] với bảng đếm; dịch hai đầu cửa sổ từng bước (add/remove O(1)).
 *             Sắp xếp truy vấn theo (khối của l, r) với khối kích thước B = sqrt(N):
 *             - Trong cùng khối, r tăng dần -> r đi tổng cộng O(N) mỗi khối.
 *             - l chỉ dao động trong một khối -> O(B) mỗi truy vấn.
 *             Mẹo: khối lẻ sắp r giảm dần ("đường zigzag") giúp nhanh hơn khoảng 2 lần trong thực tế.
 * Độ phức tạp: O((N + Q) sqrt N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_mo_algorithm.cpp -o mo_algorithm
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>

struct Query {
    int l, r, idx;
};

std::vector<int> distinct_in_ranges(const std::vector<int> &a, std::vector<Query> qs) {
    const int n = static_cast<int>(a.size());
    const int B = std::max(1, static_cast<int>(std::sqrt(n)));
    std::sort(qs.begin(), qs.end(), [B](const Query &x, const Query &y) {
        int bx = x.l / B, by = y.l / B;
        if (bx != by) return bx < by;
        return (bx & 1) ? x.r > y.r : x.r < y.r;
    });
    // Nén giá trị về 0..K-1 để đếm bằng mảng thay vì hash map
    std::vector<int> vals(a);
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    std::vector<int> c(n);
    for (int i = 0; i < n; ++i) c[i] = static_cast<int>(std::lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());

    std::vector<int> cnt(vals.size(), 0), ans(qs.size());
    int cur_l = 0, cur_r = -1, distinct = 0;
    auto add = [&](int i) { if (cnt[c[i]]++ == 0) ++distinct; };
    auto remove = [&](int i) { if (--cnt[c[i]] == 0) --distinct; };
    for (const Query &q : qs) {
        while (cur_r < q.r) add(++cur_r); // Mở rộng trước, thu hẹp sau để cửa sổ không bao giờ "âm"
        while (cur_l > q.l) add(--cur_l);
        while (cur_r > q.r) remove(cur_r--);
        while (cur_l < q.l) remove(cur_l++);
        ans[q.idx] = distinct;
    }
    return ans;
}

int main() {
    std::vector<int> a = {1, 1, 2, 1, 3};
    auto r = distinct_in_ranges(a, {{0, 4, 0}, {1, 3, 1}, {2, 4, 2}, {0, 1, 3}});
    std::cout << "So gia tri phan biet: ";
    for (int x : r) std::cout << x << ' ';
    std::cout << '\n';
    assert(r == std::vector<int>({3, 2, 3, 1}));

    std::mt19937 rng(181);
    for (int t = 0; t < 30; ++t) {
        int n = 1 + static_cast<int>(rng() % 200);
        std::vector<int> v(n);
        for (int &x : v) x = static_cast<int>(rng() % 20) * 1000 - 5000; // Giá trị lớn, có âm -> cần nén
        std::vector<Query> qs(300);
        for (int i = 0; i < 300; ++i) {
            int l = static_cast<int>(rng() % n), rr = static_cast<int>(rng() % n);
            if (l > rr) std::swap(l, rr);
            qs[i] = {l, rr, i};
        }
        auto got = distinct_in_ranges(v, qs);
        for (auto &q : qs) assert(got[q.idx] == static_cast<int>(std::set<int>(v.begin() + q.l, v.begin() + q.r + 1).size()));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
