/**
 * @file 09_invert_tree.cpp
 * @brief Thuật toán 6.9 - Lật ngược cây nhị phân (Invert / Mirror Binary Tree): đệ quy và BFS.
 *
 * Đề bài    : Đổi chỗ con trái và con phải của MỌI nút -> ảnh gương của cây.
 * Ý tưởng   : Đệ quy: lật hai cây con rồi đổi chỗ chúng. BFS: lấy từng nút ra khỏi queue và swap hai con.
 *             (Câu hỏi nổi tiếng sau dòng tweet năm 2015 của tác giả Homebrew bị Google từ chối phỏng vấn.)
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_invert_tree.cpp -o invert_tree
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

TreeNode *invert_recursive(TreeNode *n) {
    if (!n) return nullptr;
    std::swap(n->left, n->right);
    invert_recursive(n->left);
    invert_recursive(n->right);
    return n;
}

TreeNode *invert_bfs(TreeNode *root) {
    std::queue<TreeNode *> q;
    if (root) q.push(root);
    while (!q.empty()) {
        TreeNode *n = q.front();
        q.pop();
        std::swap(n->left, n->right);
        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }
    return root;
}

static void inorder(const TreeNode *n, std::vector<int> &out) {
    if (!n) return;
    inorder(n->left, out);
    out.push_back(n->val);
    inorder(n->right, out);
}

int main() {
    TreeNode *root = invert_recursive(build({4, 2, 7, 1, 3, 6, 9}));
    std::vector<int> in;
    inorder(root, in);
    std::cout << "Inorder sau khi lat: ";
    for (int x : in) std::cout << x << ' ';
    std::cout << '\n';
    assert(in == std::vector<int>({9, 7, 6, 4, 3, 2, 1}));
    free_tree(root);

    // Tính chất: inorder của cây lật = đảo ngược inorder của cây gốc; lật hai lần về như cũ
    std::mt19937 rng(139);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 25);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(i);
        TreeNode *r = build(v);
        std::vector<int> a, b, c;
        inorder(r, a);
        invert_bfs(r);
        inorder(r, b);
        std::reverse(a.begin(), a.end());
        assert(a == b);
        invert_recursive(r);
        inorder(r, c);
        std::reverse(a.begin(), a.end());
        assert(c == a);
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
