/**
 * @file 15_stack_implementations.cpp
 * @brief Thuật toán 4.15 - Cài đặt Stack (LIFO) bằng mảng động và bằng danh sách liên kết.
 *
 * Đề bài    : Cài đặt ngăn xếp hỗ trợ push, pop, top, empty, size.
 * Ý tưởng   : - Mảng động: đỉnh stack là cuối mảng; khi đầy thì GẤP ĐÔI sức chứa -> push O(1) khấu hao
 *               (amortized). Thân thiện cache, là cách std::stack (mặc định trên std::deque) hay std::vector làm.
 *             - Danh sách liên kết: đỉnh stack là head; push/pop O(1) thật sự nhưng mỗi phần tử tốn thêm 1 con trỏ
 *               và một lần cấp phát.
 * Độ phức tạp: push/pop/top O(1)
 * Ứng dụng  : Call stack, Undo/Redo, duyệt DFS, kiểm tra ngoặc, tính biểu thức.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_stack_implementations.cpp -o stack_implementations
 */

#include <cassert>
#include <iostream>
#include <random>
#include <stack>
#include <stdexcept>

class ArrayStack {
public:
    ArrayStack() = default;
    ~ArrayStack() { delete[] data_; }
    ArrayStack(const ArrayStack &) = delete;
    ArrayStack &operator=(const ArrayStack &) = delete;

    void push(int v) {
        if (size_ == cap_) grow();
        data_[size_++] = v;
    }
    void pop() {
        if (empty()) throw std::out_of_range("pop tren stack rong");
        --size_;
    }
    int top() const {
        if (empty()) throw std::out_of_range("top tren stack rong");
        return data_[size_ - 1];
    }
    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }

private:
    void grow() {
        size_t new_cap = cap_ ? cap_ * 2 : 4;
        int *bigger = new int[new_cap];
        for (size_t i = 0; i < size_; ++i) bigger[i] = data_[i];
        delete[] data_;
        data_ = bigger;
        cap_ = new_cap;
    }
    int *data_ = nullptr;
    size_t size_ = 0, cap_ = 0;
};

class LinkedStack {
    struct Node {
        int val;
        Node *next;
    };

public:
    LinkedStack() = default;
    ~LinkedStack() { while (!empty()) pop(); }
    LinkedStack(const LinkedStack &) = delete;
    LinkedStack &operator=(const LinkedStack &) = delete;

    void push(int v) { head_ = new Node{v, head_}; ++size_; }
    void pop() {
        if (empty()) throw std::out_of_range("pop tren stack rong");
        Node *old = head_;
        head_ = head_->next;
        delete old;
        --size_;
    }
    int top() const {
        if (empty()) throw std::out_of_range("top tren stack rong");
        return head_->val;
    }
    bool empty() const { return head_ == nullptr; }
    size_t size() const { return size_; }

private:
    Node *head_ = nullptr;
    size_t size_ = 0;
};

int main() {
    ArrayStack a;
    LinkedStack l;
    std::stack<int> ref;
    std::mt19937 rng(85);
    for (int t = 0; t < 5000; ++t) {
        if (rng() % 3 != 0 || ref.empty()) {
            int v = static_cast<int>(rng() % 1000);
            a.push(v); l.push(v); ref.push(v);
        } else {
            assert(a.top() == ref.top() && l.top() == ref.top());
            a.pop(); l.pop(); ref.pop();
        }
        assert(a.size() == ref.size() && l.size() == ref.size());
    }
    while (!ref.empty()) { a.pop(); l.pop(); ref.pop(); }
    try {
        a.pop();
        assert(false);
    } catch (const std::out_of_range &e) {
        std::cout << "Bat duoc loi dung: " << e.what() << '\n';
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
