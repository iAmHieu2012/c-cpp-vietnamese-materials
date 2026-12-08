/**
 * @file 21_sorted_array_to_bst.cpp
 * @brief Thuật toán 6.21 - Dựng BST cân bằng từ mảng đã sắp xếp, và cân bằng lại một BST bị lệch.
 *
 * Đề bài    : (a) Từ mảng tăng dần, dựng BST có chiều cao nhỏ nhất (mọi nút lệch chiều cao tối đa 1).
 *             (b) Cho BST lệch (ví dụ chèn 1, 2, 3, ..., N), dựng lại thành cây cân bằng.
 * Ý tưởng   : (a) Chọn phần tử GIỮA làm gốc -> hai nửa có số phần tử chênh tối đa 1; đệ quy hai nửa.
 *             (b) Duyệt Inorder lấy dãy tăng (O(N)), rồi áp dụng (a). Đây là cách "Scapegoat Tree" tự cân bằng.
 * Độ phức tạp: O(N) | chiều cao kết quả = ceil(log2(N + 1))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 21_sorted_array_to_bst.cpp -o sorted_array_to_bst
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdlib>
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

TreeNode *from_sorted(const std::vector<int> &a, int lo, int hi) { // [lo, hi)
    if (lo >= hi) return nullptr;
    int mid = lo + (hi - lo) / 2;
    TreeNode *n = new TreeNode{a[mid]};
    n->left = from_sorted(a, lo, mid);
    n->right = from_sorted(a, mid + 1, hi);
    return n;
}

static void inorder(const TreeNode *n, std::vector<int> &out) {
    if (!n) return;
    inorder(n->left, out);
    out.push_back(n->val);
    inorder(n->right, out);
}

TreeNode *rebalance(TreeNode *root) {
    std::vector<int> keys;
    inorder(root, keys);
    free_tree(root);
    return from_sorted(keys, 0, static_cast<int>(keys.size()));
}

static int height(const TreeNode *n) { return n ? 1 + std::max(height(n->left), height(n->right)) : 0; }
static bool balanced(const TreeNode *n) {
    return !n || (std::abs(height(n->left) - height(n->right)) <= 1 && balanced(n->left) && balanced(n->right));
}

int main() {
    std::vector<int> a = {-10, -3, 0, 5, 9};
    TreeNode *t = from_sorted(a, 0, 5);
    std::cout << "Goc = " << t->val << ", chieu cao = " << height(t) << '\n';
    assert(t->val == 0 && height(t) == 3 && balanced(t));
    free_tree(t);

    for (int n = 0; n <= 200; ++n) {
        // Cây lệch phải: 0 -> 1 -> 2 -> ... (BST chèn dãy tăng)
        TreeNode *chain = nullptr, **tail = &chain;
        for (int i = 0; i < n; ++i) { *tail = new TreeNode{i}; tail = &(*tail)->right; }
        TreeNode *b = rebalance(chain);
        std::vector<int> keys;
        inorder(b, keys);
        assert(static_cast<int>(keys.size()) == n && std::is_sorted(keys.begin(), keys.end()));
        assert(balanced(b) && height(b) == static_cast<int>(std::ceil(std::log2(n + 1))));
        free_tree(b);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
