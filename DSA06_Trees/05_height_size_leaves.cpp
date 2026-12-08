/**
 * @file 05_height_size_leaves.cpp
 * @brief Thuật toán 6.5 - Chiều cao, số nút, số lá, độ sâu nhỏ nhất và tổng giá trị của cây.
 *
 * Đề bài    : Tính các đại lượng cơ bản của cây nhị phân.
 * Ý tưởng   : Khuôn mẫu "chia để trị trên cây": kết quả của nút = kết hợp kết quả hai cây con + chính nút đó.
 *             - height(n)  = 1 + max(height(trái), height(phải)), cây rỗng = 0
 *             - size(n)    = 1 + size(trái) + size(phải)
 *             - leaves(n)  = 1 nếu là lá, ngược lại tổng hai bên
 *             - min_depth: khoảng cách từ gốc tới LÁ gần nhất. Bẫy: nút chỉ có một con KHÔNG phải lá,
 *               nên không thể viết 1 + min(trái, phải) (bên rỗng trả 0 sẽ làm sai). Dùng BFS: lá đầu tiên gặp là gần nhất.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_height_size_leaves.cpp -o height_size_leaves
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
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

int height(const TreeNode *n) { return n ? 1 + std::max(height(n->left), height(n->right)) : 0; }
int size(const TreeNode *n) { return n ? 1 + size(n->left) + size(n->right) : 0; }
int leaves(const TreeNode *n) {
    if (!n) return 0;
    if (!n->left && !n->right) return 1;
    return leaves(n->left) + leaves(n->right);
}
long long sum(const TreeNode *n) { return n ? n->val + sum(n->left) + sum(n->right) : 0; }

int min_depth(TreeNode *root) {
    if (!root) return 0;
    std::queue<std::pair<TreeNode *, int>> q;
    q.push({root, 1});
    while (true) {
        auto [n, d] = q.front();
        q.pop();
        if (!n->left && !n->right) return d;
        if (n->left) q.push({n->left, d + 1});
        if (n->right) q.push({n->right, d + 1});
    }
}

int main() {
    TreeNode *root = build({3, 9, 20, NUL, NUL, 15, 7});
    std::cout << "Chieu cao = " << height(root) << ", so nut = " << size(root) << ", so la = " << leaves(root)
              << ", do sau nho nhat = " << min_depth(root) << ", tong = " << sum(root) << '\n';
    assert(height(root) == 3 && size(root) == 5 && leaves(root) == 3 && min_depth(root) == 2 && sum(root) == 54);
    free_tree(root);

    TreeNode *chain = build({2, NUL, 3, NUL, 4, NUL, 5, NUL, 6}); // Cây lệch phải
    assert(height(chain) == 5 && min_depth(chain) == 5 && leaves(chain) == 1);
    free_tree(chain);
    assert(height(nullptr) == 0 && min_depth(nullptr) == 0);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
