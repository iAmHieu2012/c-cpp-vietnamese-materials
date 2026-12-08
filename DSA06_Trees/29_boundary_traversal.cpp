/**
 * @file 29_boundary_traversal.cpp
 * @brief Thuật toán 6.29 - Duyệt biên cây nhị phân (Boundary Traversal) ngược chiều kim đồng hồ.
 *
 * Đề bài    : In: gốc -> biên trái (từ trên xuống, KHÔNG gồm lá) -> mọi lá (trái sang phải)
 *             -> biên phải (từ DƯỚI LÊN, không gồm lá).
 * Ý tưởng   : Tách 3 phần riêng biệt để không in trùng:
 *             - Biên trái: từ root->left, ưu tiên đi trái, không có trái thì đi phải; dừng trước lá.
 *             - Lá: DFS bình thường, chỉ ghi nút lá.
 *             - Biên phải: từ root->right, ưu tiên đi phải; ghi vào stack/vector rồi ĐẢO NGƯỢC.
 *             Trường hợp đặc biệt: gốc là lá thì chỉ in gốc một lần.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 29_boundary_traversal.cpp -o boundary_traversal
 */

#include <algorithm>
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

static bool is_leaf(const TreeNode *n) { return !n->left && !n->right; }

static void add_leaves(const TreeNode *n, std::vector<int> &out) {
    if (!n) return;
    if (is_leaf(n)) { out.push_back(n->val); return; }
    add_leaves(n->left, out);
    add_leaves(n->right, out);
}

std::vector<int> boundary(const TreeNode *root) {
    std::vector<int> out;
    if (!root) return out;
    out.push_back(root->val);
    if (is_leaf(root)) return out;
    for (const TreeNode *n = root->left; n && !is_leaf(n); n = n->left ? n->left : n->right) out.push_back(n->val);
    add_leaves(root, out);
    std::vector<int> right;
    for (const TreeNode *n = root->right; n && !is_leaf(n); n = n->right ? n->right : n->left) right.push_back(n->val);
    out.insert(out.end(), right.rbegin(), right.rend());
    return out;
}

int main() {
    /*              1
                /       \
               2         3
              / \       /
             4   5     6
                / \   / \
               7   8 9   10        */
    TreeNode *root = build({1, 2, 3, 4, 5, 6, NUL, NUL, NUL, 7, 8, 9, 10});
    auto b = boundary(root);
    std::cout << "Bien cua cay: ";
    for (int x : b) std::cout << x << ' ';
    std::cout << '\n';
    assert(b == std::vector<int>({1, 2, 4, 7, 8, 9, 10, 6, 3}));
    free_tree(root);

    TreeNode *single = build({1});
    assert(boundary(single) == std::vector<int>({1}));
    free_tree(single);
    TreeNode *right_only = build({1, NUL, 2, 3, 4});
    assert(boundary(right_only) == std::vector<int>({1, 3, 4, 2}));
    free_tree(right_only);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
