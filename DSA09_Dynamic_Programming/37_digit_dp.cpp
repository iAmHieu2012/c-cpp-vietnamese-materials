/**
 * @file 37_digit_dp.cpp
 * @brief Thuật toán 9.37 - Digit DP: đếm các số trong [L, R] có tổng chữ số bằng S, và đếm số không có chữ số 4.
 *
 * Đề bài    : L, R tới 10^18. (a) Có bao nhiêu số x trong [L, R] có tổng các chữ số đúng bằng S?
 *             (b) Có bao nhiêu số trong [1, N] KHÔNG chứa chữ số 4 (số "may mắn" kiểu châu Á)?
 * Ý tưởng   : count(R) - count(L - 1). Để đếm số trong [0, N]: xây số từng chữ số từ trái sang phải với trạng thái
 *             (vị trí, tổng hiện tại, tight). tight = các chữ số trước đã BẰNG đúng tiền tố của N,
 *             nên chữ số tiếp theo bị chặn bởi chữ số của N; khi đã nhỏ hơn thì được chọn 0..9 tự do.
 *             Chỉ memo các trạng thái tight = false (chúng lặp lại nhiều, trạng thái tight chỉ có 1 đường).
 * Độ phức tạp: O(số chữ số * S * 10)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 37_digit_dp.cpp -o digit_dp
 */

#include <cassert>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

class DigitSumCounter {
public:
    // Số lượng x trong [0, n] có tổng chữ số == s
    long long count_upto(long long n, int s) {
        if (n < 0) return 0;
        digits_ = std::to_string(n);
        target_ = s;
        memo_.assign(digits_.size(), std::vector<long long>(s + 1, -1));
        return go(0, 0, true);
    }

private:
    long long go(size_t pos, int sum, bool tight) {
        if (sum > target_) return 0;
        if (pos == digits_.size()) return sum == target_;
        if (!tight && memo_[pos][sum] != -1) return memo_[pos][sum];
        int limit = tight ? digits_[pos] - '0' : 9;
        long long res = 0;
        for (int d = 0; d <= limit; ++d) res += go(pos + 1, sum + d, tight && d == limit);
        if (!tight) memo_[pos][sum] = res;
        return res;
    }
    std::string digits_;
    int target_ = 0;
    std::vector<std::vector<long long>> memo_;
};

long long count_digit_sum(long long L, long long R, int s) {
    DigitSumCounter c;
    return c.count_upto(R, s) - c.count_upto(L - 1, s);
}

// Đếm số trong [1, n] không chứa chữ số 4 (không cần memo: đếm trực tiếp theo cơ số 9)
long long count_without_four(long long n) {
    std::string d = std::to_string(n);
    long long res = 0;
    bool tight_ok = true;
    for (size_t i = 0; i < d.size() && tight_ok; ++i) {
        int digit = d[i] - '0';
        long long free_positions = 1;
        for (size_t k = i + 1; k < d.size(); ++k) free_positions *= 9; // 9 chữ số hợp lệ mỗi vị trí
        int smaller = digit - (digit > 4 ? 1 : 0);                         // chữ số < digit và khác 4
        res += smaller * free_positions;
        if (digit == 4) tight_ok = false;
    }
    if (tight_ok) ++res; // Chính n
    return res - 1;      // Bỏ số 0
}

int main() {
    std::cout << "So trong [1, 10^18] co tong chu so = 100: " << count_digit_sum(1, 1000000000000000000LL, 100) << '\n';
    std::cout << "So trong [1, 10^9] khong co chu so 4: " << count_without_four(1000000000) << '\n';
    assert(count_digit_sum(1, 100, 10) == 9);    // 19, 28, ..., 91
    assert(count_without_four(1000000000) == 387420489); // 9^9 (các số < 10^9) - 1 + 1 (chính 10^9)
    for (long long L = 0; L <= 300; L += 37)
        for (long long R = L; R <= 2000; R += 113)
            for (int s = 0; s <= 30; s += 3) {
                long long brute = 0;
                for (long long x = L; x <= R; ++x) { int t = 0; for (long long y = x; y; y /= 10) t += y % 10; brute += t == s; }
                assert(count_digit_sum(L, R, s) == brute);
            }
    for (long long n = 1; n <= 5000; ++n) {
        long long brute = 0;
        for (long long x = 1; x <= n; ++x) brute += std::to_string(x).find('4') == std::string::npos;
        if (n % 97 == 0 || n < 100) assert(count_without_four(n) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
