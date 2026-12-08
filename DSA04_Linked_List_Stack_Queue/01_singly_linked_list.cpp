/**
 * @file 01_singly_linked_list.cpp
 * @brief Thuật toán 4.1 - Danh sách liên kết đơn: thêm đầu/cuối, chèn, xóa theo giá trị, tìm kiếm.
 *
 * Đề bài    : Cài đặt lớp SinglyLinkedList quản lý bộ nhớ đúng chuẩn RAII (Rule of Five rút gọn).
 * Ý tưởng   : Giữ con trỏ head và tail để push_back O(1).
 *             Kỹ thuật "Dummy node" (nút giả đứng trước head) giúp xóa nút đầu không cần xét trường hợp riêng.
 * Độ phức tạp: push_front/push_back O(1) | tìm, chèn giữa, xóa theo giá trị O(N)
 * So sánh   : Ưu điểm so với mảng là chèn/xóa O(1) KHI ĐÃ CÓ con trỏ tới vị trí; nhược điểm là không truy cập
 *             ngẫu nhiên và kém thân thiện với cache CPU.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_singly_linked_list.cpp -o singly_linked_list
 */

#include <cassert>
#include <iostream>
#include <vector>

class SinglyLinkedList {
    struct Node {
        int val;
        Node *next;
    };

public:
    SinglyLinkedList() = default;
    ~SinglyLinkedList() { clear(); }
    SinglyLinkedList(const SinglyLinkedList &) = delete;            // Cấm copy nông (double free)
    SinglyLinkedList &operator=(const SinglyLinkedList &) = delete;

    void push_front(int v) {
        head_ = new Node{v, head_};
        if (!tail_) tail_ = head_;
        ++size_;
    }
    void push_back(int v) {
        Node *n = new Node{v, nullptr};
        if (tail_) tail_->next = n;
        else head_ = n;
        tail_ = n;
        ++size_;
    }
    // Chèn v vào vị trí index (0 = đầu danh sách)
    bool insert_at(size_t index, int v) {
        if (index > size_) return false;
        if (index == 0) { push_front(v); return true; }
        if (index == size_) { push_back(v); return true; }
        Node *prev = head_;
        for (size_t i = 0; i + 1 < index; ++i) prev = prev->next;
        prev->next = new Node{v, prev->next};
        ++size_;
        return true;
    }
    // Xóa lần xuất hiện ĐẦU TIÊN của v
    bool remove(int v) {
        Node dummy{0, head_};
        Node *prev = &dummy;
        while (prev->next && prev->next->val != v) prev = prev->next;
        if (!prev->next) return false;
        Node *victim = prev->next;
        prev->next = victim->next;
        if (victim == tail_) tail_ = (prev == &dummy) ? nullptr : prev;
        delete victim;
        head_ = dummy.next;
        --size_;
        return true;
    }
    bool contains(int v) const {
        for (Node *p = head_; p; p = p->next) if (p->val == v) return true;
        return false;
    }
    std::vector<int> to_vector() const {
        std::vector<int> out;
        for (Node *p = head_; p; p = p->next) out.push_back(p->val);
        return out;
    }
    size_t size() const { return size_; }
    void clear() {
        while (head_) {
            Node *next = head_->next;
            delete head_;
            head_ = next;
        }
        tail_ = nullptr;
        size_ = 0;
    }

private:
    Node *head_ = nullptr;
    Node *tail_ = nullptr;
    size_t size_ = 0;
};

int main() {
    SinglyLinkedList list;
    list.push_back(2);
    list.push_back(3);
    list.push_front(1);
    list.insert_at(3, 5);
    list.insert_at(3, 4);
    std::cout << "Danh sach: ";
    for (int x : list.to_vector()) std::cout << x << " -> ";
    std::cout << "NULL\n";
    assert(list.to_vector() == std::vector<int>({1, 2, 3, 4, 5}));

    assert(list.remove(1) && list.remove(5) && list.remove(3) && !list.remove(42));
    assert(list.to_vector() == std::vector<int>({2, 4}) && list.size() == 2);
    list.push_back(6); // tail_ phải được cập nhật đúng sau khi xóa nút cuối
    assert(list.to_vector() == std::vector<int>({2, 4, 6}));
    assert(list.remove(2) && list.remove(4) && list.remove(6) && list.size() == 0);
    list.push_back(7);
    assert(list.to_vector() == std::vector<int>({7}) && list.contains(7) && !list.contains(2));
    assert(!list.insert_at(5, 1));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
