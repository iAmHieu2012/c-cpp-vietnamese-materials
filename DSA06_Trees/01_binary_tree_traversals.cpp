/**
 * @file 01_binary_tree_traversals.cpp
 * @brief Thuật toán 6.1 - Cây nhị phân: dựng cây và 4 cách duyệt (Preorder, Inorder, Postorder, Level-order).
 *
 * Đề bài    : Dựng cây từ mảng theo tầng và in thứ tự duyệt:
 *             - Preorder  (Gốc - Trái - Phải): sao chép cây, in cấu trúc thư mục.
 *             - Inorder   (Trái - Gốc - Phải): với BST cho dãy TĂNG dần.
 *             - Postorder (Trái - Phải - Gốc): giải phóng cây, tính kích thước thư mục.
 *             - Level-order (theo tầng, BFS dùng queue).
 * Ý tưởng   : Ba cách đầu là DFS đệ quy, chỉ khác VỊ TRÍ dòng "thăm gốc".
 * Độ phức tạp: O(N) thời gian | O(H) stack đệ quy (H = chiều cao, xấu nhất H = N với cây lệch)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_binary_tree_traversals.cpp -o binary_tree_traversals
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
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

void preorder(const TreeNode *n, std::vector<int> &out) {
    if (!n) return;
    out.push_back(n->val);
    preorder(n->left, out);
    preorder(n->right, out);
}
void inorder(const TreeNode *n, std::vector<int> &out) {
    if (!n) return;
    inorder(n->left, out);
    out.push_back(n->val);
    inorder(n->right, out);
}
void postorder(const TreeNode *n, std::vector<int> &out) {
    if (!n) return;
    postorder(n->left, out);
    postorder(n->right, out);
    out.push_back(n->val);
}
std::vector<int> level_order(const TreeNode *root) {
    std::vector<int> out;
    std::queue<const TreeNode *> q;
    if (root) q.push(root);
    while (!q.empty()) {
        const TreeNode *n = q.front();
        q.pop();
        out.push_back(n->val);
        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }
    return out;
}

int main() {
    /*         1
             /   \
            2     3
           / \     \
          4   5     6      */
    TreeNode *root = build({1, 2, 3, 4, 5, NUL, 6});
    std::vector<int> pre, in, post;
    preorder(root, pre);
    inorder(root, in);
    postorder(root, post);
    auto print = [](const char *name, const std::vector<int> &v) {
        std::cout << name << ": ";
        for (int x : v) std::cout << x << ' ';
        std::cout << '\n';
    };
    print("Preorder   ", pre);
    print("Inorder    ", in);
    print("Postorder  ", post);
    print("Level-order", level_order(root));
    assert(pre == std::vector<int>({1, 2, 4, 5, 3, 6}));
    assert(in == std::vector<int>({4, 2, 5, 1, 3, 6}));
    assert(post == std::vector<int>({4, 5, 2, 6, 3, 1}));
    assert(level_order(root) == std::vector<int>({1, 2, 3, 4, 5, 6}));
    assert(level_order(nullptr).empty());
    free_tree(root); // Giải phóng chính là một phép duyệt Postorder
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
