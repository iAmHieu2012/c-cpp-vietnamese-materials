/**
 * @file 13_vertical_order.cpp
 * @brief Thuật toán 6.13 - Duyệt cây theo cột dọc (Vertical Order Traversal) có quy tắc phá hòa.
 *
 * Đề bài    : Nút (r, c): con trái (r + 1, c - 1), con phải (r + 1, c + 1). Liệt kê từng cột từ trái sang phải;
 *             trong một cột sắp theo hàng tăng dần; CÙNG hàng và cùng cột thì sắp theo giá trị tăng dần.
 * Ý tưởng   : DFS thu thập bộ ba (cột, hàng, giá trị) cho mọi nút, sắp xếp theo bộ ba, rồi gom theo cột.
 *             Quy tắc phá hòa rõ ràng -> cách "thu thập rồi sắp xếp" an toàn hơn cố gắng giữ thứ tự khi duyệt.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_vertical_order.cpp -o vertical_order
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <tuple>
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

static void collect(const TreeNode *n, int row, int col, std::vector<std::tuple<int, int, int>> &out) {
    if (!n) return;
    out.emplace_back(col, row, n->val);
    collect(n->left, row + 1, col - 1, out);
    collect(n->right, row + 1, col + 1, out);
}

std::vector<std::vector<int>> vertical_order(const TreeNode *root) {
    std::vector<std::tuple<int, int, int>> nodes;
    collect(root, 0, 0, nodes);
    std::sort(nodes.begin(), nodes.end());
    std::vector<std::vector<int>> res;
    int last_col = INT_MIN;
    for (auto &[col, row, val] : nodes) {
        if (col != last_col) { res.emplace_back(); last_col = col; }
        res.back().push_back(val);
    }
    return res;
}

int main() {
    TreeNode *root = build({1, 2, 3, 4, 6, 5, 7});
    auto v = vertical_order(root);
    std::cout << "Theo cot: ";
    for (auto &col : v) {
        std::cout << "[ ";
        for (int x : col) std::cout << x << ' ';
        std::cout << "] ";
    }
    std::cout << '\n';
    // 5 và 6 cùng (hàng 2, cột 0) -> sắp theo giá trị: 1, 5, 6
    assert(v == std::vector<std::vector<int>>({{4}, {2}, {1, 5, 6}, {3}, {7}}));
    free_tree(root);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
