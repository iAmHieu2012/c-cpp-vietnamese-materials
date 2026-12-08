/**
 * @file 11_max_path_sum.cpp
 * @brief Thuật toán 6.11 - Tổng đường đi lớn nhất giữa hai nút BẤT KỲ (Binary Tree Maximum Path Sum).
 *
 * Đề bài    : Đường đi là dãy nút nối nhau bằng cạnh, mỗi nút xuất hiện tối đa 1 lần, có ít nhất 1 nút.
 *             Giá trị nút có thể âm. Tìm tổng lớn nhất.
 * Ý tưởng   : Giống bài đường kính (6.6): DFS trả về "tổng lớn nhất của nhánh đi XUỐNG từ nút này"
 *             = val + max(0, nhánh trái, nhánh phải) (nhánh âm thì bỏ, lấy 0).
 *             Đường đi "uốn" tại nút n có tổng val + max(0, trái) + max(0, phải) -> cập nhật đáp án.
 *             Không được trả về đường uốn cho nút cha vì đường đi không được rẽ nhánh.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_max_path_sum.cpp -o max_path_sum
 */

#include <algorithm>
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

static long long gain(const TreeNode *n, long long &best) {
    if (!n) return 0;
    long long l = std::max(0LL, gain(n->left, best));
    long long r = std::max(0LL, gain(n->right, best));
    best = std::max(best, n->val + l + r);
    return n->val + std::max(l, r);
}

long long max_path_sum(const TreeNode *root) {
    long long best = LLONG_MIN;
    gain(root, best);
    return best;
}

// Vét cạn: biến cây thành đồ thị, thử DFS từ mọi nút
static void to_graph(TreeNode *n, std::vector<TreeNode *> &nodes) {
    if (!n) return;
    nodes.push_back(n);
    to_graph(n->left, nodes);
    to_graph(n->right, nodes);
}
static void walk(TreeNode *n, TreeNode *from, long long sum, long long &best,
                 const std::vector<std::pair<TreeNode *, TreeNode *>> &parent) {
    sum += n->val;
    best = std::max(best, sum);
    TreeNode *par = nullptr;
    for (auto &pc : parent) if (pc.first == n) par = pc.second;
    for (TreeNode *next : {n->left, n->right, par})
        if (next && next != from) walk(next, n, sum, best, parent);
}

int main() {
    TreeNode *a = build({-10, 9, 20, NUL, NUL, 15, 7});
    std::cout << "Tong duong di lon nhat = " << max_path_sum(a) << " (15 -> 20 -> 7)\n";
    assert(max_path_sum(a) == 42);
    free_tree(a);
    TreeNode *b = build({-3});
    assert(max_path_sum(b) == -3); // Toàn số âm: phải chọn ít nhất 1 nút
    free_tree(b);

    std::mt19937 rng(141);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> v(1 + rng() % 15);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(rng() % 21) - 10;
        TreeNode *r = build(v);
        std::vector<TreeNode *> nodes;
        to_graph(r, nodes);
        std::vector<std::pair<TreeNode *, TreeNode *>> parent; // (con, cha)
        for (TreeNode *n : nodes) for (TreeNode *c : {n->left, n->right}) if (c) parent.push_back({c, n});
        long long best = LLONG_MIN;
        for (TreeNode *s : nodes) walk(s, nullptr, 0, best, parent);
        assert(max_path_sum(r) == best);
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
