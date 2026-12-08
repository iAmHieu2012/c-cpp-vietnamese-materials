/**
 * @file 02_reservoir_sampling.cpp
 * @brief Thuật toán 18.2 - Lấy mẫu hồ chứa (Reservoir Sampling): chọn ngẫu nhiên đều K phần tử từ luồng KHÔNG BIẾT TRƯỚC độ dài.
 *
 * Đề bài    : Dữ liệu chảy qua từng phần tử (log server, dòng của file 100 GB), chỉ đọc một lần, bộ nhớ chỉ đủ cho K phần tử.
 *             Chọn K phần tử sao cho mọi tập K phần tử đều có xác suất như nhau.
 * Ý tưởng   : Giữ K phần tử đầu tiên. Với phần tử thứ i (i > K, đếm từ 1): chọn j ngẫu nhiên đều trong [1, i];
 *             nếu j <= K thì thay hồ[j] bằng phần tử i.
 *             Chứng minh quy nạp: sau khi xử lý i phần tử, mỗi phần tử nằm trong hồ với xác suất K / i.
 *             - Phần tử mới vào hồ với xác suất K / i.
 *             - Phần tử cũ (đang trong hồ với xác suất K / (i-1)) sống sót với xác suất 1 - (K/i)(1/K) = (i-1)/i.
 * Độ phức tạp: O(N) thời gian | O(K) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 02_reservoir_sampling.cpp -o reservoir_sampling
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

template <typename Stream>
std::vector<int> reservoir_sample(Stream next_item, size_t k, std::mt19937 &rng) {
    std::vector<int> pool;
    long long i = 0;
    int x;
    while (next_item(x)) {
        ++i;
        if (pool.size() < k) { pool.push_back(x); continue; }
        std::uniform_int_distribution<long long> pick(1, i);
        long long j = pick(rng);
        if (j <= static_cast<long long>(k)) pool[j - 1] = x;
    }
    return pool;
}

int main() {
    std::mt19937 rng(1802);
    const int N = 20, K = 5, trials = 200000;
    std::vector<int> hits(N, 0);
    for (int t = 0; t < trials; ++t) {
        int cur = 0;
        auto stream = [&](int &out) { if (cur >= N) return false; out = cur++; return true; }; // Luồng 0..19
        for (int v : reservoir_sample(stream, K, rng)) ++hits[v];
    }
    // Mỗi phần tử được chọn với xác suất K / N = 25% -> kỳ vọng 50000 lần
    std::cout << "So lan moi phan tu duoc chon (ky vong " << trials * K / N << "):";
    for (int h : hits) std::cout << ' ' << h;
    std::cout << '\n';
    for (int h : hits) assert(std::abs(h - trials * K / N) < 1500);

    int cur = 0; // Luồng ngắn hơn K: lấy hết
    auto short_stream = [&](int &out) { if (cur >= 3) return false; out = cur++; return true; };
    assert(reservoir_sample(short_stream, 5, rng).size() == 3);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
