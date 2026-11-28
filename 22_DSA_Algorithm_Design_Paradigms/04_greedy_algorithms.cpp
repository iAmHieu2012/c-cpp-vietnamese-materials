/**
 * @file 04_greedy_algorithms.cpp
 * @brief Bài 4.7: Thuật toán tham lam (Activity Selection, Fractional Knapsack) và phản ví dụ bẫy Greedy trong bài toán đổi tiền.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 04_greedy_algorithms.cpp -o 04_greedy_algorithms
 */

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

// ============================================================================
// 1. ACTIVITY SELECTION (CHỌN TỐI ĐA HOẠT ĐỘNG KHÔNG GIAO NHAU - O(N log N))
// Chiến lược tham lam: Luôn chọn hoạt động KẾT THÚC SỚM NHẤT
// ============================================================================
struct Activity {
    int id, start, end;
};

void activitySelection(std::vector<Activity> acts) {
    std::sort(acts.begin(), acts.end(), [](const Activity &a, const Activity &b) {
        return a.end < b.end;
    });

    std::cout << "=== 1. ACTIVITY SELECTION (GREEDY - O(N log N)) ===\n  Cac hoat dong duoc chon: ";
    int lastEnd = -1;
    int count = 0;
    for (const auto &a : acts) {
        if (a.start >= lastEnd) {
            std::cout << "[#" << a.id << ": " << a.start << "-" << a.end << "] ";
            lastEnd = a.end;
            ++count;
        }
    }
    std::cout << "\n  -> Tong so hoat dong toi da = " << count << "\n\n";
}

// ============================================================================
// 2. FRACTIONAL KNAPSACK (CÁI TÚI PHÂN SỐ - ĐƯỢC CẮT NHỎ ĐỒ VẬT - O(N log N))
// Chiến lược tham lam: Sắp xếp giảm dần theo đơn giá (value / weight)
// ============================================================================
struct Item {
    int weight, value;
};

double fractionalKnapsack(std::vector<Item> items, int capacity) {
    std::sort(items.begin(), items.end(), [](const Item &a, const Item &b) {
        return static_cast<double>(a.value) / a.weight >
               static_cast<double>(b.value) / b.weight;
    });

    double totalValue = 0.0;
    int remCap = capacity;

    for (const auto &it : items) {
        if (remCap == 0) break;
        if (it.weight <= remCap) {
            totalValue += it.value;
            remCap -= it.weight;
        } else {
            totalValue += static_cast<double>(it.value) * remCap / it.weight;
            remCap = 0;
        }
    }
    return totalValue;
}

// ============================================================================
// 3. PHẢN VÍ DỤ: KHI NÀO GREEDY THẤT BẠI (CẦN CHUYỂN SANG QUY HOẠCH ĐỘNG DP)
// ============================================================================
int greedyCoinChangeWrong(std::vector<int> coins, int amount) {
    std::sort(coins.rbegin(), coins.rend()); // Chọn tờ lớn nhất trước
    int count = 0;
    for (int c : coins) {
        while (amount >= c) {
            amount -= c;
            ++count;
        }
    }
    return (amount == 0) ? count : -1;
}

int main() {
    std::vector<Activity> acts = {
        {1, 1, 4}, {2, 3, 5}, {3, 0, 6}, {4, 5, 7}, {5, 3, 9},
        {6, 5, 9}, {7, 6, 10}, {8, 8, 11}, {9, 8, 12}, {10, 2, 14}, {11, 12, 16}
    };
    activitySelection(acts);

    std::cout << "=== 2. FRACTIONAL KNAPSACK (GREEDY - O(N log N)) ===\n";
    std::vector<Item> items = {{10, 60}, {20, 100}, {30, 120}};
    int W = 50;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Suc chua tui W = " << W << " -> Gia tri toi da = "
              << fractionalKnapsack(items, W) << "\n\n";

    std::cout << "=== 3. CANH BAO KHI GREEDY CHO KET QUA SAI (COIN CHANGE) ===\n";
    // Với bộ mệnh giá {1, 3, 4} và amount = 6:
    // Greedy chọn 4 + 1 + 1 (3 tờ) -> SAI! Đáp án tối ưu (DP) là 3 + 3 (chỉ 2 tờ)!
    std::cout << "  Menh gia {1, 3, 4}, amount = 6:\n";
    std::cout << "    - Greedy chon: " << greedyCoinChangeWrong({1, 3, 4}, 6)
              << " to (4 + 1 + 1 -> KHONG TOI UU!)\n";
    std::cout << "    - DP toi uu  : 2 to (3 + 3)\n";

    return 0;
}
