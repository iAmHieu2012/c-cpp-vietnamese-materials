/**
 * @file 08_exponential_search.cpp
 * @brief Thuật toán 2.8 - Exponential Search (Galloping): tìm trên mảng rất lớn hoặc "vô hạn".
 *
 * Đề bài    : Tìm target trong dãy đã sắp xếp mà KHÔNG biết trước độ dài (ví dụ luồng dữ liệu,
 *             chỉ có hàm get(i) trả về +vô cực khi i vượt cuối dãy).
 * Ý tưởng   : Nhảy bound = 1, 2, 4, 8, ... cho tới khi get(bound) >= target, rồi Binary Search
 *             trong [bound/2, bound]. Nếu target nằm ở vị trí p thì chỉ tốn O(log p) bước,
 *             nhanh hơn Binary Search O(log N) khi target ở gần đầu dãy.
 * Ứng dụng  : "Galloping mode" trong TimSort.
 * Độ phức tạp: O(log p) với p là vị trí của target
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_exponential_search.cpp -o exponential_search
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

// Giả lập dãy "không biết độ dài": chỉ truy cập qua get(i)
class Stream {
public:
    explicit Stream(std::vector<int> data) : data_(std::move(data)) {}
    int get(long long i) const {
        ++calls;
        return i < static_cast<long long>(data_.size()) ? data_[i] : INT_MAX;
    }
    mutable int calls = 0;

private:
    std::vector<int> data_;
};

long long exponential_search(const Stream &s, int target) {
    if (s.get(0) == target) return 0;
    long long bound = 1;
    while (s.get(bound) < target) bound *= 2;
    long long lo = bound / 2 + 1, hi = bound; // target (nếu có) nằm trong (bound/2, bound]
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        int v = s.get(mid);
        if (v == target) return mid;
        if (v < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int main() {
    std::vector<int> data(1000000);
    for (int i = 0; i < 1000000; ++i) data[i] = 3 * i; // 0, 3, 6, ...
    Stream s(data);

    long long pos = exponential_search(s, 30);
    std::cout << "Vi tri cua 30: " << pos << " sau " << s.calls << " lan truy cap\n";
    assert(pos == 10 && s.calls < 15); // Binary Search thường cần ~20 lần trên 10^6 phần tử

    for (int target : {0, 3, 2999997, 1500000}) {
        long long p = exponential_search(s, target);
        assert(p == target / 3);
    }
    assert(exponential_search(s, 31) == -1);
    assert(exponential_search(s, 2999998) == -1); // Lớn hơn mọi phần tử
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
