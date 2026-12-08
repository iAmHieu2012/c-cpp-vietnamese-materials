/**
 * @file 21_circular_queue.cpp
 * @brief Thuật toán 4.21 - Hàng đợi vòng (Circular Queue / Ring Buffer) kích thước cố định.
 *
 * Đề bài    : Cài đặt queue sức chứa K trên một mảng cố định: enqueue, dequeue, front, rear, is_full, is_empty.
 * Ý tưởng   : Hai chỉ số head (phần tử đầu) và count (số phần tử). Vị trí cuối = (head + count - 1) % K.
 *             Khi tới cuối mảng thì quay vòng về 0 nhờ phép % -> không cần dời phần tử như queue trên mảng thường.
 *             Lưu count tránh được nhập nhằng "head == tail là đầy hay rỗng?".
 * Độ phức tạp: Mọi thao tác O(1) | O(K) bộ nhớ, không cấp phát thêm sau khi khởi tạo
 * Ứng dụng  : Bộ đệm âm thanh/mạng, log vòng, hàng đợi giữa producer-consumer trong hệ nhúng.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 21_circular_queue.cpp -o circular_queue
 */

#include <cassert>
#include <deque>
#include <iostream>
#include <random>
#include <vector>

class CircularQueue {
public:
    explicit CircularQueue(size_t k) : buf_(k) {}
    bool enqueue(int v) {
        if (is_full()) return false;
        buf_[(head_ + count_) % buf_.size()] = v;
        ++count_;
        return true;
    }
    bool dequeue() {
        if (is_empty()) return false;
        head_ = (head_ + 1) % buf_.size();
        --count_;
        return true;
    }
    int front() const { return is_empty() ? -1 : buf_[head_]; }
    int rear() const { return is_empty() ? -1 : buf_[(head_ + count_ - 1) % buf_.size()]; }
    bool is_empty() const { return count_ == 0; }
    bool is_full() const { return count_ == buf_.size(); }

private:
    std::vector<int> buf_;
    size_t head_ = 0, count_ = 0;
};

int main() {
    CircularQueue q(3);
    assert(q.enqueue(1) && q.enqueue(2) && q.enqueue(3) && !q.enqueue(4));
    assert(q.rear() == 3 && q.is_full());
    assert(q.dequeue() && q.enqueue(4) && q.rear() == 4 && q.front() == 2);
    std::cout << "Sau khi quay vong: front = " << q.front() << ", rear = " << q.rear() << '\n';

    std::mt19937 rng(91);
    for (int t = 0; t < 50; ++t) {
        size_t k = 1 + rng() % 6;
        CircularQueue c(k);
        std::deque<int> ref;
        for (int op = 0; op < 300; ++op) {
            if (rng() % 2) {
                int v = static_cast<int>(rng() % 100);
                bool ok = c.enqueue(v);
                assert(ok == (ref.size() < k));
                if (ok) ref.push_back(v);
            } else {
                bool ok = c.dequeue();
                assert(ok == !ref.empty());
                if (ok) ref.pop_front();
            }
            assert(c.front() == (ref.empty() ? -1 : ref.front()));
            assert(c.rear() == (ref.empty() ? -1 : ref.back()));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
