/**
 * @file 07_balanced_tree_check.cpp
 * @brief Thuật toán 6.7 - Kiểm tra cây cân bằng chiều cao (|h(trái) - h(phải)| <= 1 tại MỌI nút).
 *
 * Đề bài    : Cây có cân bằng không (định nghĩa giống điều kiện của cây AVL)?
 * Ý tưởng   : Cách ngây thơ gọi height() ở mỗi nút -> O(N^2) (cây lệch).
 *             Cách tốt: một DFS hậu thứ tự trả về chiều cao, hoặc -1 nếu cây con đã mất cân bằng
 *             ("giá trị lính canh" lan truyền lên trên và cắt nhánh sớm).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_balanced_tree_check.cpp -o balanced_tree_check
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdlib>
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

static int check(const TreeNode *n) { // -1 = mất cân bằng
    if (!n) return 0;
    int l = check(n->left);
    if (l < 0) return -1;
    int r = check(n->right);
    if (r < 0 || std::abs(l - r) > 1) return -1;
    return 1 + std::max(l, r);
}
bool is_balanced(const TreeNode *root) { return check(root) >= 0; }

static int height(const TreeNode *n) { return n ? 1 + std::max(height(n->left), height(n->right)) : 0; }
static bool brute(const TreeNode *n) {
    return !n || (std::abs(height(n->left) - height(n->right)) <= 1 && brute(n->left) && brute(n->right));
}

int main() {
    TreeNode *a = build({3, 9, 20, NUL, NUL, 15, 7}), *b = build({1, 2, 2, 3, 3, NUL, NUL, 4, 4});
    std::cout << "Cay a can bang? " << is_balanced(a) << " | Cay b can bang? " << is_balanced(b) << '\n';
    assert(is_balanced(a) && !is_balanced(b) && is_balanced(nullptr));
    free_tree(a);
    free_tree(b);

    std::mt19937 rng(137);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 25);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(i);
        TreeNode *r = build(v);
        assert(is_balanced(r) == brute(r));
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
