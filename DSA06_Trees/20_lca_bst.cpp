/**
 * @file 20_lca_bst.cpp
 * @brief Thuật toán 6.20 - LCA trong BST dựa vào thứ tự khóa (O(H), không cần duyệt cả cây).
 *
 * Đề bài    : Tìm tổ tiên chung gần nhất của hai khóa p, q trong BST.
 * Ý tưởng   : Đi từ gốc: nếu cả p và q nhỏ hơn nút -> LCA ở bên trái; cả hai lớn hơn -> bên phải;
 *             ngược lại (tách hai bên hoặc trùng nút hiện tại) thì nút hiện tại chính là LCA.
 *             So với bài 6.16 (cây bất kỳ, O(N)), thứ tự BST cho biết ngay phải rẽ hướng nào.
 * Độ phức tạp: O(H) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_lca_bst.cpp -o lca_bst
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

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

const Node *lca_bst(const Node *n, int p, int q) {
    while (n) {
        if (p < n->key && q < n->key) n = n->left;
        else if (p > n->key && q > n->key) n = n->right;
        else return n;
    }
    return nullptr;
}

static void path(const Node *n, int key, std::vector<const Node *> &out) {
    while (n) {
        out.push_back(n);
        if (key == n->key) return;
        n = key < n->key ? n->left : n->right;
    }
}
static void destroy(Node *n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int main() {
    Node *root = nullptr;
    for (int k : {6, 2, 8, 0, 4, 7, 9, 3, 5}) root = insert(root, k);
    std::cout << "LCA(2, 8) = " << lca_bst(root, 2, 8)->key << ", LCA(2, 4) = " << lca_bst(root, 2, 4)->key
              << ", LCA(3, 5) = " << lca_bst(root, 3, 5)->key << '\n';
    assert(lca_bst(root, 2, 8)->key == 6 && lca_bst(root, 2, 4)->key == 2 && lca_bst(root, 3, 5)->key == 4);
    destroy(root);

    std::mt19937 rng(148);
    for (int t = 0; t < 100; ++t) {
        Node *r = nullptr;
        std::vector<int> keys;
        for (int i = 0; i < 40; ++i) { int k = static_cast<int>(rng() % 100); r = insert(r, k); keys.push_back(k); }
        for (int q = 0; q < 50; ++q) {
            int a = keys[rng() % keys.size()], b = keys[rng() % keys.size()];
            std::vector<const Node *> pa, pb;
            path(r, a, pa);
            path(r, b, pb);
            const Node *expected = nullptr;
            for (size_t i = 0; i < pa.size() && i < pb.size() && pa[i] == pb[i]; ++i) expected = pa[i];
            assert(lca_bst(r, a, b) == expected);
        }
        destroy(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
