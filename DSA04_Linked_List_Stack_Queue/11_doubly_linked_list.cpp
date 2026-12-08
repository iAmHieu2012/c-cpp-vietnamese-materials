/**
 * @file 11_doubly_linked_list.cpp
 * @brief Thuật toán 4.11 - Danh sách liên kết đôi với nút lính canh (Sentinel) vòng tròn.
 *
 * Đề bài    : Cài đặt danh sách liên kết đôi hỗ trợ thêm/xóa hai đầu O(1), xóa một nút bất kỳ O(1)
 *             khi đã có con trỏ tới nút, và duyệt hai chiều.
 * Ý tưởng   : Dùng MỘT nút lính canh: sentinel.next là phần tử đầu, sentinel.prev là phần tử cuối.
 *             Danh sách rỗng khi sentinel trỏ vào chính nó. Nhờ vậy mọi thao tác chèn/xóa chỉ là
 *             nối lại 4 con trỏ, KHÔNG có nhánh if cho trường hợp đầu/cuối/rỗng.
 *             std::list trong libstdc++ cũng dùng đúng cấu trúc này.
 * Độ phức tạp: push/pop hai đầu, erase(node) O(1) | tìm kiếm O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_doubly_linked_list.cpp -o doubly_linked_list
 */

#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <vector>

class DoublyLinkedList {
public:
    struct Node {
        int val;
        Node *prev, *next;
    };

    DoublyLinkedList() { sentinel_.prev = sentinel_.next = &sentinel_; }
    ~DoublyLinkedList() { while (!empty()) pop_front(); }
    DoublyLinkedList(const DoublyLinkedList &) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

    Node *push_front(int v) { return insert_before(sentinel_.next, v); }
    Node *push_back(int v) { return insert_before(&sentinel_, v); }
    void pop_front() { erase(sentinel_.next); }
    void pop_back() { erase(sentinel_.prev); }
    int front() const { return sentinel_.next->val; }
    int back() const { return sentinel_.prev->val; }
    bool empty() const { return sentinel_.next == &sentinel_; }
    size_t size() const { return size_; }

    // Chèn v vào TRƯỚC nút pos
    Node *insert_before(Node *pos, int v) {
        Node *n = new Node{v, pos->prev, pos};
        pos->prev->next = n;
        pos->prev = n;
        ++size_;
        return n;
    }
    void erase(Node *n) {
        n->prev->next = n->next;
        n->next->prev = n->prev;
        delete n;
        --size_;
    }
    std::vector<int> forward() const {
        std::vector<int> out;
        for (Node *p = sentinel_.next; p != &sentinel_; p = p->next) out.push_back(p->val);
        return out;
    }
    std::vector<int> backward() const {
        std::vector<int> out;
        for (Node *p = sentinel_.prev; p != &sentinel_; p = p->prev) out.push_back(p->val);
        return out;
    }

private:
    Node sentinel_{0, nullptr, nullptr};
    size_t size_ = 0;
};

int main() {
    DoublyLinkedList list;
    list.push_back(2);
    auto *three = list.push_back(3);
    list.push_front(1);
    list.insert_before(three, 99);
    std::cout << "Xuoi: ";
    for (int x : list.forward()) std::cout << x << ' ';
    std::cout << "| Nguoc: ";
    for (int x : list.backward()) std::cout << x << ' ';
    std::cout << '\n';
    assert(list.forward() == std::vector<int>({1, 2, 99, 3}));
    list.erase(three); // Xóa O(1) khi đã giữ con trỏ tới nút
    assert(list.forward() == std::vector<int>({1, 2, 99}) && list.backward() == std::vector<int>({99, 2, 1}));

    // Đối chiếu ngẫu nhiên với std::deque
    DoublyLinkedList d;
    std::deque<int> ref;
    std::mt19937 rng(81);
    for (int t = 0; t < 3000; ++t) {
        int op = static_cast<int>(rng() % 4), v = static_cast<int>(rng() % 100);
        if (op == 0) { d.push_front(v); ref.push_front(v); }
        else if (op == 1) { d.push_back(v); ref.push_back(v); }
        else if (op == 2 && !ref.empty()) { assert(d.front() == ref.front()); d.pop_front(); ref.pop_front(); }
        else if (op == 3 && !ref.empty()) { assert(d.back() == ref.back()); d.pop_back(); ref.pop_back(); }
        assert(d.size() == ref.size());
    }
    assert(d.forward() == std::vector<int>(ref.begin(), ref.end()));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
