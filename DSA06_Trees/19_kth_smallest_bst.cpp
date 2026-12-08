/**
 * @file 19_kth_smallest_bst.cpp
 * @brief Thuật toán 6.19 - Phần tử nhỏ thứ K trong BST: duyệt Inorder dừng sớm và Order Statistic Tree.
 *
 * Đề bài    : Tìm khóa nhỏ thứ k (k từ 1) trong BST.
 * Ý tưởng   : - Inorder của BST là dãy tăng -> duyệt Inorder lặp và DỪNG khi đếm đủ k. O(H + k).
 *             - Nếu cây thay đổi liên tục và hỏi nhiều lần: lưu thêm size (số nút cây con) ở mỗi nút
 *               (Order Statistic Tree). Tại nút n với L = size(trái): k <= L -> đi trái; k == L + 1 -> n;
 *               ngược lại đi phải với k - L - 1. Mỗi truy vấn O(H).
 * Độ phức tạp: O(H + k) hoặc O(H)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_kth_smallest_bst.cpp -o kth_smallest_bst
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <stack>
#include <vector>

struct Node {
    int key;
    int size = 1; // Số nút của cây con gốc tại đây
    Node *left = nullptr, *right = nullptr;
};

static int sz(const Node *n) { return n ? n->size : 0; }

Node *insert(Node *n, int key) {
    if (!n) return new Node{key};
    if (key < n->key) n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    n->size = 1 + sz(n->left) + sz(n->right);
    return n;
}

int kth_inorder(Node *root, int k) {
    std::stack<Node *> st;
    Node *cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }
        cur = st.top();
        st.pop();
        if (--k == 0) return cur->key;
        cur = cur->right;
    }
    return -1;
}

int kth_by_size(const Node *n, int k) {
    while (n) {
        int left = sz(n->left);
        if (k <= left) n = n->left;
        else if (k == left + 1) return n->key;
        else { k -= left + 1; n = n->right; }
    }
    return -1;
}

static void destroy(Node *n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int main() {
    Node *root = nullptr;
    for (int k : {5, 3, 6, 2, 4, 1}) root = insert(root, k);
    std::cout << "Nho thu 3 = " << kth_inorder(root, 3) << '\n';
    assert(kth_inorder(root, 3) == 3 && kth_by_size(root, 3) == 3 && kth_by_size(root, 6) == 6);
    destroy(root);

    std::mt19937 rng(147);
    for (int t = 0; t < 100; ++t) {
        Node *r = nullptr;
        std::set<int> ref;
        for (int i = 0; i < 60; ++i) {
            int k = static_cast<int>(rng() % 100);
            r = insert(r, k);
            ref.insert(k);
        }
        std::vector<int> sorted(ref.begin(), ref.end());
        for (int k = 1; k <= static_cast<int>(sorted.size()); ++k)
            assert(kth_inorder(r, k) == sorted[k - 1] && kth_by_size(r, k) == sorted[k - 1]);
        destroy(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
