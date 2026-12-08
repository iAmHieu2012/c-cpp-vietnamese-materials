/**
 * @file 11_lis_quadratic.cpp
 * @brief Thuật toán 9.11 - Dãy con tăng dài nhất (LIS) O(N^2): độ dài, truy vết và ĐẾM số dãy LIS.
 *
 * Đề bài    : [10, 9, 2, 5, 3, 7, 101, 18] -> LIS dài 4 (ví dụ 2, 3, 7, 18). Dãy con không cần liên tiếp.
 *             Có bao nhiêu dãy con tăng có độ dài lớn nhất? (Number of LIS)
 * Ý tưởng   : len[i] = độ dài LIS KẾT THÚC tại i = 1 + max(len[j]) với j < i và a[j] < a[i].
 *             cnt[i] = số LIS kết thúc tại i: cộng cnt[j] của mọi j đạt được độ dài tốt nhất.
 *             prev[i] để truy vết.
 * Độ phức tạp: O(N^2) (bản O(N log N) ở bài 9.12)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_lis_quadratic.cpp -o lis_quadratic
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

struct LIS {
    int length;
    long long count;
    std::vector<int> sequence;
};

LIS lis(const std::vector<int> &a) {
    const int n = static_cast<int>(a.size());
    std::vector<int> len(n, 1), prev(n, -1);
    std::vector<long long> cnt(n, 1);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < i; ++j) {
            if (a[j] >= a[i]) continue;
            if (len[j] + 1 > len[i]) { len[i] = len[j] + 1; cnt[i] = cnt[j]; prev[i] = j; }
            else if (len[j] + 1 == len[i]) cnt[i] += cnt[j];
        }
    LIS r{0, 0, {}};
    int best_end = -1;
    for (int i = 0; i < n; ++i) {
        if (len[i] > r.length) { r.length = len[i]; r.count = cnt[i]; best_end = i; }
        else if (len[i] == r.length) r.count += cnt[i];
    }
    for (int i = best_end; i != -1; i = prev[i]) r.sequence.push_back(a[i]);
    std::reverse(r.sequence.begin(), r.sequence.end());
    return r;
}

int main() {
    auto r = lis({10, 9, 2, 5, 3, 7, 101, 18});
    std::cout << "LIS dai " << r.length << ", co " << r.count << " day, vi du:";
    for (int x : r.sequence) std::cout << ' ' << x;
    std::cout << '\n';
    assert(r.length == 4 && r.count == 4);
    assert(lis({1, 3, 5, 4, 7}).count == 2 && lis({2, 2, 2, 2}).count == 4);

    std::mt19937 rng(311);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 13);
        std::vector<int> v(n);
        for (int &x : v) x = static_cast<int>(rng() % 8);
        int best = 0;
        long long count = 0;
        for (int mask = 1; mask < (1 << n); ++mask) {
            int last = -1, k = 0;
            bool ok = true;
            for (int i = 0; i < n && ok; ++i)
                if (mask >> i & 1) { if (v[i] <= last) ok = false; last = v[i]; ++k; }
            if (!ok) continue;
            if (k > best) { best = k; count = 1; } else if (k == best) ++count;
        }
        auto res = lis(v);
        assert(res.length == best && (n == 0 || res.count == count));
        for (size_t i = 1; i < res.sequence.size(); ++i) assert(res.sequence[i - 1] < res.sequence[i]);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
