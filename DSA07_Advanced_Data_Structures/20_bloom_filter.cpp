/**
 * @file 20_bloom_filter.cpp
 * @brief Thuật toán 7.20 - Bloom Filter: kiểm tra thuộc tập hợp với rất ít bộ nhớ, chấp nhận dương tính giả.
 *
 * Đề bài    : Lưu 1 triệu URL độc hại để kiểm tra nhanh "URL này có thể độc hại không?" mà chỉ dùng ~1.2 MB
 *             (một std::unordered_set<std::string> sẽ tốn hàng chục MB).
 * Ý tưởng   : Mảng m bit và k hàm băm. Thêm x: bật k bit h_1(x), ..., h_k(x).
 *             Kiểm tra x: nếu CÓ bit nào tắt -> CHẮC CHẮN không có (không bao giờ âm tính giả).
 *             Nếu mọi bit đều bật -> "CÓ THỂ có" (dương tính giả với xác suất p ~ (1 - e^(-kn/m))^k).
 *             Kích thước tối ưu: m = -n ln p / (ln 2)^2, k = (m / n) ln 2. Với p = 1%: ~9.6 bit/phần tử, k = 7.
 *             Kỹ thuật double hashing: h_i(x) = h1(x) + i * h2(x) chỉ cần 2 hàm băm thật.
 * Độ phức tạp: O(k) mỗi thao tác | không hỗ trợ xóa (Counting Bloom Filter mới xóa được)
 * Ứng dụng  : Cassandra/HBase/RocksDB bỏ qua đọc đĩa vô ích, Chrome Safe Browsing (trước đây), CDN cache.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 20_bloom_filter.cpp -o bloom_filter
 */

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class BloomFilter {
public:
    BloomFilter(size_t expected_items, double fp_rate) {
        double m = -static_cast<double>(expected_items) * std::log(fp_rate) / (std::log(2.0) * std::log(2.0));
        bits_.assign(static_cast<size_t>(std::ceil(m)), false); // vector<bool> nén 8 bit / byte
        k_ = std::max<size_t>(1, static_cast<size_t>(std::round(m / static_cast<double>(expected_items) * std::log(2.0))));
    }
    void add(const std::string &s) {
        auto [h1, h2] = hashes(s);
        for (size_t i = 0; i < k_; ++i) bits_[(h1 + i * h2) % bits_.size()] = true;
    }
    bool might_contain(const std::string &s) const {
        auto [h1, h2] = hashes(s);
        for (size_t i = 0; i < k_; ++i)
            if (!bits_[(h1 + i * h2) % bits_.size()]) return false;
        return true;
    }
    size_t bit_count() const { return bits_.size(); }
    size_t hash_count() const { return k_; }

private:
    // FNV-1a 64-bit với hai giá trị khởi đầu khác nhau
    static std::pair<uint64_t, uint64_t> hashes(const std::string &s) {
        uint64_t a = 14695981039346656037ULL, b = 1099511628211ULL ^ 0x9E3779B97F4A7C15ULL;
        for (unsigned char c : s) {
            a = (a ^ c) * 1099511628211ULL;
            b = (b ^ c) * 0x100000001B3ULL + 0x7F4A7C15ULL;
        }
        return {a, b | 1}; // h2 lẻ để các bước nhảy không lặp sớm
    }
    std::vector<bool> bits_;
    size_t k_;
};

int main() {
    const size_t n = 100000;
    BloomFilter bf(n, 0.01);
    for (size_t i = 0; i < n; ++i) bf.add("bad-site-" + std::to_string(i) + ".com");
    std::cout << "m = " << bf.bit_count() << " bit (" << bf.bit_count() / 8 / 1024 << " KB), k = " << bf.hash_count() << '\n';

    for (size_t i = 0; i < n; ++i) assert(bf.might_contain("bad-site-" + std::to_string(i) + ".com")); // Không âm tính giả

    size_t false_pos = 0;
    const size_t trials = 100000;
    for (size_t i = 0; i < trials; ++i) false_pos += bf.might_contain("good-site-" + std::to_string(i) + ".org");
    double rate = static_cast<double>(false_pos) / trials;
    std::cout << "Ti le duong tinh gia do duoc: " << rate * 100 << "% (muc tieu 1%)\n";
    assert(rate < 0.02);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
