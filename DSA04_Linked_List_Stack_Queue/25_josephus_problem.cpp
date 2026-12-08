/**
 * @file 25_josephus_problem.cpp
 * @brief Thuật toán 4.25 - Bài toán Josephus: mô phỏng bằng hàng đợi và công thức truy hồi O(N).
 *
 * Đề bài    : N người đứng thành vòng tròn (đánh số 0..N-1), đếm từ người 0, cứ người thứ K bị loại.
 *             Ai là người sống sót cuối cùng? In cả thứ tự bị loại.
 * Ý tưởng   : - Mô phỏng: queue; đưa K - 1 người từ đầu xuống cuối, người tiếp theo ở đầu bị loại. O(N * K).
 *             - Công thức: J(1) = 0, J(n) = (J(n - 1) + K) % n.
 *               Sau khi loại người đầu tiên (vị trí K - 1), bài toán còn n - 1 người nhưng bắt đầu đếm từ
 *               vị trí K -> đánh số lại bằng cách dịch K vị trí. O(N).
 * Độ phức tạp: Mô phỏng O(N * K), công thức O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 25_josephus_problem.cpp -o josephus_problem
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

int josephus_simulate(int n, int k, std::vector<int> *order = nullptr) {
    std::queue<int> q;
    for (int i = 0; i < n; ++i) q.push(i);
    while (q.size() > 1) {
        for (int i = 0; i < k - 1; ++i) { q.push(q.front()); q.pop(); }
        if (order) order->push_back(q.front());
        q.pop();
    }
    return q.front();
}

int josephus_formula(int n, int k) {
    int pos = 0; // J(1) = 0
    for (int m = 2; m <= n; ++m) pos = (pos + k) % m;
    return pos;
}

int main() {
    std::vector<int> order;
    int survivor = josephus_simulate(7, 3, &order);
    std::cout << "N = 7, K = 3. Thu tu bi loai: ";
    for (int x : order) std::cout << x << ' ';
    std::cout << "| Song sot: " << survivor << '\n';
    assert(order == std::vector<int>({2, 5, 1, 6, 4, 0}) && survivor == 3);

    for (int n = 1; n <= 60; ++n)
        for (int k = 1; k <= 12; ++k) assert(josephus_simulate(n, k) == josephus_formula(n, k));
    // Công thức xử lý N lớn tức thì
    std::cout << "N = 10^6, K = 2: nguoi song sot = " << josephus_formula(1000000, 2) << '\n';
    assert(josephus_formula(1000000, 2) == 951424); // 2 * (10^6 - 2^19) (đánh số từ 0)
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
