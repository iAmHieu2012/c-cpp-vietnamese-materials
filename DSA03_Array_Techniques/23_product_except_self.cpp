/**
 * @file 23_product_except_self.cpp
 * @brief Thuật toán 3.23 - Tích của mọi phần tử trừ chính nó, KHÔNG dùng phép chia.
 *
 * Đề bài    : out[i] = tích mọi a[j] với j != i. Không được dùng phép chia (mảng có thể chứa số 0).
 * Ý tưởng   : out[i] = (tích các phần tử bên TRÁI i) * (tích các phần tử bên PHẢI i).
 *             Lượt 1 từ trái sang ghi tích tiền tố vào out; lượt 2 từ phải sang nhân thêm tích hậu tố
 *             bằng một biến chạy -> không cần mảng phụ.
 * Vì sao không chia? Tổng tích / a[i] sai khi a[i] = 0 (chia cho 0) và tràn số sớm hơn.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ phụ (không tính mảng kết quả)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 23_product_except_self.cpp -o product_except_self
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

std::vector<long long> product_except_self(const std::vector<int> &a) {
    const size_t n = a.size();
    std::vector<long long> out(n, 1);
    long long prefix = 1;
    for (size_t i = 0; i < n; ++i) { out[i] = prefix; prefix *= a[i]; }
    long long suffix = 1;
    for (size_t i = n; i-- > 0;) { out[i] *= suffix; suffix *= a[i]; }
    return out;
}

int main() {
    auto r = product_except_self({1, 2, 3, 4});
    std::cout << "Ket qua: ";
    for (long long x : r) std::cout << x << ' ';
    std::cout << '\n';
    assert(r == std::vector<long long>({24, 12, 8, 6}));
    assert(product_except_self({-1, 1, 0, -3, 3}) == std::vector<long long>({0, 0, 9, 0, 0}));

    std::mt19937 rng(63);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(1 + rng() % 10);
        for (int &x : v) x = static_cast<int>(rng() % 7) - 3;
        auto got = product_except_self(v);
        for (size_t i = 0; i < v.size(); ++i) {
            long long p = 1;
            for (size_t j = 0; j < v.size(); ++j) if (j != i) p *= v[j];
            assert(got[i] == p);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
