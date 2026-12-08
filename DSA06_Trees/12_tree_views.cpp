/**
 * @file 12_tree_views.cpp
 * @brief Thuật toán 6.12 - Các góc nhìn của cây: nhìn từ trái, phải, trên xuống, dưới lên.
 *
 * Đề bài    : - Right view: nút cuối cùng của mỗi tầng. Left view: nút đầu tiên của mỗi tầng.
 *             - Top view: theo từng cột ngang (gốc cột 0, con trái cột - 1, con phải cột + 1), nút ở tầng CAO nhất.
 *             - Bottom view: theo từng cột, nút ở tầng THẤP nhất (cùng tầng thì lấy nút xuất hiện sau theo BFS).
 * Ý tưởng   : BFS mang theo (nút, cột). Top view: chỉ ghi lần ĐẦU gặp cột. Bottom view: luôn GHI ĐÈ.
 *             std::map giữ các cột theo thứ tự từ trái sang phải.
 * Độ phức tạp: O(N log N) do std::map (O(N) nếu dùng mảng dịch chỉ số)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_tree_views.cpp -o tree_views
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <map>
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

std::vector<int> side_view(TreeNode *root, bool right) {
    std::vector<int> out;
    std::queue<TreeNode *> q;
    if (root) q.push(root);
    while (!q.empty()) {
        size_t cnt = q.size();
        for (size_t i = 0; i < cnt; ++i) {
            TreeNode *n = q.front();
            q.pop();
            if ((right && i + 1 == cnt) || (!right && i == 0)) out.push_back(n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
    }
    return out;
}

std::vector<int> vertical_view(TreeNode *root, bool top) {
    std::map<int, int> col_val;
    std::queue<std::pair<TreeNode *, int>> q;
    if (root) q.push({root, 0});
    while (!q.empty()) {
        auto [n, col] = q.front();
        q.pop();
        if (!top || !col_val.count(col)) col_val[col] = n->val;
        if (n->left) q.push({n->left, col - 1});
        if (n->right) q.push({n->right, col + 1});
    }
    std::vector<int> out;
    for (auto &[col, val] : col_val) out.push_back(val);
    return out;
}

int main() {
    /*            1
                /   \
               2     3
                \   / \
                 4 5   6
                  \
                   7          */
    TreeNode *root = build({1, 2, 3, NUL, 4, 5, 6, NUL, 7});
    auto print = [](const char *name, const std::vector<int> &v) {
        std::cout << name << ": ";
        for (int x : v) std::cout << x << ' ';
        std::cout << '\n';
    };
    print("Right view ", side_view(root, true));
    print("Left view  ", side_view(root, false));
    print("Top view   ", vertical_view(root, true));
    print("Bottom view", vertical_view(root, false));
    assert(side_view(root, true) == std::vector<int>({1, 3, 6, 7}));
    assert(side_view(root, false) == std::vector<int>({1, 2, 4, 7}));
    assert(vertical_view(root, true) == std::vector<int>({2, 1, 3, 6}));   // cột -1, 0, 1, 2
    assert(vertical_view(root, false) == std::vector<int>({2, 5, 7, 6})); // 4 và 5 cùng cột 0 tầng 2, 7 ở tầng 3
    free_tree(root);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
