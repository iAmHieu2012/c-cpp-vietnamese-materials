/**
 * @file 17_treap.cpp
 * @brief Thuật toán 7.17 - Treap (Tree + Heap) với split/merge: tập có thứ tự, hạng, phần tử thứ K.
 *
 * Đề bài    : Cây cân bằng ngẫu nhiên hỗ trợ insert, erase, contains, kth, rank trong O(log N) kỳ vọng.
 * Ý tưởng   : Mỗi nút có KHÓA (thỏa tính chất BST) và ĐỘ ƯU TIÊN ngẫu nhiên (thỏa tính chất Max-Heap).
 *             Với độ ưu tiên ngẫu nhiên, hình dạng cây giống như BST chèn theo thứ tự ngẫu nhiên -> chiều cao O(log N).
 *             Hai thao tác nền tảng:
 *             - split(t, k): tách t thành (khóa < k) và (khóa >= k).
 *             - merge(a, b): ghép hai treap với mọi khóa của a < mọi khóa của b; nút ưu tiên cao hơn làm gốc.
 *             insert = split + merge(merge(trái, nút mới), phải). erase = split hai lần rồi bỏ đoạn giữa.
 *             Biến thể "Implicit Treap" (khóa = vị trí) cho phép cắt/ghép/đảo ngược đoạn mảng trong O(log N).
 * Độ phức tạp: Kỳ vọng O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 17_treap.cpp -o treap
 */

#include <cassert>
#include <iostream>
#include <iterator>
#include <random>
#include <set>
#include <utility>
#include <vector>

class Treap {
    struct Node {
        int key;
        unsigned prio;
        int size = 1;
        Node *left = nullptr, *right = nullptr;
    };

public:
    Treap() = default;
    ~Treap() { destroy(root_); }
    Treap(const Treap &) = delete;
    Treap &operator=(const Treap &) = delete;

    bool contains(int key) const {
        for (Node *n = root_; n; n = key < n->key ? n->left : n->right) if (n->key == key) return true;
        return false;
    }
    bool insert(int key) {
        if (contains(key)) return false;
        auto [l, r] = split(root_, key);
        root_ = merge(merge(l, new Node{key, static_cast<unsigned>(rng_())}), r);
        return true;
    }
    bool erase(int key) {
        auto [l, rest] = split(root_, key);
        auto [mid, r] = split(rest, key + 1); // mid chứa đúng khóa key (nếu có)
        bool found = mid != nullptr;
        destroy(mid);
        root_ = merge(l, r);
        return found;
    }
    int kth(int k) const { // k từ 1
        Node *n = root_;
        while (true) {
            int ls = sz(n->left);
            if (k <= ls) n = n->left;
            else if (k == ls + 1) return n->key;
            else { k -= ls + 1; n = n->right; }
        }
    }
    int rank(int key) const { // số khóa < key
        int r = 0;
        for (Node *n = root_; n;) {
            if (key <= n->key) n = n->left;
            else { r += sz(n->left) + 1; n = n->right; }
        }
        return r;
    }
    int size() const { return sz(root_); }
    int height() const { return height(root_); }

private:
    static int sz(const Node *n) { return n ? n->size : 0; }
    static void update(Node *n) { if (n) n->size = 1 + sz(n->left) + sz(n->right); }
    static std::pair<Node *, Node *> split(Node *t, int key) {
        if (!t) return {nullptr, nullptr};
        if (t->key < key) {
            auto [l, r] = split(t->right, key);
            t->right = l;
            update(t);
            return {t, r};
        }
        auto [l, r] = split(t->left, key);
        t->left = r;
        update(t);
        return {l, t};
    }
    static Node *merge(Node *a, Node *b) {
        if (!a || !b) return a ? a : b;
        if (a->prio > b->prio) {
            a->right = merge(a->right, b);
            update(a);
            return a;
        }
        b->left = merge(a, b->left);
        update(b);
        return b;
    }
    static int height(const Node *n) { return n ? 1 + std::max(height(n->left), height(n->right)) : 0; }
    static void destroy(Node *n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    Node *root_ = nullptr;
    std::mt19937 rng_{12345};
};

int main() {
    Treap t;
    for (int i = 1; i <= 100000; ++i) t.insert(i); // Chèn dãy tăng: BST thường sẽ cao 100000
    std::cout << "Chen 1..100000: chieu cao treap = " << t.height() << '\n';
    assert(t.height() < 60 && t.kth(500) == 500 && t.rank(777) == 776);

    Treap a;
    std::set<int> ref;
    std::mt19937 rng(187);
    for (int op = 0; op < 30000; ++op) {
        int k = static_cast<int>(rng() % 2000);
        switch (rng() % 4) {
            case 0: assert(a.insert(k) == ref.insert(k).second); break;
            case 1: assert(a.erase(k) == (ref.erase(k) == 1)); break;
            case 2: assert(a.rank(k) == std::distance(ref.begin(), ref.lower_bound(k))); break;
            default:
                if (!ref.empty()) {
                    int idx = static_cast<int>(rng() % ref.size());
                    assert(a.kth(idx + 1) == *std::next(ref.begin(), idx));
                }
        }
        assert(a.size() == static_cast<int>(ref.size()));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
