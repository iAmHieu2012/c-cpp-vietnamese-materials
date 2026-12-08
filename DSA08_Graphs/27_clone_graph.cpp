/**
 * @file 27_clone_graph.cpp
 * @brief Thuật toán 8.27 - Sao chép sâu đồ thị (Clone Graph) có chu trình bằng BFS + hash map.
 *
 * Đề bài    : Mỗi nút có giá trị và danh sách con trỏ tới hàng xóm (đồ thị vô hướng, có chu trình).
 *             Tạo bản sao độc lập hoàn toàn.
 * Ý tưởng   : Hash map nút gốc -> nút sao vừa là "đã thăm" vừa để nối cạnh. BFS từ nút đầu:
 *             gặp hàng xóm chưa có bản sao thì tạo và đưa vào hàng đợi; luôn thêm bản sao của hàng xóm vào
 *             danh sách kề của bản sao nút hiện tại. Không có map thì chu trình làm sao chép vô hạn.
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 27_clone_graph.cpp -o clone_graph
 */

#include <cassert>
#include <iostream>
#include <memory>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Node {
    int val;
    std::vector<Node *> neighbors;
};

// Bản sao lưu trong 'owner' để tự giải phóng
Node *clone_graph(Node *start, std::vector<std::unique_ptr<Node>> &owner) {
    if (!start) return nullptr;
    std::unordered_map<Node *, Node *> copy;
    auto make = [&](Node *orig) {
        owner.push_back(std::make_unique<Node>(Node{orig->val, {}}));
        return copy[orig] = owner.back().get();
    };
    make(start);
    std::queue<Node *> q;
    q.push(start);
    while (!q.empty()) {
        Node *u = q.front();
        q.pop();
        for (Node *v : u->neighbors) {
            if (!copy.count(v)) { make(v); q.push(v); }
            copy[u]->neighbors.push_back(copy[v]);
        }
    }
    return copy[start];
}

// So sánh cấu trúc: duyệt song song hai đồ thị
static bool same_shape(Node *a, Node *b) {
    std::unordered_map<Node *, Node *> match;
    std::unordered_set<Node *> originals;
    std::queue<std::pair<Node *, Node *>> q;
    q.push({a, b});
    match[a] = b;
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        originals.insert(x);
        if (x == y || x->val != y->val || x->neighbors.size() != y->neighbors.size()) return false;
        for (size_t i = 0; i < x->neighbors.size(); ++i) {
            Node *nx = x->neighbors[i], *ny = y->neighbors[i];
            if (match.count(nx)) { if (match[nx] != ny) return false; }
            else { match[nx] = ny; q.push({nx, ny}); }
        }
    }
    for (auto &[orig, cp] : match) if (originals.count(cp)) return false; // Không dùng chung nút
    return true;
}

int main() {
    // Hình vuông 1-2-3-4-1
    std::vector<Node> g(4);
    for (int i = 0; i < 4; ++i) g[i].val = i + 1;
    auto link = [&](int a, int b) { g[a].neighbors.push_back(&g[b]); g[b].neighbors.push_back(&g[a]); };
    link(0, 1); link(1, 2); link(2, 3); link(3, 0);
    std::vector<std::unique_ptr<Node>> owner;
    Node *c = clone_graph(&g[0], owner);
    std::cout << "Da sao chep " << owner.size() << " nut, cau truc giong nhau: " << same_shape(&g[0], c) << '\n';
    assert(owner.size() == 4 && same_shape(&g[0], c) && c != &g[0]);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
