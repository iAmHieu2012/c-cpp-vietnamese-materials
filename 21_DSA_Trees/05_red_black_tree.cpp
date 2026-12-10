/**
 * @file 05_red_black_tree.cpp
 * @brief Bài 4.4: Cài đặt cây Đỏ - Đen (Red-Black Tree) với đủ thao tác chèn và xóa O(log N), kiểm tra 5 tính chất sau mỗi thao tác.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 05_red_black_tree.cpp -o 05_red_black_tree
 */

#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>

// =============================================================================
// 5 TÍNH CHẤT CỦA CÂY ĐỎ - ĐEN (cùng với tính chất BST):
//   1. Mỗi node là Đỏ hoặc Đen.
//   2. Gốc là Đen.
//   3. Mọi lá NIL (node rỗng) là Đen.
//   4. Node Đỏ không có con Đỏ (không có hai node Đỏ liền nhau).
//   5. Mọi đường đi từ một node xuống các lá NIL có CÙNG số node Đen (black-height).
// => Đường dài nhất <= 2 lần đường ngắn nhất => chiều cao <= 2 log2(N + 1).
//
// Cài đặt theo sách CLRS: dùng MỘT node lính canh NIL_ (màu Đen) thay cho mọi nullptr,
// giúp các phép xoay và sửa màu không phải kiểm tra nullptr liên tục.
// =============================================================================
class RedBlackTree {
    enum Color { RED, BLACK };
    struct Node {
        int key;
        Color color;
        Node *left, *right, *parent;
    };

public:
    RedBlackTree() {
        NIL_ = new Node{0, BLACK, nullptr, nullptr, nullptr};
        root_ = NIL_;
    }
    ~RedBlackTree() {
        destroy(root_);
        delete NIL_;
    }
    RedBlackTree(const RedBlackTree &) = delete;
    RedBlackTree &operator=(const RedBlackTree &) = delete;

    bool contains(int key) const { return find(key) != NIL_; }

    // ------------------------------- CHÈN -------------------------------
    bool insert(int key) {
        Node *parent = NIL_, *cur = root_;
        while (cur != NIL_) { // Chèn như BST thường
            parent = cur;
            if (key == cur->key) return false;
            cur = (key < cur->key) ? cur->left : cur->right;
        }
        Node *z = new Node{key, RED, NIL_, NIL_, parent}; // Node mới luôn ĐỎ (không làm hỏng tính chất 5)
        if (parent == NIL_) root_ = z;
        else if (key < parent->key) parent->left = z;
        else parent->right = z;
        insert_fixup(z);
        ++size_;
        return true;
    }

    // ------------------------------- XÓA -------------------------------
    bool erase(int key) {
        Node *z = find(key);
        if (z == NIL_) return false;
        Node *y = z;                // Node thực sự bị gỡ khỏi cây
        Color y_original = y->color;
        Node *x;                    // Node lên thế chỗ y
        if (z->left == NIL_) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == NIL_) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);  // Node kế tiếp theo In-order
            y_original = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;      // x có thể là NIL_: vẫn cần parent cho bước sửa
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        --size_;
        if (y_original == BLACK) erase_fixup(x); // Gỡ một node Đen làm hụt black-height -> phải sửa
        return true;
    }

    size_t size() const { return size_; }
    int height() const { return height(root_); }

    // Kiểm tra đủ 5 tính chất + thứ tự BST. Trả về false nếu vi phạm.
    bool valid() const {
        if (root_->color != BLACK) return false;
        int bh = 0;
        return check(root_, nullptr, nullptr, bh);
    }

    std::vector<int> inorder() const {
        std::vector<int> out;
        inorder(root_, out);
        return out;
    }

