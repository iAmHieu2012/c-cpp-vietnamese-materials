/**
 * @file 24_avl_tree.cpp
 * @brief Thuật toán 6.24 - Cây AVL: BST tự cân bằng bằng các phép xoay, bảo đảm O(log N) cho thêm/xóa/tìm.
 *
 * Đề bài    : BST mà chèn dãy 1, 2, ..., N vẫn giữ chiều cao O(log N).
 * Ý tưởng   : Hệ số cân bằng bf = height(trái) - height(phải) phải thuộc {-1, 0, 1} tại MỌI nút.
 *             Sau khi chèn/xóa, đi ngược lên và sửa 4 trường hợp lệch:
 *               LL (bf > 1, con trái lệch trái)  -> xoay PHẢI tại nút
 *               RR (bf < -1, con phải lệch phải) -> xoay TRÁI tại nút
 *               LR -> xoay trái con trái, rồi xoay phải nút
 *               RL -> xoay phải con phải, rồi xoay trái nút
 *             Mỗi phép xoay O(1) và giữ nguyên thứ tự Inorder.
 * Độ phức tạp: insert/erase/contains O(log N); chiều cao <= 1.44 log2(N + 2)
 * So sánh   : Red-Black Tree (std::set/std::map) cân bằng "lỏng" hơn -> ít xoay khi chèn/xóa,
 *             AVL cân bằng chặt hơn -> tìm kiếm nhanh hơn một chút.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 24_avl_tree.cpp -o avl_tree
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include <vector>

class AVL {
    struct Node {
        int key, h = 1;
        Node *left = nullptr, *right = nullptr;
    };

public:
    AVL() = default;
    ~AVL() { destroy(root_); }
    AVL(const AVL &) = delete;
    AVL &operator=(const AVL &) = delete;

    void insert(int k) { root_ = insert(root_, k); }
    void erase(int k) { root_ = erase(root_, k); }
    bool contains(int k) const {
        for (Node *n = root_; n; n = k < n->key ? n->left : n->right) if (n->key == k) return true;
        return false;
    }
    int height() const { return h(root_); }
    bool valid() const { return check(root_); }
    std::vector<int> keys() const { std::vector<int> v; inorder(root_, v); return v; }

private:
    static int h(const Node *n) { return n ? n->h : 0; }
    static void update(Node *n) { n->h = 1 + std::max(h(n->left), h(n->right)); }
    static int bf(const Node *n) { return h(n->left) - h(n->right); }

    /*      y              x
           / \            / \
          x   C   ==>    A   y
         / \                / \
        A   B              B   C        rotate_right(y) */
    static Node *rotate_right(Node *y) {
        Node *x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;
    }
    static Node *rotate_left(Node *x) {
        Node *y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }
    static Node *rebalance(Node *n) {
        update(n);
        if (bf(n) > 1) {
            if (bf(n->left) < 0) n->left = rotate_left(n->left); // LR -> LL
            return rotate_right(n);
        }
        if (bf(n) < -1) {
            if (bf(n->right) > 0) n->right = rotate_right(n->right); // RL -> RR
            return rotate_left(n);
        }
        return n;
    }
    static Node *insert(Node *n, int k) {
        if (!n) return new Node{k};
        if (k < n->key) n->left = insert(n->left, k);
        else if (k > n->key) n->right = insert(n->right, k);
        else return n;
        return rebalance(n);
    }
    static Node *erase(Node *n, int k) {
        if (!n) return nullptr;
        if (k < n->key) n->left = erase(n->left, k);
        else if (k > n->key) n->right = erase(n->right, k);
        else {
            if (!n->left || !n->right) {
                Node *child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node *succ = n->right;
            while (succ->left) succ = succ->left;
            n->key = succ->key;
            n->right = erase(n->right, succ->key);
        }
        return rebalance(n);
    }
    static bool check(const Node *n) {
        if (!n) return true;
        if (std::abs(bf(n)) > 1 || n->h != 1 + std::max(h(n->left), h(n->right))) return false;
        return check(n->left) && check(n->right);
    }
    static void inorder(const Node *n, std::vector<int> &v) {
        if (!n) return;
        inorder(n->left, v);
        v.push_back(n->key);
        inorder(n->right, v);
    }
    static void destroy(Node *n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    Node *root_ = nullptr;
};

int main() {
    AVL t;
    for (int i = 1; i <= 100000; ++i) t.insert(i); // BST thường sẽ cao 100000
    std::cout << "Chen 1..100000 theo thu tu tang: chieu cao AVL = " << t.height() << '\n';
    assert(t.valid() && t.height() <= 1.45 * std::log2(100000 + 2));

    AVL a;
    std::set<int> ref;
    std::mt19937 rng(154);
    for (int op = 0; op < 20000; ++op) {
        int k = static_cast<int>(rng() % 1000);
        if (rng() % 3) { a.insert(k); ref.insert(k); }
        else { a.erase(k); ref.erase(k); }
        if (op % 1000 == 0) assert(a.valid());
        assert(a.contains(k) == (ref.count(k) == 1));
    }
    assert(a.valid() && a.keys() == std::vector<int>(ref.begin(), ref.end()));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
