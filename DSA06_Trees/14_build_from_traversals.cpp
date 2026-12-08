/**
 * @file 14_build_from_traversals.cpp
 * @brief Thuật toán 6.14 - Dựng lại cây từ Preorder + Inorder (và Postorder + Inorder).
 *
 * Đề bài    : Cho hai thứ tự duyệt của cây có các giá trị PHÂN BIỆT, dựng lại cây.
 * Ý tưởng   : Phần tử đầu của Preorder (hoặc cuối của Postorder) là GỐC.
 *             Tìm gốc trong Inorder: bên trái là cây con trái (k phần tử), bên phải là cây con phải.
 *             Đệ quy trên các đoạn tương ứng. Dùng hash map giá trị -> vị trí trong Inorder để tìm O(1).
 *             Lưu ý: Preorder + Postorder KHÔNG xác định duy nhất cây (nút chỉ có một con: trái hay phải?).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_build_from_traversals.cpp -o build_from_traversals
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <unordered_map>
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

class Builder {
public:
    Builder(const std::vector<int> &order, const std::vector<int> &in) : order_(order) {
        for (int i = 0; i < static_cast<int>(in.size()); ++i) pos_[in[i]] = i;
    }
    // order_ là preorder: gốc ở đầu đoạn [ol, ol + len)
    TreeNode *from_pre(int ol, int il, int len) {
        if (len == 0) return nullptr;
        TreeNode *root = new TreeNode{order_[ol]};
        int k = pos_[root->val] - il; // Số nút cây con trái
        root->left = from_pre(ol + 1, il, k);
        root->right = from_pre(ol + 1 + k, il + k + 1, len - k - 1);
        return root;
    }
    // order_ là postorder: gốc ở CUỐI đoạn [ol, ol + len)
    TreeNode *from_post(int ol, int il, int len) {
        if (len == 0) return nullptr;
        TreeNode *root = new TreeNode{order_[ol + len - 1]};
        int k = pos_[root->val] - il;
        root->left = from_post(ol, il, k);
        root->right = from_post(ol + k, il + k + 1, len - k - 1);
        return root;
    }

private:
    const std::vector<int> &order_;
    std::unordered_map<int, int> pos_;
};

static void walk(const TreeNode *n, int mode, std::vector<int> &out) {
    if (!n) return;
    if (mode == 0) out.push_back(n->val);
    walk(n->left, mode, out);
    if (mode == 1) out.push_back(n->val);
    walk(n->right, mode, out);
    if (mode == 2) out.push_back(n->val);
}
static bool same(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

int main() {
    std::vector<int> pre = {3, 9, 20, 15, 7}, in = {9, 3, 15, 20, 7};
    TreeNode *t = Builder(pre, in).from_pre(0, 0, 5);
    TreeNode *expected = build({3, 9, 20, NUL, NUL, 15, 7});
    std::cout << "Dung lai tu Preorder + Inorder: " << (same(t, expected) ? "dung" : "sai") << '\n';
    assert(same(t, expected));
    free_tree(t);
    free_tree(expected);

    std::mt19937 rng(142);
    for (int k = 0; k < 300; ++k) {
        std::vector<int> v(rng() % 25);
        std::iota(v.begin(), v.end(), 100); // Giá trị phân biệt
        for (size_t i = 1; i < v.size(); ++i) if (rng() % 4 == 0) v[i] = NUL;
        TreeNode *r = build(v);
        std::vector<int> p, i, q;
        walk(r, 0, p);
        walk(r, 1, i);
        walk(r, 2, q);
        int n = static_cast<int>(i.size());
        TreeNode *a = Builder(p, i).from_pre(0, 0, n), *b = Builder(q, i).from_post(0, 0, n);
        assert(same(a, r) && same(b, r));
        free_tree(a);
        free_tree(b);
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
