/**
 * @file 22_stack_using_queue.cpp
 * @brief Thuật toán 4.22 - Ngăn xếp (LIFO) chỉ dùng MỘT hàng đợi.
 *
 * Đề bài    : Chỉ dùng các thao tác của queue (push cuối, pop đầu, front, size), cài đặt stack.
 * Ý tưởng   : Sau khi push x vào cuối queue, xoay queue size - 1 lần (lấy đầu đưa xuống cuối)
 *             -> x lên đầu queue. Khi đó đầu queue luôn là phần tử mới nhất = đỉnh stack.
 * Độ phức tạp: push O(N), pop/top O(1)
 *             (Bài đối xứng với bài 20; ở đây không có khấu hao vì mỗi lần push đều phải xoay toàn bộ.)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 22_stack_using_queue.cpp -o stack_using_queue
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <stack>

class QueueStack {
public:
    void push(int v) {
        q_.push(v);
        for (size_t i = 0; i + 1 < q_.size(); ++i) {
            q_.push(q_.front());
            q_.pop();
        }
    }
    void pop() { q_.pop(); }
    int top() const { return q_.front(); }
    bool empty() const { return q_.empty(); }

private:
    std::queue<int> q_;
};

int main() {
    QueueStack s;
    s.push(1);
    s.push(2);
    s.push(3);
    std::cout << "top = " << s.top() << '\n';
    assert(s.top() == 3);
    s.pop();
    assert(s.top() == 2);

    QueueStack a;
    std::stack<int> ref;
    std::mt19937 rng(92);
    for (int t = 0; t < 2000; ++t) {
        if (ref.empty() || rng() % 2) {
            int v = static_cast<int>(rng() % 100);
            a.push(v);
            ref.push(v);
        } else {
            assert(a.top() == ref.top());
            a.pop();
            ref.pop();
        }
        assert(a.empty() == ref.empty());
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
