/**
 * @file 08_same_and_symmetric_tree.cpp
 * @brief Thuật toán 6.8 - Hai cây giống hệt nhau, cây đối xứng gương và cây con (Subtree of Another Tree).
 *
 * Đề bài    : (a) Hai cây có cùng cấu trúc và giá trị không?
 *             (b) Cây có đối xứng qua trục giữa không?
 *             (c) Cây t có phải là một cây con (nguyên vẹn đến lá) của cây s không?
 * Ý tưởng   : (a) Đệ quy song song hai cây.
 *             (b) Cây đối xứng <=> cây con trái là ảnh gương của cây con phải:
 *                 mirror(a, b) = a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left).
 *             (c) Thử same(s', t) tại mọi nút s' của s -> O(|s| * |t|).
 * Độ phức tạp: (a), (b) O(N) | (c) O(N * M) (có thể O(N + M) bằng serialize + KMP)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_same_and_symmetric_tree.cpp -o same_and_symmetric_tree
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

bool same_tree(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same_tree(a->left, b->left) && same_tree(a->right, b->right);
}

static bool mirror(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}
bool is_symmetric(const TreeNode *root) { return !root || mirror(root->left, root->right); }

bool is_subtree(const TreeNode *s, const TreeNode *t) {
    if (!s) return !t;
    return same_tree(s, t) || is_subtree(s->left, t) || is_subtree(s->right, t);
}

int main() {
    TreeNode *sym = build({1, 2, 2, 3, 4, 4, 3}), *asym = build({1, 2, 2, NUL, 3, NUL, 3});
    std::cout << "{1,2,2,3,4,4,3} doi xung? " << is_symmetric(sym) << '\n';
    assert(is_symmetric(sym) && !is_symmetric(asym) && is_symmetric(nullptr));

    TreeNode *x = build({1, 2, 3}), *y = build({1, 2, 3}), *z = build({1, 2, NUL, 3});
    assert(same_tree(x, y) && !same_tree(x, z));

    TreeNode *s = build({3, 4, 5, 1, 2}), *t = build({4, 1, 2}), *t2 = build({4, 1, 2, NUL, NUL, 0});
    assert(is_subtree(s, t) && !is_subtree(s, t2));

    for (TreeNode *p : {sym, asym, x, y, z, s, t, t2}) free_tree(p);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
