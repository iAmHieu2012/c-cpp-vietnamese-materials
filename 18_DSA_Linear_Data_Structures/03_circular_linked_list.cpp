/**
 * @file 03_circular_linked_list.cpp
 * @brief Bài 4.3: Cài đặt danh sách liên kết vòng (Circular Linked List) chỉ giữ con trỏ tail và ứng dụng giải bài toán Josephus Problem.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 03_circular_linked_list.cpp -o 03_circular_linked_list
 */

#include <iostream>
#include <stdexcept>

// =============================================================================
// 1. CIRCULAR LINKED LIST (DANH SÁCH LIÊN KẾT VÒNG - CHỈ GIỮ CON TRỎ tail)
// =============================================================================
class CircularLinkedList {
private:
    struct Node {
        int data;
        Node *next;
        explicit Node(int val) : data(val), next(nullptr) {}
    };

    Node *tail; // Chỉ cần giữ con trỏ tail: head chính là tail->next!
    int size;

public:
    CircularLinkedList() : tail(nullptr), size(0) {}

    ~CircularLinkedList() {
        if (tail == nullptr) return;
        Node *head = tail->next;
        tail->next = nullptr; // Cắt vòng trước khi giải phóng để tránh lặp vô tận
        while (head != nullptr) {
            Node *tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    // Cấm Shallow Copy mặc định để tránh lỗi Double Free
    CircularLinkedList(const CircularLinkedList &) = delete;
    CircularLinkedList &operator=(const CircularLinkedList &) = delete;

    bool empty() const { return tail == nullptr; }
    int get_size() const { return size; }

    int front() const {
        if (tail == nullptr) throw std::out_of_range("CircularLinkedList rong!");
        return tail->next->data;
    }

    // Thêm đầu O(1) mà không cần lưu riêng con trỏ head
    void push_front(int val) {
        Node *node = new Node(val);
        if (tail == nullptr) {
            tail = node;
            tail->next = tail; // Tự trỏ vào chính mình
        } else {
            node->next = tail->next;
            tail->next = node;
        }
        ++size;
    }

    // Thêm cuối O(1): chèn sau tail cũ rồi trượt tail sang node mới
    void push_back(int val) {
        push_front(val);
        tail = tail->next;
    }

    // Xóa đầu (tail->next) trong O(1)
    void pop_front() {
        if (tail == nullptr) return;
        Node *head = tail->next;
        if (head == tail) {
            delete head;
            tail = nullptr;
        } else {
            tail->next = head->next;
            delete head;
        }
        --size;
    }

    // Xoay vòng tròn tiến lên `steps` bước (mỗi bước dịch tail -> tail->next)
    void rotate(int steps) {
        if (size <= 1 || steps <= 0) return;
        steps %= size;
        for (int i = 0; i < steps; ++i) {
            tail = tail->next;
        }
    }

    void print_rounds(int steps) const {
        if (tail == nullptr) return;
        std::cout << "  Duyet vong (" << steps << " buoc): ";
        Node *curr = tail->next; // Bắt đầu từ head
        for (int i = 0; i < steps; ++i) {
            std::cout << curr->data << " -> ";
            curr = curr->next;
        }
        std::cout << "...\n";
    }
};

// =============================================================================
// 2. ỨNG DỤNG KINH ĐIỂN: BÀI TOÁN JOSEPHUS PROBLEM
// Có N người đứng thành vòng tròn (đánh số 1..N). Bắt đầu từ người số 1,
// đếm tới người thứ K thì loại người đó khỏi vòng tròn và tiếp tục đếm
// từ người kế tiếp. Tìm người duy nhất sống sót cuối cùng.
// =============================================================================
int solve_josephus(int n, int k, bool verbose = true) {
    if (n <= 0 || k <= 0) {
        throw std::invalid_argument("n va k phai la so nguyen duong!");
    }

    CircularLinkedList circle;
    for (int i = 1; i <= n; ++i) {
        circle.push_back(i);
    }

    if (verbose) std::cout << "  Thu tu bi loai (N=" << n << ", K=" << k << "): ";

    while (circle.get_size() > 1) {
        // Người thứ 1 đang ở front (tail->next); xoay k-1 bước để đưa người thứ k lên front
        circle.rotate(k - 1);
        int eliminated = circle.front();
        circle.pop_front();
        if (verbose) {
            std::cout << eliminated << (circle.get_size() > 1 ? " -> " : "\n");
        }
    }

    return circle.front();
}

int main() {
    std::cout << "=== 1. CIRCULAR LINKED LIST (CHI GIU CON TRO tail) ===\n";
    CircularLinkedList cll;
    cll.push_back(1);
    cll.push_back(2);
    cll.push_back(3);
    cll.push_front(0);
    cll.print_rounds(8); // In 0 -> 1 -> 2 -> 3 -> 0 -> 1 -> 2 -> 3 -> ...

    cll.pop_front();     // Xóa 0 trong O(1)
    cll.print_rounds(7); // In 1 -> 2 -> 3 -> 1 -> 2 -> 3 -> 1 -> ...

    std::cout << "\n=== 2. UNG DUNG: BAI TOAN JOSEPHUS PROBLEM ===\n";
    int survivor1 = solve_josephus(7, 3);
    std::cout << "  Nguoi song sot cuoi cung (N=7, K=3): " << survivor1 << "\n\n";

    int survivor2 = solve_josephus(5, 2);
    std::cout << "  Nguoi song sot cuoi cung (N=5, K=2): " << survivor2 << "\n";

    return 0;
}
