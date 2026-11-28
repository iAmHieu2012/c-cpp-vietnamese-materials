/**
 * @file 02_doubly_linked_list.cpp
 * @brief Bài 4.3: Cài đặt danh sách liên kết đôi (Doubly Linked List) với thêm/xóa đầu cuối O(1), xóa node giữa O(1), duyệt xuôi và duyệt ngược.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 02_doubly_linked_list.cpp -o 02_doubly_linked_list
 */

#include <iostream>

// =============================================================================
// DOUBLY LINKED LIST (LIÊN KẾT 2 CHIỀU prev/next - THÊM/XÓA ĐẦU, CUỐI, GIỮA O(1))
// =============================================================================
class DoublyLinkedList {
public:
    struct Node {
        int data;
        Node *prev;
        Node *next;
        explicit Node(int val) : data(val), prev(nullptr), next(nullptr) {}
    };

private:
    Node *head;
    Node *tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}
    ~DoublyLinkedList() { while (head != nullptr) pop_front(); }

    // Cấm Shallow Copy mặc định để tránh lỗi Double Free
    DoublyLinkedList(const DoublyLinkedList &) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

    bool empty() const { return size == 0; }
    int get_size() const { return size; }

    // Thêm đầu O(1)
    Node *push_front(int val) {
        Node *node = new Node(val);
        node->next = head;
        if (head != nullptr) head->prev = node;
        else                 tail = node;
        head = node;
        ++size;
        return node;
    }

    // Thêm cuối O(1)
    Node *push_back(int val) {
        Node *node = new Node(val);
        node->prev = tail;
        if (tail != nullptr) tail->next = node;
        else                 head = node;
        tail = node;
        ++size;
        return node;
    }

    // Xóa đầu O(1)
    void pop_front() {
        if (head == nullptr) return;
        Node *tmp = head;
        head = head->next;
        if (head != nullptr) head->prev = nullptr;
        else                 tail = nullptr;
        delete tmp;
        --size;
    }

    // Xóa cuối O(1) nhờ con trỏ prev của tail!
    void pop_back() {
        if (tail == nullptr) return;
        Node *tmp = tail;
        tail = tail->prev;
        if (tail != nullptr) tail->next = nullptr;
        else                 head = nullptr;
        delete tmp;
        --size;
    }

    // Tìm node đầu tiên có giá trị val: O(N)
    Node *find(int val) const {
        for (Node *curr = head; curr != nullptr; curr = curr->next) {
            if (curr->data == val) return curr;
        }
        return nullptr;
    }

    // Xóa node bất kỳ ở giữa (hoặc đầu/cuối) trong O(1) khi đã có con trỏ tới node đó!
    void erase(Node *target) {
        if (target == nullptr) return;

        if (target->prev != nullptr) target->prev->next = target->next;
        else                         head = target->next;

        if (target->next != nullptr) target->next->prev = target->prev;
        else                         tail = target->prev;

        delete target;
        --size;
    }

    void print_forward() const {
        if (empty()) {
            std::cout << "  Xuoi  (size=0): [rong]\n";
            return;
        }
        std::cout << "  Xuoi  (size=" << size << "): nullptr <- ";
        for (Node *c = head; c != nullptr; c = c->next) {
            std::cout << c->data << (c->next ? " <-> " : " -> ");
        }
        std::cout << "nullptr\n";
    }

    void print_backward() const {
        if (empty()) {
            std::cout << "  Nguoc (size=0): [rong]\n";
            return;
        }
        std::cout << "  Nguoc (size=" << size << "): nullptr <- ";
        for (Node *c = tail; c != nullptr; c = c->prev) {
            std::cout << c->data << (c->prev ? " <-> " : " -> ");
        }
        std::cout << "nullptr\n";
    }
};

int main() {
    std::cout << "=== DOUBLY LINKED LIST (prev / next) ===\n";
    DoublyLinkedList dll;

    dll.push_back(10);
    DoublyLinkedList::Node *node20 = dll.push_back(20);
    dll.push_back(30);
    dll.push_back(40);
    dll.push_front(5);

    std::cout << "[1] Sau khi push_front(5) va push_back(10, 20, 30, 40):\n";
    dll.print_forward();
    dll.print_backward();

    std::cout << "\n[2] Sau khi pop_front() (xoa 5) va pop_back() (xoa 40) trong O(1):\n";
    dll.pop_front();
    dll.pop_back();
    dll.print_forward();
    dll.print_backward();

    std::cout << "\n[3] Xoa node giua (gia tri 20) trong O(1) bang con tro node20:\n";
    dll.erase(node20);
    dll.print_forward();
    dll.print_backward();

    return 0;
}
