/**
 * @file 23_floor_ceil_bst.cpp
 * @brief Thuật toán 6.23 - Floor/Ceil trong BST và đếm số khóa trong khoảng [lo, hi].
 *
 * Đề bài    : floor(x) = khóa lớn nhất <= x; ceil(x) = khóa nhỏ nhất >= x (không có thì báo).
 *             range_count(lo, hi) = số khóa trong [lo, hi], chỉ ghé các nút cần thiết.
 * Ý tưởng   : Floor: đi từ gốc; nếu key <= x thì key là ứng viên, thử tìm ứng viên lớn hơn ở bên PHẢI;
 *             ngược lại đi sang TRÁI. Ceil đối xứng.
 *             Range: chỉ đi xuống trái nếu key > lo, chỉ đi xuống phải nếu key < hi (cắt tỉa nhánh).
 * Độ phức tạp: floor/ceil O(H) | range O(H + K) với K số khóa trong khoảng
 *             Trong STL: std::set::upper_bound / lower_bound.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 23_floor_ceil_bst.cpp -o floor_ceil_bst
 */

#include <cassert>
#include <iostream>
#include <iterator>
#include <optional>
#include <random>
#include <set>

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
};

Node *insert(Node *n, int key) {
    if (!n) return new Node{key};
    if (key < n->key) n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    return n;
}
static void destroy(Node *n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

std::optional<int> floor_key(const Node *n, int x) {
    std::optional<int> best;
    while (n) {
        if (n->key == x) return x;
        if (n->key < x) { best = n->key; n = n->right; }
        else n = n->left;
    }
    return best;
}

std::optional<int> ceil_key(const Node *n, int x) {
    std::optional<int> best;
    while (n) {
        if (n->key == x) return x;
        if (n->key > x) { best = n->key; n = n->left; }
        else n = n->right;
    }
    return best;
}

int range_count(const Node *n, int lo, int hi) {
    if (!n) return 0;
    int cnt = (lo <= n->key && n->key <= hi) ? 1 : 0;
    if (n->key > lo) cnt += range_count(n->left, lo, hi);
    if (n->key < hi) cnt += range_count(n->right, lo, hi);
    return cnt;
}

int main() {
    Node *root = nullptr;
    for (int k : {8, 4, 12, 2, 6, 10, 14}) root = insert(root, k);
    std::cout << "floor(5) = " << *floor_key(root, 5) << ", ceil(5) = " << *ceil_key(root, 5)
              << ", so khoa trong [5, 11] = " << range_count(root, 5, 11) << '\n';
    assert(*floor_key(root, 5) == 4 && *ceil_key(root, 5) == 6 && range_count(root, 5, 11) == 3);
    assert(!floor_key(root, 1).has_value() && !ceil_key(root, 15).has_value());
    destroy(root);

    std::mt19937 rng(153);
    for (int t = 0; t < 100; ++t) {
        Node *r = nullptr;
        std::set<int> s;
        for (int i = 0; i < 50; ++i) { int k = static_cast<int>(rng() % 200); r = insert(r, k); s.insert(k); }
        for (int q = 0; q < 100; ++q) {
            int x = static_cast<int>(rng() % 220) - 10;
            auto up = s.upper_bound(x); // > x
            std::optional<int> f = (up == s.begin()) ? std::nullopt : std::optional<int>(*std::prev(up));
            auto lb = s.lower_bound(x); // >= x
            std::optional<int> c = (lb == s.end()) ? std::nullopt : std::optional<int>(*lb);
            assert(floor_key(r, x) == f && ceil_key(r, x) == c);
            int lo = static_cast<int>(rng() % 200), hi = lo + static_cast<int>(rng() % 50);
            assert(range_count(r, lo, hi) == std::distance(s.lower_bound(lo), s.upper_bound(hi)));
        }
        destroy(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
