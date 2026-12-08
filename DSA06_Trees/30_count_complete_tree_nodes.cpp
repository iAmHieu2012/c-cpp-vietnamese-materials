/**
 * @file 30_count_complete_tree_nodes.cpp
 * @brief Thuật toán 6.30 - Đếm số nút của cây nhị phân ĐẦY ĐỦ (Complete) nhanh hơn O(N).
 *
 * Đề bài    : Cây đầy đủ: mọi tầng đều đầy trừ tầng cuối, tầng cuối dồn hết về bên trái (giống heap).
 *             Đếm số nút trong O(log^2 N).
 * Ý tưởng   : Đo độ sâu đi toàn bên trái (hl) và toàn bên phải (hr).
 *             - hl == hr: cây là cây nhị phân HOÀN HẢO -> có đúng 2^h - 1 nút, trả về ngay.
 *             - Ngược lại: 1 + count(trái) + count(phải). Ít nhất một trong hai cây con là hoàn hảo
 *               nên chỉ một nhánh phải đệ quy sâu: O(log N) tầng x O(log N) mỗi lần đo độ sâu.
 * Độ phức tạp: O(log^2 N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 30_count_complete_tree_nodes.cpp -o count_complete_tree_nodes
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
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

long long count_nodes(const TreeNode *root) {
    if (!root) return 0;
    int hl = 0, hr = 0;
    for (const TreeNode *n = root; n; n = n->left) ++hl;
    for (const TreeNode *n = root; n; n = n->right) ++hr;
    if (hl == hr) return (1LL << hl) - 1;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

int main() {
    for (int n = 0; n <= 300; ++n) {
        std::vector<int> v(n);
        std::iota(v.begin(), v.end(), 1); // Mảng theo tầng không có lỗ trống = cây đầy đủ
        TreeNode *r = build(v);
        assert(count_nodes(r) == n);
        free_tree(r);
    }
    TreeNode *t = build({1, 2, 3, 4, 5, 6});
    std::cout << "So nut cay day du {1..6} = " << count_nodes(t) << '\n';
    free_tree(t);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
