/**
 * @file 28_median_stream.cpp
 * @brief Thuật toán 6.28 - Trung vị của luồng dữ liệu bằng hai heap (Find Median from Data Stream).
 *
 * Đề bài    : Liên tục nhận số mới và trả lời trung vị của mọi số đã nhận.
 * Ý tưởng   : Chia các số thành hai nửa:
 *             - low : Max-Heap chứa nửa NHỎ (đỉnh = lớn nhất của nửa nhỏ)
 *             - high: Min-Heap chứa nửa LỚN (đỉnh = nhỏ nhất của nửa lớn)
 *             Giữ low.size() == high.size() hoặc low.size() == high.size() + 1.
 *             Thêm số: push vào low, chuyển đỉnh low sang high (bảo đảm mọi phần tử low <= high),
 *             nếu high nhiều hơn thì chuyển ngược lại một phần tử.
 *             Trung vị = đỉnh low (lẻ) hoặc trung bình hai đỉnh (chẵn).
 * Độ phức tạp: add O(log N) | median O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 28_median_stream.cpp -o median_stream
 */

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

class MedianFinder {
public:
    void add(int x) {
        low_.push(x);
        high_.push(low_.top());
        low_.pop();
        if (high_.size() > low_.size()) {
            low_.push(high_.top());
            high_.pop();
        }
    }
    double median() const {
        if (low_.size() > high_.size()) return low_.top();
        return (static_cast<double>(low_.top()) + high_.top()) / 2.0; // Ép kiểu trước khi cộng để không tràn int
    }

private:
    std::priority_queue<int> low_;                                       // Max-Heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> high_; // Min-Heap
};

int main() {
    MedianFinder mf;
    for (int x : {5, 15, 1, 3}) {
        mf.add(x);
        std::cout << "Them " << x << " -> trung vi " << mf.median() << '\n';
    }
    assert(mf.median() == 4.0); // {1, 3, 5, 15}

    MedianFinder m;
    std::vector<int> seen;
    std::mt19937 rng(158);
    for (int i = 0; i < 2000; ++i) {
        int v = static_cast<int>(rng() % 2001) - 1000;
        m.add(v);
        seen.push_back(v);
        std::vector<int> s = seen;
        std::sort(s.begin(), s.end());
        size_t n = s.size();
        double expected = n % 2 ? s[n / 2] : (s[n / 2 - 1] + s[n / 2]) / 2.0;
        assert(m.median() == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
