/**
 * @file 19_min_stack.cpp
 * @brief Thuật toán 4.19 - Min Stack: stack hỗ trợ get_min() trong O(1).
 *
 * Đề bài    : Thiết kế stack có push, pop, top và get_min (phần tử nhỏ nhất hiện có), tất cả O(1).
 * Ý tưởng   : Mỗi phần tử lưu kèm "giá trị nhỏ nhất của stack tính tới lúc nó được push".
 *             Khi pop, min tự động quay về giá trị trước đó vì nó được lưu ở phần tử bên dưới.
 *             (Biến thể tiết kiệm: stack phụ chỉ push khi gặp giá trị <= min hiện tại.)
 * Độ phức tạp: Mọi thao tác O(1) | O(N) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 19_min_stack.cpp -o min_stack
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

class MinStack {
public:
    void push(int v) {
        int cur_min = data_.empty() ? v : std::min(v, data_.back().second);
        data_.emplace_back(v, cur_min);
    }
    void pop() { data_.pop_back(); }
    int top() const { return data_.back().first; }
    int get_min() const { return data_.back().second; }
    bool empty() const { return data_.empty(); }

private:
    std::vector<std::pair<int, int>> data_; // (giá trị, min tính tới đây)
};

int main() {
    MinStack s;
    s.push(-2);
    s.push(0);
    s.push(-3);
    std::cout << "get_min = " << s.get_min() << '\n';
    assert(s.get_min() == -3);
    s.pop();
    assert(s.top() == 0 && s.get_min() == -2);

    MinStack m;
    std::vector<int> ref;
    std::mt19937 rng(89);
    for (int t = 0; t < 5000; ++t) {
        if (ref.empty() || rng() % 3) {
            int v = static_cast<int>(rng() % 100) - 50;
            m.push(v);
            ref.push_back(v);
        } else {
            m.pop();
            ref.pop_back();
        }
        if (!ref.empty()) assert(m.get_min() == *std::min_element(ref.begin(), ref.end()) && m.top() == ref.back());
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
