/**
 * @file 05_coin_change_ways.cpp
 * @brief Thuật toán 9.5 - Đếm số cách đổi tiền: TỔ HỢP (không phân biệt thứ tự) và CHỈNH HỢP (phân biệt thứ tự).
 *
 * Đề bài    : Mệnh giá {1, 2, 5}, tổng 5.
 *             - Tổ hợp (Coin Change II): {5}, {2,2,1}, {2,1,1,1}, {1,1,1,1,1} -> 4 cách.
 *             - Chỉnh hợp (Combination Sum IV): 1+2+2, 2+1+2, 2+2+1 tính là 3 cách khác nhau -> 9 cách.
 * Ý tưởng   : Cùng công thức dp[s] += dp[s - c], chỉ khác THỨ TỰ HAI VÒNG LẶP:
 *             - Vòng NGOÀI là đồng xu, vòng trong là tổng -> mỗi đồng xu được "xét xong" trước khi sang đồng sau
 *               -> các đồng luôn xuất hiện theo thứ tự cố định -> đếm TỔ HỢP.
 *             - Vòng NGOÀI là tổng, vòng trong là đồng xu -> đồng cuối có thể là bất kỳ -> đếm CHỈNH HỢP.
 *             Đây là bẫy kinh điển khi phỏng vấn.
 * Độ phức tạp: O(S * K)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_coin_change_ways.cpp -o coin_change_ways
 */

#include <cassert>
#include <iostream>
#include <vector>

long long count_combinations(const std::vector<int> &coins, int S) {
    std::vector<long long> dp(S + 1, 0);
    dp[0] = 1;
    for (int c : coins)            // Đồng xu ở vòng ngoài
        for (int s = c; s <= S; ++s) dp[s] += dp[s - c];
    return dp[S];
}

long long count_permutations(const std::vector<int> &coins, int S) {
    std::vector<long long> dp(S + 1, 0);
    dp[0] = 1;
    for (int s = 1; s <= S; ++s)   // Tổng ở vòng ngoài
        for (int c : coins)
            if (c <= s) dp[s] += dp[s - c];
    return dp[S];
}

int main() {
    std::cout << "{1,2,5}, tong 5: to hop = " << count_combinations({1, 2, 5}, 5)
              << ", chinh hop = " << count_permutations({1, 2, 5}, 5) << '\n';
    assert(count_combinations({1, 2, 5}, 5) == 4 && count_permutations({1, 2, 5}, 5) == 9);
    assert(count_combinations({2}, 3) == 0 && count_combinations({10}, 10) == 1);
    assert(count_permutations({1, 2, 3}, 4) == 7);
    // Số cách đổi 100 xu bằng các đồng 1, 5, 10, 25, 50 (bài toán nổi tiếng trong SICP)
    assert(count_combinations({1, 5, 10, 25, 50}, 100) == 292);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
