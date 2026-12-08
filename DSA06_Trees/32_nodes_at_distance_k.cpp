/**
 * @file 32_nodes_at_distance_k.cpp
 * @brief Thuật toán 6.32 - Mọi nút cách nút target đúng K cạnh (đi được cả lên cha lẫn xuống con).
 *
 * Đề bài    : Cây nhị phân, nút target và số K. Liệt kê giá trị các nút có khoảng cách đúng K tới target.
 * Ý tưởng   : Cây chỉ có con trỏ xuống. Ghi lại cha của mỗi nút bằng một lần DFS -> cây trở thành
 *             ĐỒ THỊ VÔ HƯỚNG. Sau đó BFS từ target, dừng ở tầng K. Nhớ đánh dấu đã thăm để không đi ngược lại.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 32_nodes_at_distance_k.cpp -o nodes_at_distance_k
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <unordered_set>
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

static void record_parents(TreeNode *n, TreeNode *par, std::unordered_map<TreeNode *, TreeNode *> &parent) {
    if (!n) return;
    parent[n] = par;
    record_parents(n->left, n, parent);
    record_parents(n->right, n, parent);
}

std::vector<int> distance_k(TreeNode *root, TreeNode *target, int k) {
    std::unordered_map<TreeNode *, TreeNode *> parent;
    record_parents(root, nullptr, parent);
    std::unordered_set<TreeNode *> seen{target};
    std::queue<TreeNode *> q;
    q.push(target);
    for (int d = 0; d < k && !q.empty(); ++d) {
        for (size_t cnt = q.size(); cnt > 0; --cnt) {
            TreeNode *n = q.front();
            q.pop();
            for (TreeNode *next : {n->left, n->right, parent[n]})
                if (next && seen.insert(next).second) q.push(next);
        }
    }
    std::vector<int> res;
    while (!q.empty()) { res.push_back(q.front()->val); q.pop(); }
    std::sort(res.begin(), res.end());
    return res;
}

int main() {
    TreeNode *root = build({3, 5, 1, 6, 2, 0, 8, NUL, NUL, 7, 4});
    TreeNode *target = root->left; // nút 5
    auto r = distance_k(root, target, 2);
    std::cout << "Cac nut cach nut 5 dung 2 canh: ";
    for (int x : r) std::cout << x << ' ';
    std::cout << '\n';
    assert(r == std::vector<int>({1, 4, 7})); // 7, 4 (xuống) và 1 (lên 3 rồi sang phải)
    assert(distance_k(root, target, 0) == std::vector<int>({5}));
    assert(distance_k(root, target, 3) == std::vector<int>({0, 8}));
    assert(distance_k(root, target, 10).empty());
    free_tree(root);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
