/**
 * @file 22_bst_iterator.cpp
 * @brief Thuật toán 6.22 - Iterator duyệt BST theo thứ tự tăng: next()/has_next() O(1) khấu hao, O(H) bộ nhớ.
 *
 * Đề bài    : Thiết kế lớp BSTIterator trả về lần lượt các khóa tăng dần, không chép cả cây ra mảng.
 * Ý tưởng   : Đây là duyệt Inorder lặp (bài 6.2) bị "cắt nhỏ" thành từng bước:
 *             stack giữ dãy nút bên trái chưa thăm. next(): pop đỉnh, rồi đẩy nhánh trái của cây con phải.
 *             Mỗi nút được push/pop đúng một lần -> N lần next() tốn O(N) -> O(1) khấu hao.
 *             Đây chính là cách std::set<int>::iterator::operator++ hoạt động về mặt ý tưởng
 *             (bản thật dùng con trỏ cha thay cho stack).
 * Độ phức tạp: next O(1) khấu hao | bộ nhớ O(H)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 22_bst_iterator.cpp -o bst_iterator
 */

#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <stack>
#include <vector>

struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
};

Node *insert(Node *n, int key) {
    if (!n) return new Node{key};
    if (key < n->key) n->left = insert(n->left, key);
    else if (key > n->key) n->right = insert(n->right, key);
    return n;
}
static void destroy(Node *n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

class BSTIterator {
public:
    explicit BSTIterator(Node *root) { push_left(root); }
    bool has_next() const { return !st_.empty(); }
    int next() {
        Node *n = st_.top();
        st_.pop();
        push_left(n->right);
        return n->key;
    }

private:
    void push_left(Node *n) {
        for (; n; n = n->left) st_.push(n);
    }
    std::stack<Node *> st_;
};

int main() {
    Node *root = nullptr;
    for (int k : {7, 3, 15, 9, 20}) root = insert(root, k);
    BSTIterator it(root);
    std::cout << "Duyet tang dan: ";
    std::vector<int> got;
    while (it.has_next()) got.push_back(it.next());
    for (int k : got) std::cout << k << ' ';
    std::cout << '\n';
    assert(got == std::vector<int>({3, 7, 9, 15, 20}));
    destroy(root);

    std::mt19937 rng(152);
    for (int t = 0; t < 100; ++t) {
        Node *r = nullptr;
        std::set<int> ref;
        for (int i = 0; i < 100; ++i) { int k = static_cast<int>(rng() % 500); r = insert(r, k); ref.insert(k); }
        BSTIterator i2(r);
        for (int k : ref) assert(i2.has_next() && i2.next() == k);
        assert(!i2.has_next());
        destroy(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
