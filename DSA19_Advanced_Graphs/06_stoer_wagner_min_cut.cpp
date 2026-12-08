/**
 * @file 06_stoer_wagner_min_cut.cpp
 * @brief Thuật toán 19.6 - Stoer-Wagner: lát cắt nhỏ nhất TOÀN CỤC có trọng số, TẤT ĐỊNH, O(N^3).
 *
 * Đề bài    : Đồ thị vô hướng có trọng số cạnh không âm. Chia đỉnh thành hai nhóm khác rỗng để tổng trọng số cạnh nối
 *             hai nhóm nhỏ nhất. (Karger ở nhóm 18 giải bằng ngẫu nhiên; chạy N lần Max Flow s-t thì chậm.)
 * Ý tưởng   : Mỗi pha: xây tập A bằng cách lần lượt thêm đỉnh "gắn chặt nhất" với A (tổng trọng số cạnh tới A lớn nhất),
 *             giống Prim nhưng lấy MAX. Gọi s, t là hai đỉnh được thêm cuối cùng. Định lý: "lát cắt của pha"
 *             (t một mình so với phần còn lại) có trọng số = độ gắn của t, và là lát cắt s-t nhỏ nhất.
 *             Ghi lại giá trị này, rồi GỘP s và t thành một đỉnh. Sau N - 1 pha, đáp án là min các lát cắt của pha.
 * Độ phức tạp: O(N^3) với ma trận kề (O(N M + N^2 log N) với heap)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_stoer_wagner_min_cut.cpp -o stoer_wagner
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <vector>

long long stoer_wagner(std::vector<std::vector<long long>> w) {
    const int n = static_cast<int>(w.size());
    std::vector<bool> merged(n, false);
    long long best = LLONG_MAX;
    for (int phase = 1; phase < n; ++phase) {
        std::vector<long long> conn(n, 0);
        std::vector<bool> in_a(n, false);
        int prev = -1, last = -1;
        for (int step = 0; step < n - phase + 1; ++step) {
            int sel = -1;
            for (int v = 0; v < n; ++v)
                if (!merged[v] && !in_a[v] && (sel == -1 || conn[v] > conn[sel])) sel = v;
            in_a[sel] = true;
            prev = last;
            last = sel;
            for (int v = 0; v < n; ++v) if (!merged[v] && !in_a[v]) conn[v] += w[sel][v];
        }
        best = std::min(best, conn[last]); // Lát cắt của pha
        for (int v = 0; v < n; ++v) { w[prev][v] += w[last][v]; w[v][prev] = w[prev][v]; } // Gộp last vào prev
        merged[last] = true;
    }
    return best;
}

int main() {
    // Ví dụ trong bài báo Stoer-Wagner (1997): 8 đỉnh, lát cắt nhỏ nhất = 4
    std::vector<std::vector<long long>> g(8, std::vector<long long>(8, 0));
    auto add = [&](int a, int b, long long c) { g[a - 1][b - 1] += c; g[b - 1][a - 1] += c; };
    add(1, 2, 2); add(1, 5, 3); add(2, 3, 3); add(2, 5, 2); add(2, 6, 2); add(3, 4, 4); add(3, 7, 2);
    add(4, 7, 2); add(4, 8, 2); add(5, 6, 3); add(6, 7, 1); add(7, 8, 3);
    long long c = stoer_wagner(g);
    std::cout << "Lat cat nho nhat (vi du cua bai bao goc) = " << c << '\n';
    assert(c == 4);

    std::mt19937 rng(1906);
    for (int t = 0; t < 400; ++t) {
        int n = 2 + static_cast<int>(rng() % 8);
        std::vector<std::vector<long long>> w(n, std::vector<long long>(n, 0));
        for (int a = 0; a < n; ++a)
            for (int b = a + 1; b < n; ++b) if (rng() % 2) w[a][b] = w[b][a] = static_cast<long long>(rng() % 10);
        long long brute = LLONG_MAX;
        for (int mask = 1; mask < (1 << n) - 1; ++mask) {
            long long cut = 0;
            for (int a = 0; a < n; ++a) for (int b = a + 1; b < n; ++b) if (((mask >> a) & 1) != ((mask >> b) & 1)) cut += w[a][b];
            brute = std::min(brute, cut);
        }
        assert(stoer_wagner(w) == brute);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
