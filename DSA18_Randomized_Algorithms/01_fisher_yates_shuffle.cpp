/**
 * @file 01_fisher_yates_shuffle.cpp
 * @brief Thuật toán 18.1 - Xáo trộn Fisher-Yates: mọi hoán vị có xác suất ĐÚNG BẰNG NHAU; và một cách xáo trộn SAI phổ biến.
 *
 * Đề bài    : Xáo trộn mảng N phần tử sao cho mỗi hoán vị trong N! hoán vị xuất hiện với xác suất 1/N!.
 * Ý tưởng   : Duyệt i từ N-1 về 1, đổi a[i] với a[j], j ngẫu nhiên ĐỀU trong [0, i]. Xác suất một hoán vị cụ thể là
 *             (1/N) * (1/(N-1)) * ... * (1/1) = 1/N!.
 *             Cách SAI hay gặp: đổi a[i] với a[j] với j ngẫu nhiên trong [0, N-1] cho mọi i -> có N^N kết quả như nhau,
 *             mà N^N không chia hết cho N! (với N >= 3) -> chắc chắn có hoán vị được ưu tiên hơn.
 *             Ngoài ra: dùng rand() % k cũng lệch nhẹ (modulo bias); dùng std::uniform_int_distribution.
 *             Trong thực tế: std::shuffle(begin, end, rng) cài đặt đúng thuật toán này.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 01_fisher_yates_shuffle.cpp -o fisher_yates
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

void fisher_yates(std::vector<int> &a, std::mt19937 &rng) {
    for (size_t i = a.size(); i-- > 1;) {
        std::uniform_int_distribution<size_t> pick(0, i);
        std::swap(a[i], a[pick(rng)]);
    }
}

void naive_shuffle(std::vector<int> &a, std::mt19937 &rng) { // SAI
    std::uniform_int_distribution<size_t> pick(0, a.size() - 1);
    for (size_t i = 0; i < a.size(); ++i) std::swap(a[i], a[pick(rng)]);
}

// Tần suất của các hoán vị sau 'trials' lần xáo trộn mảng {0, 1, 2}
template <typename Shuffle>
std::map<std::vector<int>, int> frequencies(Shuffle shuffle, int trials, std::mt19937 &rng) {
    std::map<std::vector<int>, int> f;
    for (int t = 0; t < trials; ++t) {
        std::vector<int> a = {0, 1, 2};
        shuffle(a, rng);
        ++f[a];
    }
    return f;
}

int main() {
    std::mt19937 rng(1801);
    const int trials = 600000; // Kỳ vọng 100000 lần cho mỗi hoán vị
    auto good = frequencies(fisher_yates, trials, rng);
    auto bad = frequencies(naive_shuffle, trials, rng);
    std::cout << "Hoan vi   Fisher-Yates   Cach sai\n";
    for (auto &[perm, cnt] : good)
        std::cout << "  " << perm[0] << perm[1] << perm[2] << "      " << cnt << "         " << bad[perm] << '\n';
    for (auto &[perm, cnt] : good) assert(std::abs(cnt - 100000) < 2000); // Lệch < 2% (khoảng 6 độ lệch chuẩn)
    // Cách sai: 27 kết quả chia cho 6 hoán vị -> tỉ lệ 4:5:5:5:4:4 (/27), lệch rõ rệt
    int mn = trials, mx = 0;
    for (auto &[perm, cnt] : bad) { mn = std::min(mn, cnt); mx = std::max(mx, cnt); }
    assert(mx - mn > 15000);
    std::cout << "Cach sai lech toi " << mx - mn << " lan giua hoan vi pho bien nhat va hiem nhat\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
