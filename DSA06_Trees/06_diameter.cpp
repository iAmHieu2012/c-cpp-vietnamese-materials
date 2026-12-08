/**
 * @file 06_diameter.cpp
 * @brief Thuật toán 6.6 - Đường kính cây nhị phân (đường đi dài nhất giữa hai nút, tính theo số cạnh).
 *
 * Đề bài    : Đường đi dài nhất có thể KHÔNG đi qua gốc.
 * Ý tưởng   : Đường đi dài nhất "uốn" tại một nút n nào đó, có độ dài = height(n->left) + height(n->right).
 *             Trong cùng một lần DFS tính chiều cao, cập nhật đáp án toàn cục tại mỗi nút -> O(N).
 *             (Gọi height() riêng cho từng nút sẽ là O(N^2).)
 *             Đây là khuôn mẫu "hàm trả về một thứ, nhưng cập nhật đáp án bằng thứ khác" dùng rất nhiều trên cây.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_diameter.cpp -o diameter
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

// Trả về chiều cao (số nút trên đường dài nhất xuống lá), cập nhật best = số cạnh dài nhất
static int dfs(const TreeNode *n, int &best) {
    if (!n) return 0;
    int l = dfs(n->left, best), r = dfs(n->right, best);
    best = std::max(best, l + r);
    return 1 + std::max(l, r);
}

int diameter(const TreeNode *root) {
    int best = 0;
    dfs(root, best);
    return best;
}

static int height(const TreeNode *n) { return n ? 1 + std::max(height(n->left), height(n->right)) : 0; }
static int brute(const TreeNode *n) { // O(N^2)
    if (!n) return 0;
    return std::max({height(n->left) + height(n->right), brute(n->left), brute(n->right)});
}

int main() {
    TreeNode *root = build({1, 2, 3, 4, 5});
    std::cout << "Duong kinh = " << diameter(root) << " canh (4 -> 2 -> 1 -> 3)\n";
    assert(diameter(root) == 3);
    free_tree(root);

    std::mt19937 rng(136);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 40);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 3 == 0) ? NUL : static_cast<int>(i);
        TreeNode *r = build(v);
        assert(diameter(r) == brute(r));
        free_tree(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
