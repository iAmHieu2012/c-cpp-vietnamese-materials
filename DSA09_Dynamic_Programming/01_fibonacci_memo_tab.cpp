/**
 * @file 01_fibonacci_memo_tab.cpp
 * @brief Thuật toán 9.1 - Fibonacci: đệ quy ngây thơ, Memoization (top-down), Tabulation (bottom-up), O(1) bộ nhớ.
 *
 * Đề bài    : Tính F(n) với F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2).
 * Ý tưởng   : Ví dụ nhập môn của Quy hoạch động (DP). Hai dấu hiệu nhận biết DP:
 *             1) Bài toán con GỐI NHAU (overlapping subproblems): F(n-2) được tính lại rất nhiều lần.
 *             2) Cấu trúc con tối ưu (optimal substructure): đáp án lớn ghép từ đáp án nhỏ.
 *             - Đệ quy ngây thơ: O(phi^n) ~ O(1.618^n) lần gọi.
 *             - Memoization: đệ quy + lưu kết quả đã tính -> mỗi trạng thái tính một lần.
 *             - Tabulation: điền bảng từ nhỏ tới lớn, không đệ quy.
 *             - Chỉ cần 2 giá trị trước -> bộ nhớ O(1) ("rolling array").
 * Độ phức tạp: O(n) thời gian (trừ bản ngây thơ) | O(n) hoặc O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_fibonacci_memo_tab.cpp -o fibonacci
 */

#include <cassert>
#include <iostream>
#include <vector>

long long calls = 0;

long long fib_naive(int n) {
    ++calls;
    return n < 2 ? n : fib_naive(n - 1) + fib_naive(n - 2);
}

long long fib_memo(int n, std::vector<long long> &memo) {
    if (n < 2) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
}

long long fib_tab(int n) {
    std::vector<long long> dp(n + 2, 0);
    dp[1] = 1;
    for (int i = 2; i <= n; ++i) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

long long fib_o1(int n) {
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        long long c = a + b;
        a = b;
        b = c;
    }
    return a;
}

int main() {
    long long v = fib_naive(30);
    std::cout << "F(30) = " << v << ", ban ngay tho goi ham " << calls << " lan\n";
    std::vector<long long> memo(91, -1);
    std::cout << "F(90) = " << fib_memo(90, memo) << " (memoization chi tinh 90 trang thai)\n";
    assert(v == 832040 && calls == 2692537);
    for (int n = 0; n <= 90; ++n) {
        std::vector<long long> m(n + 1, -1);
        assert(fib_memo(n, m) == fib_tab(n) && fib_tab(n) == fib_o1(n));
    }
    assert(fib_o1(90) == 2880067194370816120LL); // F(92) là số Fibonacci lớn nhất vừa long long
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
