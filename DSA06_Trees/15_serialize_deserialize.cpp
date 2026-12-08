/**
 * @file 15_serialize_deserialize.cpp
 * @brief Thuật toán 6.15 - Tuần tự hóa (Serialize) cây thành chuỗi và khôi phục (Deserialize).
 *
 * Đề bài    : Chuyển cây bất kỳ (giá trị có thể trùng, có thể âm) thành chuỗi để lưu file/gửi mạng,
 *             rồi dựng lại ĐÚNG cấu trúc từ chuỗi đó.
 * Ý tưởng   : Preorder có ghi lại cả nút rỗng bằng ký hiệu '#'. Ví dụ cây 1(2, 3(4, 5)) -> "1 2 # # 3 4 # # 5 # #".
 *             Khác với bài 6.14, ghi nút rỗng làm Preorder ĐỦ để xác định duy nhất cây, kể cả khi giá trị trùng nhau.
 *             Deserialize: đọc token theo đúng thứ tự Preorder; '#' trả về nullptr.
 * Độ phức tạp: O(N) cả hai chiều
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_serialize_deserialize.cpp -o serialize_deserialize
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <random>
#include <sstream>
#include <string>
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

static void ser(const TreeNode *n, std::ostringstream &out) {
    if (!n) { out << "# "; return; }
    out << n->val << ' ';
    ser(n->left, out);
    ser(n->right, out);
}
std::string serialize(const TreeNode *root) {
    std::ostringstream out;
    ser(root, out);
    return out.str();
}

static TreeNode *des(std::istringstream &in) {
    std::string tok;
    if (!(in >> tok) || tok == "#") return nullptr;
    TreeNode *n = new TreeNode{std::stoi(tok)};
    n->left = des(in);
    n->right = des(in);
    return n;
}
TreeNode *deserialize(const std::string &data) {
    std::istringstream in(data);
    return des(in);
}

static bool same(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

int main() {
    TreeNode *root = build({1, 2, 3, NUL, NUL, 4, 5});
    std::string s = serialize(root);
    std::cout << "Serialize: \"" << s << "\"\n";
    assert(s == "1 2 # # 3 4 # # 5 # # ");
    TreeNode *back = deserialize(s);
    assert(same(root, back));
    free_tree(root);
    free_tree(back);

    std::mt19937 rng(143);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 30);
        for (size_t i = 0; i < v.size(); ++i) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : static_cast<int>(rng() % 5) - 2;
        TreeNode *r = build(v), *r2 = deserialize(serialize(r));
        assert(same(r, r2));
        free_tree(r);
        free_tree(r2);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
