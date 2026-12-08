/**
 * @file 10_path_sum.cpp
 * @brief Thuật toán 6.10 - Tổng đường đi: gốc tới lá (có/liệt kê) và đếm mọi đường đi xuống có tổng = K.
 *
 * Đề bài    : (a) Có đường từ gốc tới LÁ nào có tổng = target không? (b) Liệt kê mọi đường như vậy.
 *             (c) Path Sum III: đếm số đường đi XUỐNG (bắt đầu/kết thúc ở nút bất kỳ) có tổng = target.
 * Ý tưởng   : (a), (b) DFS mang theo tổng còn lại; quay lui (pop_back) sau khi duyệt xong một nhánh.
 *             (c) Prefix Sum trên đường từ gốc: đoạn (u, v] có tổng target <=> pre[v] - pre[u] = target.
 *                 Dùng hash map đếm prefix trên đường hiện tại (giống bài 3.15), nhớ GIẢM đếm khi quay lui.
 * Độ phức tạp: (a) O(N) | (b) O(N * H) để chép đường | (c) O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_path_sum.cpp -o path_sum
 */

#include <cassert>
#include <climits>
#include <iostream>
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

bool has_path_sum(const TreeNode *n, long long target) {
    if (!n) return false;
    target -= n->val;
    if (!n->left && !n->right) return target == 0;
    return has_path_sum(n->left, target) || has_path_sum(n->right, target);
}

static void collect(const TreeNode *n, long long remain, std::vector<int> &path, std::vector<std::vector<int>> &out) {
    if (!n) return;
    path.push_back(n->val);
    remain -= n->val;
    if (!n->left && !n->right && remain == 0) out.push_back(path);
    collect(n->left, remain, path, out);
    collect(n->right, remain, path, out);
    path.pop_back(); // Quay lui
}
std::vector<std::vector<int>> all_path_sums(const TreeNode *root, long long target) {
    std::vector<std::vector<int>> out;
    std::vector<int> path;
    collect(root, target, path, out);
    return out;
}

static long long count_dfs(const TreeNode *n, long long pre, long long target, std::unordered_map<long long, int> &cnt) {
    if (!n) return 0;
    pre += n->val;
    long long res = cnt.count(pre - target) ? cnt[pre - target] : 0;
    ++cnt[pre];
    res += count_dfs(n->left, pre, target, cnt) + count_dfs(n->right, pre, target, cnt);
    --cnt[pre]; // Quay lui: prefix này không còn trên đường đi
    return res;
}
long long count_paths(const TreeNode *root, long long target) {
    std::unordered_map<long long, int> cnt{{0, 1}};
    return count_dfs(root, 0, target, cnt);
}

// Vét cạn cho (c): từ mỗi nút, đi xuống mọi hướng
static long long from(const TreeNode *n, long long remain) {
    if (!n) return 0;
    remain -= n->val;
    return (remain == 0) + from(n->left, remain) + from(n->right, remain);
}
static long long brute(const TreeNode *n, long long target) {
    return n ? from(n, target) + brute(n->left, target) + brute(n->right, target) : 0;
}

int main() {
    TreeNode *root = build({5, 4, 8, 11, NUL, 13, 4, 7, 2, NUL, NUL, 5, 1});
    auto paths = all_path_sums(root, 22);
    std::cout << "Cac duong goc->la tong 22:\n";
    for (auto &p : paths) {
        std::cout << "  ";
        for (int x : p) std::cout << x << ' ';
        std::cout << '\n';
    }
    assert(has_path_sum(root, 22) && !has_path_sum(root, 100));
    assert(paths == std::vector<std::vector<int>>({{5, 4, 11, 2}, {5, 8, 4, 5}}));
    free_tree(root);

    TreeNode *t3 = build({10, 5, -3, 3, 2, NUL, 11, 3, -2, NUL, 1});
    assert(count_paths(t3, 8) == 3);
    free_tree(t3);

    std::mt19937 rng(140);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 25);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(rng() % 7) - 3;
        TreeNode *r = build(v);
        long long target = static_cast<long long>(rng() % 7) - 3;
        assert(count_paths(r, target) == brute(r, target));
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
