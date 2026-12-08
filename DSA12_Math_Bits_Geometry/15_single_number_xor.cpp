/**
 * @file 15_single_number_xor.cpp
 * @brief Thuật toán 12.15 - Mẹo XOR: số xuất hiện lẻ lần, hai số duy nhất, số còn thiếu, và số xuất hiện 1 lần khi số khác xuất hiện 3 lần.
 *
 * Đề bài    : (a) Mọi số xuất hiện 2 lần trừ một số -> tìm nó. (b) Hai số xuất hiện 1 lần, còn lại 2 lần.
 *             (c) Mảng 0..n thiếu đúng một số. (d) Mọi số xuất hiện 3 lần trừ một số. Đều yêu cầu O(1) bộ nhớ.
 * Ý tưởng   : XOR có x ^ x = 0, x ^ 0 = x, giao hoán, kết hợp -> XOR cả mảng thì các cặp triệt tiêu.
 *             (b) t = a ^ b != 0; lấy bit thấp nhất của t (a và b khác nhau ở bit đó) để chia mảng thành hai nhóm,
 *                 mỗi nhóm chứa đúng một trong hai số -> quay về (a).
 *             (c) XOR mọi chỉ số 0..n và mọi phần tử: các số có mặt triệt tiêu, còn lại số thiếu (không lo tràn như tính tổng).
 *             (d) Đếm theo từng bit modulo 3: bit nào có tổng không chia hết cho 3 thì thuộc số cần tìm.
 * Độ phức tạp: O(N) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_single_number_xor.cpp -o single_number
 */

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

int single_number(const std::vector<int> &a) {
    int x = 0;
    for (int v : a) x ^= v;
    return x;
}

std::pair<int, int> two_single_numbers(const std::vector<int> &a) {
    unsigned t = 0;
    for (int v : a) t ^= static_cast<unsigned>(v);
    unsigned low = t & (~t + 1); // Bit khác nhau thấp nhất giữa hai số
    int x = 0, y = 0;
    for (int v : a) ((static_cast<unsigned>(v) & low) ? x : y) ^= v;
    return {std::min(x, y), std::max(x, y)};
}

int missing_number(const std::vector<int> &a) { // a chứa n số khác nhau trong 0..n
    int x = static_cast<int>(a.size());
    for (int i = 0; i < static_cast<int>(a.size()); ++i) x ^= i ^ a[i];
    return x;
}

int single_among_triples(const std::vector<int> &a) {
    std::uint32_t result = 0;
    for (int b = 0; b < 32; ++b) {
        int cnt = 0;
        for (int v : a) cnt += (static_cast<std::uint32_t>(v) >> b) & 1u;
        if (cnt % 3) result |= 1u << b;
    }
    return static_cast<int>(result); // Hoạt động cả với số âm (bù 2)
}

int main() {
    std::cout << "[4,1,2,1,2] -> " << single_number({4, 1, 2, 1, 2}) << "; [1,2,1,3,2,5] -> " << two_single_numbers({1, 2, 1, 3, 2, 5}).first
              << ", " << two_single_numbers({1, 2, 1, 3, 2, 5}).second << "; thieu trong [3,0,1] -> " << missing_number({3, 0, 1}) << '\n';
    assert(single_number({4, 1, 2, 1, 2}) == 4 && two_single_numbers({1, 2, 1, 3, 2, 5}) == std::make_pair(3, 5));
    assert(missing_number({3, 0, 1}) == 2 && single_among_triples({2, 2, 3, 2}) == 3 && single_among_triples({-2, -2, -7, -2}) == -7);

    std::mt19937 rng(615);
    for (int t = 0; t < 2000; ++t) {
        std::vector<int> base(1 + rng() % 20);
        for (size_t i = 0; i < base.size(); ++i) base[i] = static_cast<int>(i * 7919 % 100003) - 50000; // Phân biệt
        std::vector<int> v2, v3;
        for (size_t i = 1; i < base.size(); ++i) { for (int k = 0; k < 2; ++k) v2.push_back(base[i]); for (int k = 0; k < 3; ++k) v3.push_back(base[i]); }
        v2.push_back(base[0]);
        v3.push_back(base[0]);
        std::shuffle(v2.begin(), v2.end(), rng);
        std::shuffle(v3.begin(), v3.end(), rng);
        assert(single_number(v2) == base[0] && single_among_triples(v3) == base[0]);
        int n = static_cast<int>(rng() % 50);
        std::vector<int> all(n + 1);
        std::iota(all.begin(), all.end(), 0);
        int miss = static_cast<int>(rng() % (n + 1));
        all.erase(all.begin() + miss);
        std::shuffle(all.begin(), all.end(), rng);
        assert(missing_number(all) == miss);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
