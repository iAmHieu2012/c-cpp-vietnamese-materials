/**
 * @file 35_recover_bst.cpp
 * @brief Thuật toán 6.35 - Khôi phục BST bị đổi chỗ nhầm HAI nút (Recover Binary Search Tree).
 *
 * Đề bài    : Đúng hai khóa của BST bị đổi chỗ cho nhau. Sửa lại cây mà không thay đổi cấu trúc.
 * Ý tưởng   : Inorder của BST đúng là dãy tăng. Đổi chỗ hai phần tử tạo ra chỗ "giảm" (prev > cur):
 *             - Hai phần tử kề nhau bị đổi: chỉ 1 chỗ giảm -> first = prev, second = cur.
 *             - Không kề nhau: 2 chỗ giảm -> first = prev của chỗ giảm THỨ NHẤT, second = cur của chỗ giảm THỨ HAI.
 *             Cuối cùng swap giá trị của first và second.
 *             Dùng Inorder Morris (bài 6.4) thì bộ nhớ chỉ O(1); ở đây dùng đệ quy cho dễ đọc.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 35_recover_bst.cpp -o recover_bst
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

constexpr int NUL = INT_MIN; // Đánh dấu "không có nút" trong mảng mô tả cây theo tầng

struct TreeNode {
    int val;
    TreeNode *left = nullptr, *right = nullptr;
};

// Dựng cây từ mảng theo thứ tự tầng (giống LeetCode): {1, 2, 3, NUL, 4}
TreeNode *build(const std::vector<int> &v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode *root = new TreeNode{v[0]};
    std::queue<TreeNode *> q;
    q.push(root);
    for (size_t i = 1; i < v.size() && !q.empty(); i += 2) { // Hết nút cha thì dừng
        TreeNode *cur = q.front();
        q.pop();
        if (v[i] != NUL) q.push(cur->left = new TreeNode{v[i]});
        if (i + 1 < v.size() && v[i + 1] != NUL) q.push(cur->right = new TreeNode{v[i + 1]});
    }
    return root;
}

void free_tree(TreeNode *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

static void scan(TreeNode *n, TreeNode *&prev, TreeNode *&first, TreeNode *&second) {
    if (!n) return;
    scan(n->left, prev, first, second);
    if (prev && prev->val > n->val) {
        if (!first) first = prev;
        second = n;
    }
    prev = n;
    scan(n->right, prev, first, second);
}

void recover_tree(TreeNode *root) {
    TreeNode *prev = nullptr, *first = nullptr, *second = nullptr;
    scan(root, prev, first, second);
    if (first && second) std::swap(first->val, second->val);
}

static void inorder_nodes(TreeNode *n, std::vector<TreeNode *> &out) {
    if (!n) return;
    inorder_nodes(n->left, out);
    out.push_back(n);
    inorder_nodes(n->right, out);
}
static TreeNode *from_sorted(int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = (lo + hi) / 2;
    TreeNode *n = new TreeNode{mid};
    n->left = from_sorted(lo, mid - 1);
    n->right = from_sorted(mid + 1, hi);
    return n;
}

int main() {
    TreeNode *root = build({3, 1, 4, NUL, NUL, 2}); // 2 và 3 bị đổi chỗ
    recover_tree(root);
    std::vector<TreeNode *> nodes;
    inorder_nodes(root, nodes);
    std::cout << "Sau khi khoi phuc, inorder: ";
    for (auto *n : nodes) std::cout << n->val << ' ';
    std::cout << '\n';
    assert(root->val == 2 && nodes[2]->val == 3);
    free_tree(root);

    std::mt19937 rng(165);
    for (int t = 0; t < 500; ++t) {
        int n = 2 + static_cast<int>(rng() % 30);
        TreeNode *r = from_sorted(0, n - 1);
        std::vector<TreeNode *> v;
        inorder_nodes(r, v);
        size_t a = rng() % n, b = rng() % n;
        if (a == b) b = (a + 1) % n;
        std::swap(v[a]->val, v[b]->val);
        recover_tree(r);
        for (int i = 0; i < n; ++i) assert(v[i]->val == i);
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
