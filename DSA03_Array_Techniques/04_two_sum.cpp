/**
 * @file 04_two_sum.cpp
 * @brief Thuật toán 3.4 - Two Sum: Hash Map (mảng chưa sắp xếp) và Two Pointers (mảng đã sắp xếp).
 *
 * Đề bài    : Tìm hai chỉ số i != j sao cho a[i] + a[j] == target.
 * Ý tưởng   : - Mảng bất kỳ: duyệt từng x, hỏi hash map "đã gặp target - x chưa?" -> O(N) thời gian, O(N) bộ nhớ.
 *             - Mảng đã sắp xếp: hai con trỏ ở hai đầu. Tổng nhỏ quá thì tăng trái, lớn quá thì giảm phải
 *               -> O(N) thời gian, O(1) bộ nhớ.
 *             Vì sao không bỏ sót? Nếu a[l] + a[r] < target thì a[l] + a[mọi k <= r] < target,
 *             nên a[l] không thể là một nửa của đáp án -> loại a[l] an toàn.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_two_sum.cpp -o two_sum
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

std::pair<int, int> two_sum_hash(const std::vector<int> &a, int target) {
    std::unordered_map<int, int> seen; // giá trị -> chỉ số
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        auto it = seen.find(target - a[i]);
        if (it != seen.end()) return {it->second, i};
        seen[a[i]] = i; // Thêm SAU khi tra cứu để không ghép a[i] với chính nó
    }
    return {-1, -1};
}

std::pair<int, int> two_sum_sorted(const std::vector<int> &a, int target) {
    int l = 0, r = static_cast<int>(a.size()) - 1;
    while (l < r) {
        long long s = static_cast<long long>(a[l]) + a[r];
        if (s == target) return {l, r};
        if (s < target) ++l;
        else --r;
    }
    return {-1, -1};
}

static bool brute_exists(const std::vector<int> &a, int target) {
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = i + 1; j < a.size(); ++j)
            if (a[i] + a[j] == target) return true;
    return false;
}

int main() {
    std::vector<int> a = {2, 7, 11, 15};
    auto [i, j] = two_sum_hash(a, 9);
    std::cout << "Two Sum target 9: chi so " << i << " va " << j << '\n';
    assert(i == 0 && j == 1);
    assert(two_sum_hash({3, 3}, 6) == std::make_pair(0, 1));
    assert(two_sum_hash({3}, 6) == std::make_pair(-1, -1));

    std::mt19937 rng(44);
    for (int t = 0; t < 1000; ++t) {
        std::vector<int> v(rng() % 20);
        for (int &x : v) x = static_cast<int>(rng() % 30) - 10;
        int target = static_cast<int>(rng() % 40) - 15;
        bool exists = brute_exists(v, target);
        auto [p, q] = two_sum_hash(v, target);
        assert(exists == (p != -1) && (!exists || (p != q && v[p] + v[q] == target)));
        std::sort(v.begin(), v.end());
        auto [s1, s2] = two_sum_sorted(v, target);
        assert(exists == (s1 != -1) && (!exists || (s1 < s2 && v[s1] + v[s2] == target)));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
