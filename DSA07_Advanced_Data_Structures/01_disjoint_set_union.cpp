/**
 * @file 01_disjoint_set_union.cpp
 * @brief Thuật toán 7.1 - Disjoint Set Union (DSU / Union-Find) với nén đường đi và hợp theo kích thước.
 *
 * Đề bài    : Quản lý các tập rời nhau trên N phần tử: unite(a, b) gộp hai tập, same(a, b) hỏi cùng tập không,
 *             size(a) kích thước tập chứa a.
 * Ý tưởng   : Mỗi tập là một cây, đại diện là gốc. find(x) đi theo parent tới gốc.
 *             - Path Compression: trên đường đi lên, cho mọi nút trỏ thẳng về gốc.
 *             - Union by Size: gắn cây NHỎ vào dưới cây LỚN để cây không bị cao.
 *             Kết hợp hai kỹ thuật cho độ phức tạp khấu hao O(α(N)), α là hàm Ackermann ngược (<= 4 với mọi N thực tế).
 * Độ phức tạp: Gần như O(1) mỗi thao tác
 * Ứng dụng  : Kruskal (MST), đếm thành phần liên thông động, phát hiện chu trình đồ thị vô hướng.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_disjoint_set_union.cpp -o dsu
 */

#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

class DSU {
public:
    explicit DSU(int n) : parent_(n), size_(n, 1), components_(n) { std::iota(parent_.begin(), parent_.end(), 0); }

    int find(int x) {
        int root = x;
        while (parent_[root] != root) root = parent_[root];
        while (parent_[x] != root) { // Nén đường đi (bản lặp, không lo tràn stack)
            int next = parent_[x];
            parent_[x] = root;
            x = next;
        }
        return root;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        --components_;
        return true;
    }
    bool same(int a, int b) { return find(a) == find(b); }
    int size(int x) { return size_[find(x)]; }
    int components() const { return components_; }

private:
    std::vector<int> parent_, size_;
    int components_;
};

int main() {
    DSU d(6);
    d.unite(0, 1);
    d.unite(2, 3);
    d.unite(1, 3);
    std::cout << "0 va 2 cung tap? " << d.same(0, 2) << ", 0 va 4? " << d.same(0, 4)
              << ", kich thuoc tap cua 0 = " << d.size(0) << ", so tap = " << d.components() << '\n';
    assert(d.same(0, 2) && !d.same(0, 4) && d.size(0) == 4 && d.components() == 3);
    assert(!d.unite(0, 3)); // Đã cùng tập

    // Đối chiếu với cách gán nhãn ngây thơ O(N) mỗi lần hợp
    std::mt19937 rng(171);
    const int n = 200;
    DSU dsu(n);
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    for (int op = 0; op < 5000; ++op) {
        int a = static_cast<int>(rng() % n), b = static_cast<int>(rng() % n);
        if (rng() % 2) {
            bool merged = label[a] != label[b];
            assert(dsu.unite(a, b) == merged);
            int from = label[b], to = label[a];
            for (int &l : label) if (l == from) l = to;
        } else {
            assert(dsu.same(a, b) == (label[a] == label[b]));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
