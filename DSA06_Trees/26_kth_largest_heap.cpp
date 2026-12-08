/**
 * @file 26_kth_largest_heap.cpp
 * @brief Thuật toán 6.26 - Phần tử lớn thứ K trong luồng dữ liệu (Kth Largest in a Stream) bằng Min-Heap cỡ K.
 *
 * Đề bài    : Dữ liệu đến liên tục; sau mỗi số mới, trả lời "số lớn thứ K đến giờ là bao nhiêu?".
 * Ý tưởng   : Giữ Min-Heap chỉ chứa K số LỚN NHẤT đã thấy. Đỉnh heap (nhỏ nhất trong K số đó) chính là số lớn thứ K.
 *             Số mới: push vào; nếu heap vượt K phần tử thì pop đỉnh.
 *             Nghe ngược đời nhưng đúng: tìm LỚN thứ K dùng MIN-heap, tìm NHỎ thứ K dùng MAX-heap.
 * Độ phức tạp: O(log K) mỗi số | O(K) bộ nhớ (không cần lưu cả luồng)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 26_kth_largest_heap.cpp -o kth_largest_heap
 */

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

class KthLargest {
public:
    explicit KthLargest(size_t k) : k_(k) {}
    // Trả về số lớn thứ k sau khi thêm v (giả sử đã có ít nhất k số)
    int add(int v) {
        heap_.push(v);
        if (heap_.size() > k_) heap_.pop();
        return heap_.top();
    }

private:
    size_t k_;
    std::priority_queue<int, std::vector<int>, std::greater<int>> heap_;
};

int main() {
    KthLargest kth(3);
    std::vector<int> stream = {4, 5, 8, 2, 3, 5, 10, 9, 4};
    std::cout << "Lon thu 3 sau moi so: ";
    for (int x : stream) std::cout << kth.add(x) << ' ';
    std::cout << '\n';

    std::mt19937 rng(156);
    for (int t = 0; t < 50; ++t) {
        size_t k = 1 + rng() % 10;
        KthLargest q(k);
        std::vector<int> seen;
        for (int i = 0; i < 200; ++i) {
            int v = static_cast<int>(rng() % 100);
            seen.push_back(v);
            int got = q.add(v);
            if (seen.size() >= k) {
                std::vector<int> s = seen;
                std::sort(s.rbegin(), s.rend());
                assert(got == s[k - 1]);
            }
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