private:
    Node *find(int key) const {
        Node *cur = root_;
        while (cur != NIL_ && cur->key != key) cur = (key < cur->key) ? cur->left : cur->right;
        return cur;
    }
    Node *minimum(Node *n) const {
        while (n->left != NIL_) n = n->left;
        return n;
    }

    /*      x                y
           / \              / \
          a   y    ==>     x   c        rotate_left(x)
             / \          / \
            b   c        a   b          */
    void rotate_left(Node *x) {
        Node *y = x->right;
        x->right = y->left;
        if (y->left != NIL_) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == NIL_) root_ = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }
    void rotate_right(Node *x) {
        Node *y = x->left;
        x->left = y->right;
        if (y->right != NIL_) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == NIL_) root_ = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    // Sửa vi phạm "hai node Đỏ liền nhau" sau khi chèn z (Đỏ) dưới cha Đỏ
    void insert_fixup(Node *z) {
        while (z->parent->color == RED) {
            Node *g = z->parent->parent; // Ông (chắc chắn tồn tại vì cha Đỏ không thể là gốc)
            bool parent_is_left = (z->parent == g->left);
            Node *uncle = parent_is_left ? g->right : g->left;
            if (uncle->color == RED) {
                // Trường hợp 1: Chú Đỏ -> đổi màu cha, chú thành Đen, ông thành Đỏ, đi tiếp lên ông
                z->parent->color = BLACK;
                uncle->color = BLACK;
                g->color = RED;
                z = g;
            } else {
                if (parent_is_left && z == z->parent->right) {
                    // Trường hợp 2: Chú Đen, z là con "trong" (hình tam giác) -> xoay về dạng thẳng hàng
                    z = z->parent;
                    rotate_left(z);
                } else if (!parent_is_left && z == z->parent->left) {
                    z = z->parent;
                    rotate_right(z);
                }
                // Trường hợp 3: Chú Đen, z thẳng hàng với cha và ông -> đổi màu rồi xoay ở ông
                z->parent->color = BLACK;
                g->color = RED;
                if (parent_is_left) rotate_right(g);
                else rotate_left(g);
            }
        }
        root_->color = BLACK; // Tính chất 2
    }

    // Đặt cây con v vào vị trí của cây con u
    void transplant(Node *u, Node *v) {
        if (u->parent == NIL_) root_ = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    // x mang thêm "một lớp Đen" bị hụt. Đẩy lớp Đen này lên trên hoặc xử lý bằng xoay.
    void erase_fixup(Node *x) {
        while (x != root_ && x->color == BLACK) {
            bool x_is_left = (x == x->parent->left);
            Node *w = x_is_left ? x->parent->right : x->parent->left; // Anh/em của x
            if (w->color == RED) {
                // Trường hợp 1: Anh em Đỏ -> xoay để anh em mới là Đen
                w->color = BLACK;
                x->parent->color = RED;
                if (x_is_left) { rotate_left(x->parent); w = x->parent->right; }
                else { rotate_right(x->parent); w = x->parent->left; }
            }
            Node *near = x_is_left ? w->left : w->right;  // Cháu gần x
            Node *far = x_is_left ? w->right : w->left;   // Cháu xa x
            if (near->color == BLACK && far->color == BLACK) {
                // Trường hợp 2: Anh em Đen, hai cháu Đen -> tô anh em Đỏ, đẩy lớp Đen hụt lên cha
                w->color = RED;
                x = x->parent;
            } else {
                if (far->color == BLACK) {
                    // Trường hợp 3: Cháu xa Đen, cháu gần Đỏ -> xoay ở anh em để cháu xa thành Đỏ
                    near->color = BLACK;
                    w->color = RED;
                    if (x_is_left) { rotate_right(w); w = x->parent->right; }
                    else { rotate_left(w); w = x->parent->left; }
                    far = x_is_left ? w->right : w->left;
                }
                // Trường hợp 4: Cháu xa Đỏ -> xoay ở cha, đổi màu, kết thúc
                w->color = x->parent->color;
                x->parent->color = BLACK;
                far->color = BLACK;
                if (x_is_left) rotate_left(x->parent);
                else rotate_right(x->parent);
                x = root_;
            }
        }
        x->color = BLACK;
    }

    // Kiểm tra đệ quy: thứ tự BST trong khoảng (lo, hi), không có Đỏ-Đỏ, black-height bằng nhau
    bool check(const Node *n, const int *lo, const int *hi, int &black_height) const {
        if (n == NIL_) { black_height = 1; return true; } // Tính chất 3: NIL là Đen
        if ((lo && n->key <= *lo) || (hi && n->key >= *hi)) return false;
        if (n->color == RED && (n->left->color == RED || n->right->color == RED)) return false; // Tính chất 4
        int bl = 0, br = 0;
        if (!check(n->left, lo, &n->key, bl) || !check(n->right, &n->key, hi, br)) return false;
        if (bl != br) return false; // Tính chất 5
        black_height = bl + (n->color == BLACK ? 1 : 0);
        return true;
    }
    int height(const Node *n) const {
        if (n == NIL_) return 0;
        int l = height(n->left), r = height(n->right);
        return 1 + (l > r ? l : r);
    }
    void inorder(const Node *n, std::vector<int> &out) const {
        if (n == NIL_) return;
        inorder(n->left, out);
        out.push_back(n->key);
        inorder(n->right, out);
    }
    void destroy(Node *n) {
        if (n == NIL_) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    Node *NIL_;
    Node *root_;
    size_t size_ = 0;
};

int main() {
    std::cout << "=== 1. CHEN DAY TANG DAN 1..1000000 (BST thuong se cao 1000000) ===\n";
    {
        RedBlackTree t;
        for (int i = 1; i <= 1000000; ++i) t.insert(i);
        std::cout << "  So node = " << t.size() << ", chieu cao = " << t.height()
                  << " (gioi han ly thuyet 2*log2(N+1) ~ 40)\n";
        assert(t.valid() && t.height() <= 40);
    }

    std::cout << "\n=== 2. CHEN VA XOA, KIEM TRA 5 TINH CHAT SAU MOI THAO TAC ===\n";
    RedBlackTree t;
    for (int k : {10, 20, 30, 15, 25, 5, 1, 8}) t.insert(k);
    std::cout << "  Sau khi chen:";
    for (int k : t.inorder()) std::cout << ' ' << k;
    std::cout << " | hop le: " << (t.valid() ? "co" : "KHONG") << '\n';
    for (int k : {20, 10, 1}) t.erase(k);
    std::cout << "  Sau khi xoa 20, 10, 1:";
    for (int k : t.inorder()) std::cout << ' ' << k;
    std::cout << " | hop le: " << (t.valid() ? "co" : "KHONG") << '\n';
    assert(t.valid() && !t.contains(20) && t.contains(25));

    std::cout << "\n=== 3. DOI CHIEU NGAU NHIEN VOI std::set (cung la cay Do - Den) ===\n";
    RedBlackTree rb;
    std::set<int> ref;
    std::mt19937 rng(44);
    for (int op = 0; op < 50000; ++op) {
        int k = static_cast<int>(rng() % 2000);
        if (rng() % 2) assert(rb.insert(k) == ref.insert(k).second);
        else assert(rb.erase(k) == (ref.erase(k) == 1));
        assert(rb.valid()); // Kiểm tra lại 5 tính chất sau MỌI thao tác
    }
    assert(rb.valid() && rb.inorder() == std::vector<int>(ref.begin(), ref.end()));
    std::cout << "  50000 thao tac chen/xoa: khop std::set, cay luon hop le, chieu cao = " << rb.height() << '\n';
    return 0;
}
