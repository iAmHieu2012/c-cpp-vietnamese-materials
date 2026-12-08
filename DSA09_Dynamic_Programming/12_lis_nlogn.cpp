/**
 * @file 12_lis_nlogn.cpp
 * @brief Thuật toán 9.12 - LIS trong O(N log N) (Patience Sorting) có truy vết, và bài "Búp bê Nga" (Russian Doll).
 *
 * Đề bài    : (a) LIS của dãy N = 10^5 phần tử. (b) Phong bì (w, h) lồng được vào nhau nếu w và h đều nhỏ hơn.
 *             Lồng được tối đa bao nhiêu phong bì?
 * Ý tưởng   : tails[k] = phần tử CUỐI NHỎ NHẤT của mọi dãy tăng dài k + 1 đã thấy. tails luôn tăng dần.
 *             Với mỗi x: thay tails[lower_bound(x)] = x (hoặc nối thêm nếu x lớn hơn tất cả).
 *             Chú ý: tails KHÔNG phải là một LIS thật; muốn truy vết phải lưu chỉ số và prev.
 *             Dãy không giảm (cho phép bằng): dùng upper_bound thay lower_bound.
 *             (b) Sắp theo w tăng, w bằng nhau thì h GIẢM dần (để không lồng hai phong bì cùng w), rồi LIS trên h.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_lis_nlogn.cpp -o lis_nlogn
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

std::vector<int> lis_sequence(const std::vector<int> &a) {
    std::vector<int> tails_idx, prev(a.size(), -1);
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        auto it = std::lower_bound(tails_idx.begin(), tails_idx.end(), a[i], [&](int idx, int x) { return a[idx] < x; });
        if (it != tails_idx.begin()) prev[i] = *(it - 1);
        if (it == tails_idx.end()) tails_idx.push_back(i);
        else *it = i;
    }
    std::vector<int> seq;
    for (int i = tails_idx.empty() ? -1 : tails_idx.back(); i != -1; i = prev[i]) seq.push_back(a[i]);
    std::reverse(seq.begin(), seq.end());
    return seq;
}

int max_envelopes(std::vector<std::pair<int, int>> env) {
    std::sort(env.begin(), env.end(), [](auto &x, auto &y) { return x.first < y.first || (x.first == y.first && x.second > y.second); });
    std::vector<int> h;
    for (auto &e : env) h.push_back(e.second);
    return static_cast<int>(lis_sequence(h).size());
}

static int lis_quadratic(const std::vector<int> &a) {
    std::vector<int> len(a.size(), 1);
    int best = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        for (size_t j = 0; j < i; ++j) if (a[j] < a[i]) len[i] = std::max(len[i], len[j] + 1);
        best = std::max(best, len[i]);
    }
    return best;
}

int main() {
    auto s = lis_sequence({10, 9, 2, 5, 3, 7, 101, 18});
    std::cout << "LIS:";
    for (int x : s) std::cout << ' ' << x;
    std::cout << " | Phong bi long nhau toi da: " << max_envelopes({{5, 4}, {6, 4}, {6, 7}, {2, 3}}) << '\n';
    assert(s.size() == 4 && max_envelopes({{5, 4}, {6, 4}, {6, 7}, {2, 3}}) == 3);

    std::mt19937 rng(312);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 60);
        for (int &x : v) x = static_cast<int>(rng() % 30);
        auto seq = lis_sequence(v);
        assert(static_cast<int>(seq.size()) == lis_quadratic(v));
        for (size_t i = 1; i < seq.size(); ++i) assert(seq[i - 1] < seq[i]);
        size_t j = 0; // seq phải là dãy con của v
        for (int x : v) if (j < seq.size() && x == seq[j]) ++j;
        assert(j == seq.size());
    }
    std::vector<int> big(100000);
    for (int &x : big) x = static_cast<int>(rng() % 1000000);
    std::cout << "LIS cua 10^5 so ngau nhien dai " << lis_sequence(big).size() << " (~2 sqrt N)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
