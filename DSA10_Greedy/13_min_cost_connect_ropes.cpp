/**
 * @file 13_min_cost_connect_ropes.cpp
 * @brief Thuật toán 10.13 - Nối dây với chi phí nhỏ nhất (Connect Ropes / Optimal Merge Pattern).
 *
 * Đề bài    : Nối N sợi dây thành một; nối hai sợi dài a và b tốn a + b. Tổng chi phí nhỏ nhất?
 *             Cùng bài toán: trộn N file đã sắp xếp (trộn hai file tốn tổng kích thước) với ít thao tác đọc ghi nhất.
 * Ý tưởng   : Giống hệt cách dựng cây Huffman (bài 10.4): luôn nối HAI SỢI NGẮN NHẤT hiện có (Min-Heap).
 *             Mỗi sợi được "cộng" vào chi phí bao nhiêu lần bằng độ sâu của nó trong cây trộn
 *             -> sợi ngắn nên ở sâu, sợi dài nên ở gần gốc.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_min_cost_connect_ropes.cpp -o connect_ropes
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

long long connect_ropes(const std::vector<int> &ropes) {
    std::priority_queue<long long, std::vector<long long>, std::greater<long long>> pq(ropes.begin(), ropes.end());
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    return cost;
}

static long long brute(std::vector<long long> v) { // Thử mọi cặp để nối
    if (v.size() <= 1) return 0;
    long long best = LLONG_MAX;
    for (size_t i = 0; i < v.size(); ++i)
        for (size_t j = i + 1; j < v.size(); ++j) {
            std::vector<long long> w;
            for (size_t k = 0; k < v.size(); ++k) if (k != i && k != j) w.push_back(v[k]);
            w.push_back(v[i] + v[j]);
            best = std::min(best, v[i] + v[j] + brute(w));
        }
    return best;
}

int main() {
    std::cout << "Day [4, 3, 2, 6]: chi phi nho nhat = " << connect_ropes({4, 3, 2, 6}) << '\n';
    assert(connect_ropes({4, 3, 2, 6}) == 29 && connect_ropes({5}) == 0);
    std::mt19937 rng(413);
    for (int t = 0; t < 200; ++t) {
        std::vector<int> v(1 + rng() % 6);
        for (int &x : v) x = 1 + static_cast<int>(rng() % 20);
        assert(connect_ropes(v) == brute(std::vector<long long>(v.begin(), v.end())));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
