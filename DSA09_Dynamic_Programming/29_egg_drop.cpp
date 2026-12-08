/**
 * @file 29_egg_drop.cpp
 * @brief Thuật toán 9.29 - Bài toán thả trứng (Egg Drop): đảo ngược câu hỏi để có lời giải O(K log N).
 *
 * Đề bài    : Có K quả trứng và tòa nhà N tầng. Tồn tại tầng F (0 <= F <= N): thả từ tầng > F thì vỡ, <= F thì không.
 *             Cần ít nhất bao nhiêu lần thả (trong trường hợp xấu nhất) để chắc chắn tìm ra F?
 * Ý tưởng   : Cách trực tiếp dp[k][n] = 1 + min over x của max(dp[k-1][x-1], dp[k][n-x]) tốn O(K N^2).
 *             ĐẢO câu hỏi: f[m][k] = số tầng NHIỀU NHẤT kiểm tra được với m lần thả và k quả trứng.
 *             Thả lần đầu ở tầng x: vỡ -> còn m-1 lần, k-1 trứng cho phía dưới; không vỡ -> m-1 lần, k trứng cho phía trên.
 *             f[m][k] = f[m-1][k-1] + 1 + f[m-1][k]. Tìm m nhỏ nhất có f[m][K] >= N.
 *             Với 2 trứng và 100 tầng: 14 lần (thả ở 14, 27, 39, ...).
 * Độ phức tạp: O(K * M) với M là đáp án (<= N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 29_egg_drop.cpp -o egg_drop
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

int egg_drop(int K, int N) {
    std::vector<long long> f(K + 1, 0); // f[k] với số lần thả hiện tại m
    int m = 0;
    while (f[K] < N) {
        ++m;
        for (int k = K; k >= 1; --k) f[k] = f[k - 1] + 1 + f[k]; // Duyệt k giảm để f[k-1] còn là giá trị của m-1
    }
    return m;
}

// DP trực tiếp O(K N^2) để đối chiếu
static int egg_drop_slow(int K, int N) {
    std::vector<std::vector<int>> dp(K + 1, std::vector<int>(N + 1, 0));
    for (int n = 1; n <= N; ++n) dp[1][n] = n;
    for (int k = 2; k <= K; ++k)
        for (int n = 1; n <= N; ++n) {
            dp[k][n] = INT_MAX;
            for (int x = 1; x <= n; ++x) dp[k][n] = std::min(dp[k][n], 1 + std::max(dp[k - 1][x - 1], dp[k][n - x]));
        }
    return dp[K][N];
}

int main() {
    std::cout << "2 trung, 100 tang: " << egg_drop(2, 100) << " lan tha\n";
    assert(egg_drop(2, 100) == 14 && egg_drop(1, 10) == 10 && egg_drop(3, 14) == 4);
    for (int K = 1; K <= 4; ++K)
        for (int N = 0; N <= 60; ++N) assert(egg_drop(K, N) == egg_drop_slow(K, N));
    std::cout << "100 trung, 10^9 tang: " << egg_drop(100, 1000000000) << " lan (~log2 N khi du trung)\n";
    assert(egg_drop(100, 1000000000) == 30);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
