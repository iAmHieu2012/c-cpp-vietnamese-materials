/**
 * @file 20_queue_using_two_stacks.cpp
 * @brief Thuật toán 4.20 - Hàng đợi (FIFO) bằng hai ngăn xếp, các thao tác O(1) khấu hao.
 *
 * Đề bài    : Chỉ dùng stack, cài đặt queue với push (vào cuối), pop (lấy đầu), front, empty.
 * Ý tưởng   : in_ nhận phần tử mới. out_ chứa phần tử theo thứ tự lấy ra.
 *             Khi out_ rỗng mà cần lấy, đổ TOÀN BỘ in_ sang out_ -> thứ tự bị đảo ngược đúng một lần,
 *             biến LIFO thành FIFO.
 *             Phân tích khấu hao: mỗi phần tử chỉ được chuyển từ in_ sang out_ đúng MỘT lần trong đời,
 *             nên tổng chi phí N thao tác là O(N) -> trung bình O(1) mỗi thao tác.
 * Độ phức tạp: push O(1), pop/front O(1) khấu hao (xấu nhất một lần là O(N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_queue_using_two_stacks.cpp -o queue_using_two_stacks
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <stack>

class TwoStackQueue {
public:
    void push(int v) { in_.push(v); }
    int front() { shift(); return out_.top(); }
    void pop() { shift(); out_.pop(); }
    bool empty() const { return in_.empty() && out_.empty(); }
    size_t size() const { return in_.size() + out_.size(); }

private:
    void shift() {
        if (!out_.empty()) return; // Chỉ đổ khi out_ đã cạn, nếu không sẽ sai thứ tự
        while (!in_.empty()) { out_.push(in_.top()); in_.pop(); }
    }
    std::stack<int> in_, out_;
};

int main() {
    TwoStackQueue q;
    q.push(1);
    q.push(2);
    q.push(3);
    std::cout << "front = " << q.front() << '\n';
    assert(q.front() == 1);
    q.pop();
    q.push(4);
    assert(q.front() == 2);

    TwoStackQueue a;
    std::queue<int> ref;
    std::mt19937 rng(90);
    for (int t = 0; t < 5000; ++t) {
        if (ref.empty() || rng() % 2) {
            int v = static_cast<int>(rng() % 1000);
            a.push(v);
            ref.push(v);
        } else {
            assert(a.front() == ref.front());
            a.pop();
            ref.pop();
        }
        assert(a.size() == ref.size());
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
