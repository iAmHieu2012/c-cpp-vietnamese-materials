/**
 * @file 16_lca_binary_tree.cpp
 * @brief Thuật toán 6.16 - Tổ tiên chung gần nhất (Lowest Common Ancestor) trong cây nhị phân bất kỳ.
 *
 * Đề bài    : Cho hai nút p, q (chắc chắn có trong cây). Tìm nút sâu nhất là tổ tiên của cả hai
 *             (một nút được coi là tổ tiên của chính nó).
 * Ý tưởng   : DFS trả về: nút p hoặc q nếu tìm thấy trong cây con, nullptr nếu không thấy.
 *             - Nếu nút hiện tại là p hoặc q -> trả về nó.
 *             - Nếu cả cây con trái và phải đều trả về khác nullptr -> p, q nằm hai bên -> nút hiện tại là LCA.
 *             - Ngược lại trả về bên khác nullptr.
 *             Nhiều truy vấn LCA trên cây lớn: dùng Binary Lifting (nhóm 7) để mỗi truy vấn O(log N).
 * Độ phức tạp: O(N) mỗi truy vấn
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_lca_binary_tree.cpp -o lca_binary_tree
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

TreeNode *lca(TreeNode *root, TreeNode *p, TreeNode *q) {
    if (!root || root == p || root == q) return root;
    TreeNode *l = lca(root->left, p, q), *r = lca(root->right, p, q);
    if (l && r) return root;
    return l ? l : r;
}

// Đối chiếu: tìm đường từ gốc tới từng nút, LCA là nút chung cuối cùng
static bool path_to(TreeNode *n, TreeNode *target, std::vector<TreeNode *> &path) {
    if (!n) return false;
    path.push_back(n);
    if (n == target || path_to(n->left, target, path) || path_to(n->right, target, path)) return true;
    path.pop_back();
    return false;
}
static void all_nodes(TreeNode *n, std::vector<TreeNode *> &out) {
    if (!n) return;
    out.push_back(n);
    all_nodes(n->left, out);
    all_nodes(n->right, out);
}

int main() {
    TreeNode *root = build({3, 5, 1, 6, 2, 0, 8, NUL, NUL, 7, 4});
    TreeNode *n5 = root->left, *n1 = root->right, *n4 = root->left->right->right;
    std::cout << "LCA(5, 1) = " << lca(root, n5, n1)->val << ", LCA(5, 4) = " << lca(root, n5, n4)->val << '\n';
    assert(lca(root, n5, n1) == root && lca(root, n5, n4) == n5);
    free_tree(root);

    std::mt19937 rng(144);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> v(1 + rng() % 30);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(i);
        TreeNode *r = build(v);
        std::vector<TreeNode *> nodes;
        all_nodes(r, nodes);
        for (int k = 0; k < 20; ++k) {
            TreeNode *p = nodes[rng() % nodes.size()], *q = nodes[rng() % nodes.size()];
            std::vector<TreeNode *> pp, pq;
            path_to(r, p, pp);
            path_to(r, q, pq);
            TreeNode *expected = nullptr;
            for (size_t i = 0; i < pp.size() && i < pq.size() && pp[i] == pq[i]; ++i) expected = pp[i];
            assert(lca(r, p, q) == expected);
        }
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
