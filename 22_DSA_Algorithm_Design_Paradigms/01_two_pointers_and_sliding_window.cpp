/**
 * @file 01_two_pointers_and_sliding_window.cpp
 * @brief Bài 4.7: Kỹ thuật hai con trỏ (Container With Most Water) và cửa sổ trượt (đoạn con tổng >= target, chuỗi con không lặp ký tự).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 01_two_pointers_and_sliding_window.cpp -o 01_two_pointers_and_sliding_window
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// 1. TWO POINTERS NGƯỢC CHIỀU: CONTAINER WITH MOST WATER - O(N) TIME, O(1) SPACE
// ============================================================================
int maxWaterContainer(const std::vector<int> &heights) {
    int left = 0;
    int right = static_cast<int>(heights.size()) - 1;
    int bestArea = 0;

    while (left < right) {
        int h = std::min(heights[left], heights[right]);
        bestArea = std::max(bestArea, h * (right - left));
        // Luôn dịch con trỏ ở cột thấp hơn để có cơ hội gặp cột cao hơn
        if (heights[left] < heights[right]) ++left;
        else --right;
    }
    return bestArea;
}

// ============================================================================
// 2. VARIABLE-SIZE SLIDING WINDOW: ĐOẠN CON NGẮN NHẤT CÓ TỔNG >= TARGET - O(N)
// ============================================================================
int minSubarrayLenAtLeastTarget(int target, const std::vector<int> &nums) {
    int n = static_cast<int>(nums.size());
    int left = 0;
    long long windowSum = 0;
    int minLen = n + 1;

    for (int right = 0; right < n; ++right) {
        windowSum += nums[right]; // 1. Mở rộng biên phải
        while (windowSum >= target) { // 2. Co biên trái tối đa khi đã thỏa mãn
            minLen = std::min(minLen, right - left + 1);
            windowSum -= nums[left++];
        }
    }
    return (minLen > n) ? 0 : minLen;
}

// ============================================================================
// 3. SLIDING WINDOW TRÊN CHUỖI: CHUỖI CON DÀI NHẤT KHÔNG LẶP KÝ TỰ - O(N)
// ============================================================================
int longestUniqueSubstring(const std::string &s) {
    int lastSeen[256];
    std::fill(std::begin(lastSeen), std::end(lastSeen), -1);

    int left = 0;
    int bestLen = 0;
    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        unsigned char c = static_cast<unsigned char>(s[right]);
        if (lastSeen[c] >= left) {
            left = lastSeen[c] + 1; // Nhảy thẳng qua vị trí ký tự trùng cũ
        }
        lastSeen[c] = right;
        bestLen = std::max(bestLen, right - left + 1);
    }
    return bestLen;
}

int main() {
    std::cout << "=== 1. TWO POINTERS: CONTAINER WITH MOST WATER (O(N)) ===\n";
    std::vector<int> heights = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    std::cout << "  Dien tich chua nuoc lon nhat = " << maxWaterContainer(heights)
              << " (ky vong: 49)\n\n";

    std::cout << "=== 2. SLIDING WINDOW: DOAN CON NGAN NHAT CO TONG >= 7 (O(N)) ===\n";
    std::vector<int> nums = {2, 3, 1, 2, 4, 3};
    std::cout << "  Do dai ngan nhat = " << minSubarrayLenAtLeastTarget(7, nums)
              << " ({4, 3})\n\n";

    std::cout << "=== 3. SLIDING WINDOW: CHUOI CON DAI NHAT KHONG LAP KY TU (O(N)) ===\n";
    std::string text = "abcabcbb";
    std::cout << "  Chuoi \"" << text << "\" -> Do dai lon nhat = "
              << longestUniqueSubstring(text) << " (\"abc\")\n";

    return 0;
}
