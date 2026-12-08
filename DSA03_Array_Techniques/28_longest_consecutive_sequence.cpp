/**
 * @file 28_longest_consecutive_sequence.cpp
 * @brief Thuật toán 3.28 - Dãy số nguyên liên tiếp dài nhất trong O(N) bằng Hash Set.
 *
 * Đề bài    : Mảng chưa sắp xếp, tìm độ dài dãy giá trị liên tiếp dài nhất (x, x+1, x+2, ...),
 *             không cần liền kề về vị trí. Yêu cầu O(N) (sắp xếp sẽ tốn O(N log N)).
 * Ý tưởng   : Bỏ tất cả vào unordered_set. Chỉ BẮT ĐẦU đếm từ x nếu x - 1 KHÔNG có trong set
 *             (x là đầu dãy), rồi đếm x+1, x+2, ... Mỗi giá trị chỉ được "đếm qua" đúng một lần.
 * Độ phức tạp: O(N) trung bình | O(N) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 28_longest_consecutive_sequence.cpp -o longest_consecutive
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <unordered_set>
#include <vector>

int longest_consecutive(const std::vector<int> &a) {
    std::unordered_set<int> s(a.begin(), a.end());
    int best = 0;
    for (int x : s) {
        if (s.count(x - 1)) continue; // Không phải đầu dãy
        int len = 1;
        while (s.count(x + len)) ++len;
        best = std::max(best, len);
    }
    return best;
}

int main() {
    std::cout << "{100, 4, 200, 1, 3, 2} -> " << longest_consecutive({100, 4, 200, 1, 3, 2}) << '\n';
    assert(longest_consecutive({100, 4, 200, 1, 3, 2}) == 4);
    assert(longest_consecutive({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) == 9);
    assert(longest_consecutive({}) == 0);

    std::mt19937 rng(68);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 30);
        for (int &x : v) x = static_cast<int>(rng() % 40) - 20;
        std::vector<int> s = v;
        std::sort(s.begin(), s.end());
        s.erase(std::unique(s.begin(), s.end()), s.end());
        int best = s.empty() ? 0 : 1, cur = 1;
        for (size_t i = 1; i < s.size(); ++i) {
            cur = (s[i] == s[i - 1] + 1) ? cur + 1 : 1;
            best = std::max(best, cur);
        }
        assert(longest_consecutive(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
