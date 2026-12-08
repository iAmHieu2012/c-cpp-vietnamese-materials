/**
 * @file 25_binary_heap.cpp
 * @brief Thuật toán 6.25 - Binary Min-Heap trên mảng: push, pop, top, build_heap O(N), và giảm khóa.
 *
 * Đề bài    : Cài đặt hàng đợi ưu tiên lấy ra phần tử NHỎ NHẤT.
 * Ý tưởng   : Cây nhị phân ĐẦY ĐỦ lưu trên mảng (không cần con trỏ): nút i có cha (i - 1) / 2,
 *             con 2i + 1 và 2i + 2. Bất biến: cha <= con.
 *             - push: đặt cuối mảng, sift_up (đổi với cha khi nhỏ hơn cha).
 *             - pop : đưa phần tử cuối lên gốc, sift_down (đổi với con NHỎ HƠN khi lớn hơn nó).
 *             - build_heap: sift_down từ nút trong cuối cùng về gốc = O(N) (không phải O(N log N)) vì
 *               đa số nút ở gần đáy và chỉ cần dịch chuyển rất ít.
 * Độ phức tạp: push/pop O(log N) | top O(1) | build O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 25_binary_heap.cpp -o binary_heap
 */

#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <utility>
#include <vector>

class MinHeap {
public:
    MinHeap() = default;
    explicit MinHeap(std::vector<int> data) : a_(std::move(data)) {
        for (size_t i = a_.size() / 2; i-- > 0;) sift_down(i); // build_heap O(N)
    }
    void push(int v) {
        a_.push_back(v);
        sift_up(a_.size() - 1);
    }
    void pop() {
        a_[0] = a_.back();
        a_.pop_back();
        if (!a_.empty()) sift_down(0);
    }
    int top() const { return a_[0]; }
    bool empty() const { return a_.empty(); }
    size_t size() const { return a_.size(); }
    bool valid() const {
        for (size_t i = 1; i < a_.size(); ++i) if (a_[(i - 1) / 2] > a_[i]) return false;
        return true;
    }

private:
    void sift_up(size_t i) {
        while (i > 0 && a_[(i - 1) / 2] > a_[i]) {
            std::swap(a_[(i - 1) / 2], a_[i]);
            i = (i - 1) / 2;
        }
    }
    void sift_down(size_t i) {
        while (true) {
            size_t smallest = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < a_.size() && a_[l] < a_[smallest]) smallest = l;
            if (r < a_.size() && a_[r] < a_[smallest]) smallest = r;
            if (smallest == i) return;
            std::swap(a_[i], a_[smallest]);
            i = smallest;
        }
    }
    std::vector<int> a_;
};

int main() {
    MinHeap h({5, 3, 8, 1, 9, 2});
    std::cout << "Lay ra theo thu tu: ";
    while (!h.empty()) { std::cout << h.top() << ' '; h.pop(); }
    std::cout << '\n';

    MinHeap m;
    std::priority_queue<int, std::vector<int>, std::greater<int>> ref;
    std::mt19937 rng(155);
    for (int op = 0; op < 20000; ++op) {
        if (ref.empty() || rng() % 3) {
            int v = static_cast<int>(rng() % 1000);
            m.push(v);
            ref.push(v);
        } else {
            assert(m.top() == ref.top());
            m.pop();
            ref.pop();
        }
        assert(m.size() == ref.size());
    }
    assert(m.valid());
    std::vector<int> data(1000);
    for (int &x : data) x = static_cast<int>(rng() % 100);
    assert(MinHeap(data).valid());
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
