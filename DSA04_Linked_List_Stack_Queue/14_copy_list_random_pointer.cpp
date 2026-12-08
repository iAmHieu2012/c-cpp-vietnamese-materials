/**
 * @file 14_copy_list_random_pointer.cpp
 * @brief Thuật toán 4.14 - Sao chép sâu danh sách có con trỏ ngẫu nhiên (Copy List with Random Pointer).
 *
 * Đề bài    : Mỗi nút có next và random (trỏ tới nút bất kỳ hoặc nullptr). Tạo bản sao SÂU hoàn toàn độc lập.
 * Ý tưởng   : - Cách 1: hash map nút gốc -> nút sao. Lượt 1 tạo nút, lượt 2 nối next/random. O(N) bộ nhớ.
 *             - Cách 2 (O(1) bộ nhớ phụ): chèn bản sao ngay sau mỗi nút gốc A -> A' -> B -> B' ...
 *               Khi đó A'->random = A->random->next. Cuối cùng tách xen kẽ thành hai danh sách.
 * Độ phức tạp: O(N) thời gian
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_copy_list_random_pointer.cpp -o copy_list_random_pointer
 */

#include <cassert>
#include <iostream>
#include <random>
#include <unordered_map>
#include <vector>

struct Node {
    int val;
    Node *next = nullptr;
    Node *random = nullptr;
};

Node *copy_with_map(Node *head) {
    std::unordered_map<Node *, Node *> clone;
    for (Node *p = head; p; p = p->next) clone[p] = new Node{p->val};
    for (Node *p = head; p; p = p->next) {
        clone[p]->next = p->next ? clone[p->next] : nullptr;
        clone[p]->random = p->random ? clone[p->random] : nullptr;
    }
    return head ? clone[head] : nullptr;
}

Node *copy_interleave(Node *head) {
    for (Node *p = head; p; p = p->next->next) p->next = new Node{p->val, p->next}; // A -> A' -> B
    for (Node *p = head; p; p = p->next->next)
        p->next->random = p->random ? p->random->next : nullptr;
    Node dummy{0}, *tail = &dummy;
    for (Node *p = head; p; p = p->next) { // Tách: khôi phục danh sách gốc, gom các bản sao
        tail = tail->next = p->next;
        p->next = p->next->next;
    }
    return dummy.next;
}

static void free_nodes(Node *h) {
    while (h) { Node *n = h->next; delete h; h = n; }
}

// Kiểm tra bản sao đúng cấu trúc và không dùng chung nút nào với bản gốc
static bool same_structure(Node *a, Node *b) {
    std::unordered_map<Node *, int> ia, ib;
    int i = 0;
    for (Node *p = a; p; p = p->next) ia[p] = i++;
    i = 0;
    for (Node *p = b; p; p = p->next) { if (ia.count(p)) return false; ib[p] = i++; }
    if (ia.size() != ib.size()) return false;
    for (Node *p = a, *q = b; p; p = p->next, q = q->next) {
        if (p->val != q->val) return false;
        int ra = p->random ? ia[p->random] : -1, rb = q->random ? ib[q->random] : -1;
        if (ra != rb) return false;
    }
    return true;
}

int main() {
    std::mt19937 rng(84);
    for (int t = 0; t < 200; ++t) {
        int n = static_cast<int>(rng() % 10);
        std::vector<Node *> nodes(n);
        for (int i = 0; i < n; ++i) nodes[i] = new Node{static_cast<int>(rng() % 100)};
        for (int i = 0; i + 1 < n; ++i) nodes[i]->next = nodes[i + 1];
        for (int i = 0; i < n; ++i) nodes[i]->random = (rng() % 4 == 0) ? nullptr : nodes[rng() % n];
        Node *head = n ? nodes[0] : nullptr;
        Node *c1 = copy_with_map(head), *c2 = copy_interleave(head);
        assert(same_structure(head, c1) && same_structure(head, c2));
        free_nodes(c1);
        free_nodes(c2);
        free_nodes(head); // Danh sách gốc phải còn nguyên vẹn sau copy_interleave
    }
    std::cout << "Sao chep sau 200 danh sach ngau nhien: dung cau truc, khong dung chung nut\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
