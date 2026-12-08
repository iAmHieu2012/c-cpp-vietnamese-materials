/**
 * @file 02_fractional_knapsack.cpp
 * @brief Thuật toán 10.2 - Cái túi phân số (Fractional Knapsack): được lấy MỘT PHẦN vật -> tham lam theo giá trị/khối lượng.
 *
 * Đề bài    : N vật (khối lượng w, giá trị v), túi sức chứa W, được cắt vật (ví dụ bột, chất lỏng). Giá trị lớn nhất?
 * Ý tưởng   : Sắp theo MẬT ĐỘ v/w giảm dần, lấy trọn các vật quý nhất, vật cuối cùng lấy phần còn vừa.
 *             Đúng vì mỗi đơn vị sức chứa nên dành cho thứ có giá trị/đơn vị cao nhất.
 *             Cùng chiến lược này SAI với túi 0/1 (không được cắt): vật mật độ cao nhưng nặng có thể chiếm chỗ vô ích.
 *             So sánh mật độ bằng phép nhân chéo v1 * w2 > v2 * w1 để tránh sai số số thực.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_fractional_knapsack.cpp -o fractional_knapsack
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

struct Item {
    int weight, value;
};

double fractional_knapsack(std::vector<Item> items, int W) {
    std::sort(items.begin(), items.end(), [](const Item &a, const Item &b) {
        return 1LL * a.value * b.weight > 1LL * b.value * a.weight; // a.v/a.w > b.v/b.w
    });
    double total = 0;
    int left = W;
    for (const Item &it : items) {
        if (left == 0) break;
        int take = std::min(left, it.weight);
        total += static_cast<double>(it.value) * take / it.weight;
        left -= take;
    }
    return total;
}

static long long knapsack01(const std::vector<Item> &items, int W) {
    std::vector<long long> dp(W + 1, 0);
    for (auto &it : items)
        for (int c = W; c >= it.weight; --c) dp[c] = std::max(dp[c], dp[c - it.weight] + it.value);
    return dp[W];
}

int main() {
    std::vector<Item> items = {{10, 60}, {20, 100}, {30, 120}};
    double best = fractional_knapsack(items, 50);
    std::cout << "Tui phan so W = 50: " << best << " | tui 0/1: " << knapsack01(items, 50) << '\n';
    assert(std::fabs(best - 240.0) < 1e-9);  // 60 + 100 + 2/3 * 120
    assert(knapsack01(items, 50) == 220);     // Không cắt được: chọn vật 2 và 3
    assert(std::fabs(fractional_knapsack(items, 100) - 280.0) < 1e-9);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
