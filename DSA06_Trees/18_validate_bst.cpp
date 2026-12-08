/**
 * @file 18_validate_bst.cpp
 * @brief Thuật toán 6.18 - Kiểm tra cây có phải BST hợp lệ (khóa phân biệt, trái < gốc < phải).
 *
 * Đề bài    : Kiểm tra bất biến BST cho TOÀN BỘ cây con, không chỉ con trực tiếp.
 * Bẫy       : Chỉ so n->left->val < n->val < n->right->val là SAI. Ví dụ cây 5(4, 6(3, 7)):
 *             mọi nút đều lớn hơn con trái và nhỏ hơn con phải, nhưng 3 nằm trong cây con PHẢI của 5.
 * Ý tưởng   : - Cách 1: truyền khoảng hợp lệ (lo, hi) xuống: con trái nhận (lo, val), con phải nhận (val, hi).
 *               Dùng long long hoặc con trỏ để biên không bị lẫn với INT_MIN/INT_MAX là khóa hợp lệ.
 *             - Cách 2: duyệt Inorder phải cho dãy TĂNG NGẶT.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_validate_bst.cpp -o validate_bst
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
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

static bool in_range(const TreeNode *n, long long lo, long long hi) {
    if (!n) return true;
    if (n->val <= lo || n->val >= hi) return false;
    return in_range(n->left, lo, n->val) && in_range(n->right, n->val, hi);
}
bool is_bst(const TreeNode *root) { return in_range(root, LLONG_MIN, LLONG_MAX); }

static bool inorder_check(const TreeNode *n, const TreeNode *&prev) {
    if (!n) return true;
    if (!inorder_check(n->left, prev)) return false;
    if (prev && prev->val >= n->val) return false;
    prev = n;
    return inorder_check(n->right, prev);
}
bool is_bst_inorder(const TreeNode *root) {
    const TreeNode *prev = nullptr;
    return inorder_check(root, prev);
}

int main() {
    TreeNode *good = build({2, 1, 3}), *trap = build({5, 4, 6, NUL, NUL, 3, 7});
    std::cout << "{5,4,6,_,_,3,7} la BST? " << is_bst(trap) << " (bay: 3 nam ben phai 5)\n";
    assert(is_bst(good) && !is_bst(trap) && is_bst_inorder(good) && !is_bst_inorder(trap));
    TreeNode *extreme = new TreeNode{INT_MIN}; // Khóa bằng đúng INT_MIN / INT_MAX vẫn hợp lệ
    extreme->right = new TreeNode{INT_MAX};      // (tự dựng tay vì build() dùng INT_MIN làm ký hiệu NUL)
    assert(is_bst(extreme) && is_bst_inorder(extreme));
    for (TreeNode *p : {good, trap, extreme}) free_tree(p);

    std::mt19937 rng(146);
    for (int t = 0; t < 1000; ++t) {
        std::vector<int> v(rng() % 10);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(rng() % 10);
        TreeNode *r = build(v);
        assert(is_bst(r) == is_bst_inorder(r));
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
