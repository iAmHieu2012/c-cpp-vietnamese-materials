/**
 * @file 05_combinations.cpp
 * @brief Thuật toán 11.5 - Sinh tổ hợp chập k của n (Combinations) có cắt tỉa nhánh.
 *
 * Đề bài    : Liệt kê mọi tập k phần tử của {1, ..., n} theo thứ tự từ điển. Có C(n, k) tổ hợp.
 * Ý tưởng   : Quay lui chọn phần tử tăng dần: phần tử tiếp theo lớn hơn phần tử trước (tránh lặp lại cùng tập).
 *             Cắt tỉa: nếu số phần tử còn lại để chọn (n - i + 1) ít hơn số cần thêm (k - cur.size()) thì dừng.
 *             Cắt tỉa không đổi kết quả nhưng giảm mạnh số nút thăm khi k gần n.
 * Độ phức tạp: O(k * C(n, k))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_combinations.cpp -o combinations
 */

#include <cassert>
#include <iostream>
#include <vector>

static long long nodes = 0;

static void combine(int n, int k, int start, std::vector<int> &cur, std::vector<std::vector<int>> &out, bool prune) {
    ++nodes;
    if (static_cast<int>(cur.size()) == k) { out.push_back(cur); return; }
    int need = k - static_cast<int>(cur.size());
    int last = prune ? n - need + 1 : n; // Phần tử tiếp theo không thể lớn hơn n - need + 1
    for (int i = start; i <= last; ++i) {
        cur.push_back(i);
        combine(n, k, i + 1, cur, out, prune);
        cur.pop_back();
    }
}

std::vector<std::vector<int>> combinations(int n, int k, bool prune = true) {
    std::vector<std::vector<int>> out;
    std::vector<int> cur;
    combine(n, k, 1, cur, out, prune);
    return out;
}

static long long binom(int n, int k) {
    long long r = 1;
    for (int i = 1; i <= k; ++i) r = r * (n - k + i) / i;
    return r;
}

int main() {
    auto c = combinations(4, 2);
    std::cout << "C(4, 2):";
    for (auto &x : c) std::cout << " {" << x[0] << ',' << x[1] << '}';
    std::cout << '\n';
    assert(c.size() == 6 && c.front() == std::vector<int>({1, 2}) && c.back() == std::vector<int>({3, 4}));
    for (int n = 0; n <= 12; ++n)
        for (int k = 0; k <= n; ++k) assert(static_cast<long long>(combinations(n, k).size()) == binom(n, k));
    nodes = 0;
    combinations(20, 18, false);
    long long without = nodes;
    nodes = 0;
    combinations(20, 18, true);
    std::cout << "C(20, 18): " << without << " nut khi khong cat tia, " << nodes << " nut khi co cat tia\n";
    assert(nodes < without);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
