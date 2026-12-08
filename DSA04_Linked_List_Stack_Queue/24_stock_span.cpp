/**
 * @file 24_stock_span.cpp
 * @brief Thuật toán 4.24 - Bài toán Stock Span (dạng trực tuyến) bằng Monotonic Stack.
 *
 * Đề bài    : Mỗi ngày nhận giá cổ phiếu mới; span hôm nay = số ngày liên tiếp tính ngược từ hôm nay
 *             (kể cả hôm nay) có giá <= giá hôm nay. Trả lời ngay khi nhận giá (online).
 * Ý tưởng   : Stack lưu cặp (giá, span) với giá GIẢM dần. Khi giá mới >= giá ở đỉnh, các ngày đó "bị nuốt":
 *             cộng span của chúng vào span hôm nay rồi pop. Ngày bị nuốt không bao giờ cần xét lại.
 * Độ phức tạp: O(1) khấu hao mỗi ngày
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 24_stock_span.cpp -o stock_span
 */

#include <cassert>
#include <iostream>
#include <random>
#include <stack>
#include <utility>
#include <vector>

class StockSpanner {
public:
    int next(int price) {
        int span = 1;
        while (!st_.empty() && st_.top().first <= price) {
            span += st_.top().second;
            st_.pop();
        }
        st_.emplace(price, span);
        return span;
    }

private:
    std::stack<std::pair<int, int>> st_;
};

int main() {
    StockSpanner sp;
    std::vector<int> prices = {100, 80, 60, 70, 60, 75, 85}, spans;
    for (int p : prices) spans.push_back(sp.next(p));
    std::cout << "Span: ";
    for (int s : spans) std::cout << s << ' ';
    std::cout << '\n';
    assert(spans == std::vector<int>({1, 1, 1, 2, 1, 4, 6}));

    std::mt19937 rng(94);
    for (int t = 0; t < 100; ++t) {
        StockSpanner s;
        std::vector<int> p(50);
        for (int i = 0; i < 50; ++i) {
            p[i] = static_cast<int>(rng() % 20);
            int expected = 0;
            for (int j = i; j >= 0 && p[j] <= p[i]; --j) ++expected;
            assert(s.next(p[i]) == expected);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
