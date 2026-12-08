/**
 * @file 03_level_order_zigzag.cpp
 * @brief Thuật toán 6.3 - Duyệt theo tầng tách từng tầng, duyệt zigzag và độ rộng lớn nhất của cây.
 *
 * Đề bài    : (a) Trả về các tầng riêng biệt [[3], [9, 20], [15, 7]].
 *             (b) Zigzag: tầng chẵn trái -> phải, tầng lẻ phải -> trái.
 *             (c) Độ rộng lớn nhất: số vị trí giữa nút trái nhất và phải nhất của một tầng (tính cả chỗ trống).
 * Ý tưởng   : BFS; tại đầu mỗi vòng, q.size() chính là số nút của tầng hiện tại -> xử lý đúng chừng đó nút.
 *             (c) Đánh số nút như heap: con của i là 2i và 2i + 1. Trừ đi chỉ số đầu tầng ở mỗi tầng để số không
 *                 tăng quá nhanh (cây lệch sâu 64 tầng sẽ tràn số nếu không làm vậy).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_level_order_zigzag.cpp -o level_order_zigzag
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

std::vector<std::vector<int>> levels(TreeNode *root, bool zigzag) {
    std::vector<std::vector<int>> res;
    std::queue<TreeNode *> q;
    if (root) q.push(root);
    while (!q.empty()) {
        size_t count = q.size();
        std::vector<int> level;
        for (size_t i = 0; i < count; ++i) {
            TreeNode *n = q.front();
            q.pop();
            level.push_back(n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
        if (zigzag && res.size() % 2 == 1) std::reverse(level.begin(), level.end());
        res.push_back(level);
    }
    return res;
}

unsigned long long max_width(TreeNode *root) {
    if (!root) return 0;
    unsigned long long best = 0;
    std::queue<std::pair<TreeNode *, unsigned long long>> q;
    q.push({root, 0});
    while (!q.empty()) {
        size_t count = q.size();
        unsigned long long first = q.front().second, last = first;
        for (size_t i = 0; i < count; ++i) {
            auto [n, idx] = q.front();
            q.pop();
            idx -= first; // Chuẩn hóa: nút đầu tầng có chỉ số 0
            last = idx;
            if (n->left) q.push({n->left, 2 * idx});
            if (n->right) q.push({n->right, 2 * idx + 1});
        }
        best = std::max(best, last + 1);
    }
    return best;
}

int main() {
    TreeNode *root = build({3, 9, 20, NUL, NUL, 15, 7});
    auto z = levels(root, true);
    std::cout << "Zigzag: ";
    for (auto &lv : z) {
        std::cout << "[ ";
        for (int x : lv) std::cout << x << ' ';
        std::cout << "] ";
    }
    std::cout << '\n';
    assert(levels(root, false) == std::vector<std::vector<int>>({{3}, {9, 20}, {15, 7}}));
    assert(z == std::vector<std::vector<int>>({{3}, {20, 9}, {15, 7}}));
    free_tree(root);

    TreeNode *w = build({1, 3, 2, 5, 3, NUL, 9});
    assert(max_width(w) == 4); // Tầng cuối: 5, 3, (trống), 9
    free_tree(w);
    TreeNode *w2 = build({1, 3, 2, 5, NUL, NUL, 9, 6, NUL, 7});
    assert(max_width(w2) == 7);
    free_tree(w2);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
