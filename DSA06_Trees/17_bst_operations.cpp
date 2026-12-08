/**
 * @file 17_bst_operations.cpp
 * @brief Thuật toán 6.17 - Cây nhị phân tìm kiếm (BST): thêm, tìm, xóa (3 trường hợp), min/max.
 *
 * Đề bài    : Cài đặt BST lưu tập hợp số nguyên phân biệt.
 * Ý tưởng   : Bất biến: mọi khóa ở cây con trái < khóa nút < mọi khóa ở cây con phải.
 *             Xóa nút n:
 *             1) n là lá: xóa luôn.
 *             2) n có 1 con: nối con đó thẳng lên vị trí của n.
 *             3) n có 2 con: chép giá trị của nút kế tiếp theo inorder (min của cây con phải) vào n,
 *                rồi xóa nút kế tiếp đó (nó có tối đa 1 con phải -> quay về trường hợp 1 hoặc 2).
 * Độ phức tạp: O(H): trung bình O(log N), xấu nhất O(N) khi chèn dãy đã sắp xếp (cây suy biến thành danh sách).
 *             -> Cần cây tự cân bằng (AVL bài 24, Red-Black của std::set) để bảo đảm O(log N).
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_bst_operations.cpp -o bst_operations
 */

#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>

class BST {
    struct Node {
        int key;
        Node *left = nullptr, *right = nullptr;
    };

public:
    BST() = default;
    ~BST() { destroy(root_); }
    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;

    bool insert(int k) {
        Node **link = &root_; // Con trỏ tới "ô" chứa con trỏ nút -> không cần nhớ nút cha
        while (*link) {
            if (k == (*link)->key) return false;
            link = (k < (*link)->key) ? &(*link)->left : &(*link)->right;
        }
        *link = new Node{k};
        return true;
    }
    bool contains(int k) const {
        for (Node *n = root_; n; n = (k < n->key) ? n->left : n->right)
            if (n->key == k) return true;
        return false;
    }
    bool erase(int k) { return erase(root_, k); }
    int min() const { Node *n = root_; while (n->left) n = n->left; return n->key; }
    int max() const { Node *n = root_; while (n->right) n = n->right; return n->key; }
    std::vector<int> inorder() const { std::vector<int> v; inorder(root_, v); return v; }

private:
    static bool erase(Node *&n, int k) { // Tham chiếu tới con trỏ: gán n = ... sửa luôn liên kết của cha
        if (!n) return false;
        if (k < n->key) return erase(n->left, k);
        if (k > n->key) return erase(n->right, k);
        if (n->left && n->right) {
            Node *succ = n->right;
            while (succ->left) succ = succ->left;
            n->key = succ->key;
            return erase(n->right, succ->key);
        }
        Node *child = n->left ? n->left : n->right; // Trường hợp 1 và 2
        delete n;
        n = child;
        return true;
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
    BST t;
    for (int k : {50, 30, 70, 20, 40, 60, 80}) t.insert(k);
    t.erase(20); // lá
    t.erase(30); // 1 con
    t.erase(50); // 2 con (gốc)
    std::cout << "Sau khi xoa 20, 30, 50: ";
    for (int k : t.inorder()) std::cout << k << ' ';
    std::cout << "| min = " << t.min() << ", max = " << t.max() << '\n';
    assert(t.inorder() == std::vector<int>({40, 60, 70, 80}));

    BST b;
    std::set<int> ref;
    std::mt19937 rng(145);
    for (int op = 0; op < 5000; ++op) {
        int k = static_cast<int>(rng() % 200);
        switch (rng() % 3) {
            case 0: assert(b.insert(k) == ref.insert(k).second); break;
            case 1: assert(b.erase(k) == (ref.erase(k) == 1)); break;
            default: assert(b.contains(k) == (ref.count(k) == 1));
        }
    }
    assert(b.inorder() == std::vector<int>(ref.begin(), ref.end()));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
