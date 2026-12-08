/**
 * @file 07_gas_station.cpp
 * @brief Thuật toán 10.7 - Trạm xăng trên đường vòng (Gas Station): tìm điểm xuất phát đi hết một vòng.
 *
 * Đề bài    : N trạm xếp vòng tròn; trạm i có gas[i] lít, đi từ i tới i + 1 tốn cost[i] lít. Bình rỗng lúc đầu.
 *             Xuất phát từ trạm nào thì đi hết một vòng được? (Đáp án nếu có là duy nhất.)
 * Ý tưởng   : 1) Nếu tổng gas < tổng cost thì không thể.
 *             2) Ngược lại: đi từ start, cộng dồn gas - cost; nếu bình âm tại trạm i thì MỌI trạm từ start tới i
 *                đều không thể làm điểm xuất phát (tới đó với bình >= 0 vẫn hết xăng ở i) -> đặt start = i + 1.
 *             Một lượt duyệt O(N) thay vì thử mọi điểm O(N^2).
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_gas_station.cpp -o gas_station
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

int can_complete_circuit(const std::vector<int> &gas, const std::vector<int> &cost) {
    long long total = 0, tank = 0;
    int start = 0;
    for (int i = 0; i < static_cast<int>(gas.size()); ++i) {
        int diff = gas[i] - cost[i];
        total += diff;
        tank += diff;
        if (tank < 0) { start = i + 1; tank = 0; }
    }
    return total >= 0 ? start : -1;
}

int main() {
    std::cout << "Xuat phat tai tram " << can_complete_circuit({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}) << '\n';
    assert(can_complete_circuit({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}) == 3);
    assert(can_complete_circuit({2, 3, 4}, {3, 4, 3}) == -1);

    std::mt19937 rng(407);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + static_cast<int>(rng() % 8);
        std::vector<int> g(n), c(n);
        for (int i = 0; i < n; ++i) { g[i] = static_cast<int>(rng() % 6); c[i] = static_cast<int>(rng() % 6); }
        int expected = -1;
        for (int s = 0; s < n && expected == -1; ++s) {
            long long tank = 0;
            bool ok = true;
            for (int k = 0; k < n && ok; ++k) { int i = (s + k) % n; tank += g[i] - c[i]; if (tank < 0) ok = false; }
            if (ok) expected = s;
        }
        assert(can_complete_circuit(g, c) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
