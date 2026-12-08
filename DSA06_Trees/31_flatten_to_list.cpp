/**
 * @file 31_flatten_to_list.cpp
 * @brief Thuật toán 6.31 - Duỗi cây nhị phân thành "danh sách liên kết" theo thứ tự Preorder, tại chỗ.
 *
 * Đề bài    : Sau khi duỗi, mọi left = nullptr và đi theo right cho ra đúng thứ tự Preorder.
 * Ý tưởng   : Giống Morris (bài 6.4): với nút cur có cây con trái, tìm nút PHẢI NHẤT của cây con trái (pred),
 *             nối pred->right = cur->right, rồi chuyển cả cây con trái sang bên phải: cur->right = cur->left,
 *             cur->left = nullptr. Tiến sang cur->right.
 * Độ phức tạp: O(N) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 31_flatten_to_list.cpp -o flatten_to_list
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

void flatten(TreeNode *root) {
    for (TreeNode *cur = root; cur; cur = cur->right) {
        if (!cur->left) continue;
        TreeNode *pred = cur->left;
        while (pred->right) pred = pred->right;
        pred->right = cur->right;
        cur->right = cur->left;
        cur->left = nullptr;
    }
}

static void preorder(const TreeNode *n, std::vector<int> &out) {
    if (!n) return;
    out.push_back(n->val);
    preorder(n->left, out);
    preorder(n->right, out);
}

int main() {
    TreeNode *root = build({1, 2, 5, 3, 4, NUL, 6});
    flatten(root);
    std::cout << "Sau khi duoi: ";
    for (TreeNode *n = root; n; n = n->right) std::cout << n->val << (n->right ? " -> " : "\n");
    free_tree(root);

    std::mt19937 rng(161);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 30);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(i);
        TreeNode *r = build(v);
        std::vector<int> pre, got;
        preorder(r, pre);
        flatten(r);
        for (TreeNode *n = r; n; n = n->right) {
            assert(n->left == nullptr);
            got.push_back(n->val);
        }
        assert(got == pre);
        free_tree(r); // Vẫn là một cây hợp lệ (chỉ toàn con phải) nên giải phóng như thường
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
