/**
 * @file 04_morris_traversal.cpp
 * @brief Thuật toán 6.4 - Duyệt Inorder/Preorder Morris với O(1) bộ nhớ (không stack, không đệ quy).
 *
 * Đề bài    : Duyệt cây nhị phân theo Inorder chỉ dùng O(1) bộ nhớ phụ.
 * Ý tưởng   : Tận dụng các con trỏ nullptr ở nút lá làm "đường về" tạm thời (Threaded Binary Tree).
 *             Với nút cur có cây con trái: tìm pred = nút PHẢI NHẤT của cây con trái (nút đứng ngay trước cur).
 *             - pred->right == nullptr: lần đầu tới -> tạo luồng pred->right = cur, đi sang trái.
 *             - pred->right == cur: đã duyệt xong cây con trái -> xóa luồng (trả lại cây nguyên vẹn),
 *               thăm cur, đi sang phải.
 *             Preorder: thăm cur ngay lúc TẠO luồng thay vì lúc xóa luồng.
 * Độ phức tạp: O(N) thời gian (mỗi cạnh đi qua tối đa 3 lần) | O(1) bộ nhớ
 * Lưu ý     : Cây bị sửa TẠM THỜI trong lúc duyệt -> không an toàn nếu nhiều luồng đọc cây cùng lúc.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_morris_traversal.cpp -o morris_traversal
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

std::vector<int> morris(TreeNode *root, bool preorder) {
    std::vector<int> out;
    TreeNode *cur = root;
    while (cur) {
        if (!cur->left) {
            out.push_back(cur->val);
            cur = cur->right;
            continue;
        }
        TreeNode *pred = cur->left;
        while (pred->right && pred->right != cur) pred = pred->right;
        if (!pred->right) {
            if (preorder) out.push_back(cur->val);
            pred->right = cur; // Tạo luồng quay về
            cur = cur->left;
        } else {
            pred->right = nullptr; // Xóa luồng, khôi phục cây
            if (!preorder) out.push_back(cur->val);
            cur = cur->right;
        }
    }
    return out;
}

static void rec(TreeNode *n, bool pre, std::vector<int> &out) {
    if (!n) return;
    if (pre) out.push_back(n->val);
    rec(n->left, pre, out);
    if (!pre) out.push_back(n->val);
    rec(n->right, pre, out);
}

int main() {
    TreeNode *root = build({4, 2, 6, 1, 3, 5, 7});
    std::cout << "Morris Inorder: ";
    for (int x : morris(root, false)) std::cout << x << ' ';
    std::cout << '\n';
    assert(morris(root, false) == std::vector<int>({1, 2, 3, 4, 5, 6, 7}));
    free_tree(root);

    std::mt19937 rng(134);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 30);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(i);
        TreeNode *r = build(v);
        std::vector<int> in, pre;
        rec(r, false, in);
        rec(r, true, pre);
        assert(morris(r, false) == in && morris(r, true) == pre);
        std::vector<int> again; // Cây phải được khôi phục nguyên vẹn sau khi duyệt
        rec(r, false, again);
        assert(again == in);
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
