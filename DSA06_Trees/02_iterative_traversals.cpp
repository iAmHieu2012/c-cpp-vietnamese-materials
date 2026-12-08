/**
 * @file 02_iterative_traversals.cpp
 * @brief Thuật toán 6.2 - Duyệt cây KHÔNG đệ quy bằng stack: Preorder, Inorder, Postorder.
 *
 * Đề bài    : Duyệt cây có thể sâu tới 10^6 tầng (cây lệch) mà không tràn call stack.
 * Ý tưởng   : - Preorder: pop nút, thăm, push con PHẢI trước rồi con TRÁI (để trái được pop trước).
 *             - Inorder : đi sâu hết bên trái và push dọc đường; pop ra thì thăm rồi chuyển sang cây con phải.
 *             - Postorder: Preorder kiểu "Gốc - Phải - Trái" rồi ĐẢO NGƯỢC kết quả = "Trái - Phải - Gốc".
 * Độ phức tạp: O(N) thời gian | O(H) bộ nhớ heap (stack tự quản lý, không giới hạn ~8MB như call stack)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_iterative_traversals.cpp -o iterative_traversals
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
#include <stack>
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

std::vector<int> preorder_iter(TreeNode *root) {
    std::vector<int> out;
    std::stack<TreeNode *> st;
    if (root) st.push(root);
    while (!st.empty()) {
        TreeNode *n = st.top();
        st.pop();
        out.push_back(n->val);
        if (n->right) st.push(n->right);
        if (n->left) st.push(n->left);
    }
    return out;
}

std::vector<int> inorder_iter(TreeNode *root) {
    std::vector<int> out;
    std::stack<TreeNode *> st;
    TreeNode *cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }
        cur = st.top();
        st.pop();
        out.push_back(cur->val);
        cur = cur->right;
    }
    return out;
}

std::vector<int> postorder_iter(TreeNode *root) {
    std::vector<int> out;
    std::stack<TreeNode *> st;
    if (root) st.push(root);
    while (!st.empty()) {
        TreeNode *n = st.top();
        st.pop();
        out.push_back(n->val);
        if (n->left) st.push(n->left);   // Ngược với preorder: trái push trước
        if (n->right) st.push(n->right);
    }
    std::reverse(out.begin(), out.end());
    return out;
}

static void rec(TreeNode *n, int mode, std::vector<int> &out) {
    if (!n) return;
    if (mode == 0) out.push_back(n->val);
    rec(n->left, mode, out);
    if (mode == 1) out.push_back(n->val);
    rec(n->right, mode, out);
    if (mode == 2) out.push_back(n->val);
}

int main() {
    TreeNode *root = build({1, 2, 3, 4, 5, NUL, 6});
    std::cout << "Inorder (khong de quy): ";
    for (int x : inorder_iter(root)) std::cout << x << ' ';
    std::cout << '\n';
    free_tree(root);

    std::mt19937 rng(132);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 30);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(i);
        TreeNode *r = build(v);
        std::vector<int> a, b, c;
        rec(r, 0, a);
        rec(r, 1, b);
        rec(r, 2, c);
        assert(preorder_iter(r) == a && inorder_iter(r) == b && postorder_iter(r) == c);
        free_tree(r);
    }

    // Cây lệch trái sâu 200000 tầng: bản lặp chạy tốt (bản đệ quy có nguy cơ tràn stack)
    TreeNode *deep = new TreeNode{0};
    TreeNode *cur = deep;
    for (int i = 1; i < 200000; ++i) cur = cur->left = new TreeNode{i};
    assert(inorder_iter(deep).front() == 199999);
    for (TreeNode *p = deep; p;) { TreeNode *next = p->left; delete p; p = next; } // Giải phóng không đệ quy
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
