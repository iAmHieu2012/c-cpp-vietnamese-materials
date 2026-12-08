/**
 * @file 05_alias_method.cpp
 * @brief Thuật toán 18.5 - Chọn ngẫu nhiên có TRỌNG SỐ: tìm kiếm nhị phân trên tổng tiền tố và phương pháp Alias (Vose) O(1).
 *
 * Đề bài    : Chọn chỉ số i với xác suất w[i] / Σw (ví dụ quay vòng quay may mắn, chọn quảng cáo theo giá thầu,
 *             chọn vật phẩm rơi trong game). Cần thực hiện hàng triệu lần.
 * Ý tưởng   : - Cách 1: tổng tiền tố + upper_bound trên số ngẫu nhiên trong [0, Σw). O(log N) mỗi lần.
 *             - Cách 2 (Alias, Vose 1991): chuẩn hóa p[i] = w[i] * N / Σw (trung bình bằng 1). Chia N "cột" chiều cao 1,
 *               mỗi cột gồm tối đa HAI loại: phần của chính i (prob[i]) và phần mượn từ một phần tử "thừa" alias[i].
 *               Ghép cột thiếu (p < 1) với cột thừa (p > 1) tới khi hết. Lấy mẫu: chọn cột ngẫu nhiên, tung đồng xu lệch
 *               prob[cột] để chọn cột hay alias -> O(1) mỗi lần.
 * Độ phức tạp: Cách 1 O(log N) | Alias: dựng O(N), lấy mẫu O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 05_alias_method.cpp -o alias_method
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

class PrefixSampler {
public:
    explicit PrefixSampler(const std::vector<double> &w) : pre_(w.size()) { std::partial_sum(w.begin(), w.end(), pre_.begin()); }
    size_t sample(std::mt19937_64 &rng) const {
        double r = std::uniform_real_distribution<double>(0.0, pre_.back())(rng);
        return std::min(pre_.size() - 1, static_cast<size_t>(std::upper_bound(pre_.begin(), pre_.end(), r) - pre_.begin()));
    }

private:
    std::vector<double> pre_;
};

class AliasSampler {
public:
    explicit AliasSampler(const std::vector<double> &w) : prob_(w.size()), alias_(w.size()) {
        const size_t n = w.size();
        double total = std::accumulate(w.begin(), w.end(), 0.0);
        std::vector<double> p(n);
        std::vector<size_t> small, large;
        for (size_t i = 0; i < n; ++i) {
            p[i] = w[i] * static_cast<double>(n) / total;
            (p[i] < 1.0 ? small : large).push_back(i);
        }
        while (!small.empty() && !large.empty()) {
            size_t s = small.back(), l = large.back();
            small.pop_back();
            prob_[s] = p[s];
            alias_[s] = l; // Phần còn thiếu của cột s lấy từ l
            p[l] -= 1.0 - p[s];
            if (p[l] < 1.0) { large.pop_back(); small.push_back(l); }
        }
        for (size_t i : large) prob_[i] = 1.0; // Sai số làm tròn: các cột còn lại đầy
        for (size_t i : small) prob_[i] = 1.0;
    }
    size_t sample(std::mt19937_64 &rng) const {
        size_t col = std::uniform_int_distribution<size_t>(0, prob_.size() - 1)(rng);
        return std::uniform_real_distribution<double>(0.0, 1.0)(rng) < prob_[col] ? col : alias_[col];
    }

private:
    std::vector<double> prob_;
    std::vector<size_t> alias_;
};

int main() {
    std::vector<double> w = {1, 2, 3, 4, 10}; // Tổng 20
    std::mt19937_64 rng(1805);
    PrefixSampler ps(w);
    AliasSampler as(w);
    const int trials = 2000000;
    std::vector<int> c1(w.size(), 0), c2(w.size(), 0);
    for (int t = 0; t < trials; ++t) { ++c1[ps.sample(rng)]; ++c2[as.sample(rng)]; }
    std::cout << "Ti le (ky vong / tong tien to / alias):\n";
    for (size_t i = 0; i < w.size(); ++i) {
        double expect = w[i] / 20.0, r1 = static_cast<double>(c1[i]) / trials, r2 = static_cast<double>(c2[i]) / trials;
        std::cout << "  " << i << ": " << expect << " / " << r1 << " / " << r2 << '\n';
        assert(std::fabs(r1 - expect) < 0.003 && std::fabs(r2 - expect) < 0.003);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
