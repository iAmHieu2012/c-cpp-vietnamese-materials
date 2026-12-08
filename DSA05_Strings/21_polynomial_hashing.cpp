/**
 * @file 21_polynomial_hashing.cpp
 * @brief Thuật toán 5.21 - Băm đa thức tiền tố (Prefix Hash): so sánh hai chuỗi con bất kỳ trong O(1).
 *
 * Đề bài    : Sau tiền xử lý O(N), trả lời nhanh "s[a..a+len) có bằng s[b..b+len) không?".
 *             Ứng dụng: chuỗi con dài nhất xuất hiện ít nhất 2 lần (Binary Search độ dài + hash), đếm palindrome...
 * Ý tưởng   : h[i] = hash của s[0..i). hash(s[l..r)) = h[r] - h[l] * B^(r-l)  (mod M).
 *             Dùng HAI modulo khác nhau (double hashing) để xác suất va chạm ~ 1/(M1*M2) ~ 10^-18.
 *             Chọn cơ số B ngẫu nhiên lúc chạy để kẻ xấu không dựng được dữ liệu gây va chạm (anti-hash test).
 * Độ phức tạp: Tiền xử lý O(N) | mỗi lần so sánh O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 21_polynomial_hashing.cpp -o polynomial_hashing
 */

#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

class StringHash {
public:
    explicit StringHash(const std::string &s) {
        static const unsigned long long B = 911382323ULL + std::mt19937(static_cast<unsigned>(
            std::chrono::steady_clock::now().time_since_epoch().count()))() % 1000000ULL;
        const size_t n = s.size();
        h1_.assign(n + 1, 0); h2_.assign(n + 1, 0); p1_.assign(n + 1, 1); p2_.assign(n + 1, 1);
        for (size_t i = 0; i < n; ++i) {
            unsigned long long c = static_cast<unsigned char>(s[i]) + 1;
            h1_[i + 1] = (h1_[i] * B + c) % M1;
            h2_[i + 1] = (h2_[i] * B + c) % M2;
            p1_[i + 1] = p1_[i] * B % M1;
            p2_[i + 1] = p2_[i] * B % M2;
        }
    }
    // Hash của s[l, l + len)
    std::pair<unsigned long long, unsigned long long> get(size_t l, size_t len) const {
        unsigned long long a = (h1_[l + len] + M1 - h1_[l] * p1_[len] % M1) % M1; // + M1 để không âm
        unsigned long long b = (h2_[l + len] + M2 - h2_[l] * p2_[len] % M2) % M2;
        return {a, b};
    }

private:
    static constexpr unsigned long long M1 = 1000000007ULL, M2 = 998244353ULL;
    std::vector<unsigned long long> h1_, h2_, p1_, p2_;
};

struct PairHash {
    size_t operator()(const std::pair<unsigned long long, unsigned long long> &p) const {
        return std::hash<unsigned long long>()(p.first * 1000003ULL ^ p.second);
    }
};

// Có chuỗi con độ dài len xuất hiện >= 2 lần không?
static bool has_repeat(const std::string &s, const StringHash &h, size_t len) {
    std::unordered_set<std::pair<unsigned long long, unsigned long long>, PairHash> seen;
    for (size_t i = 0; i + len <= s.size(); ++i)
        if (!seen.insert(h.get(i, len)).second) return true;
    return false;
}

// Binary Search độ dài (nếu có lặp độ dài L thì cũng có lặp độ dài L - 1)
size_t longest_repeat_length(const std::string &s) {
    StringHash h(s);
    size_t lo = 0, hi = s.empty() ? 0 : s.size() - 1;
    while (lo < hi) {
        size_t mid = lo + (hi - lo + 1) / 2;
        if (has_repeat(s, h, mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {
    std::string s = "abracadabra";
    StringHash h(s);
    assert(h.get(0, 4) == h.get(7, 4));  // "abra" == "abra"
    assert(h.get(0, 4) != h.get(1, 4));  // "abra" != "brac"
    std::cout << "Chuoi con lap lai dai nhat cua \"" << s << "\" dai " << longest_repeat_length(s) << '\n';
    assert(longest_repeat_length(s) == 4);

    std::mt19937 rng(121);
    for (int t = 0; t < 200; ++t) {
        std::string x(rng() % 30, 'a');
        for (char &c : x) c = static_cast<char>('a' + rng() % 2);
        StringHash hx(x);
        for (int q = 0; q < 50 && !x.empty(); ++q) {
            size_t len = 1 + rng() % x.size(), a = rng() % (x.size() - len + 1), b = rng() % (x.size() - len + 1);
            assert((hx.get(a, len) == hx.get(b, len)) == (x.compare(a, len, x, b, len) == 0));
        }
        size_t best = 0;
        for (size_t len = 1; len < x.size(); ++len)
            for (size_t i = 0; i + len <= x.size(); ++i)
                if (x.find(x.substr(i, len), i + 1) != std::string::npos) best = len;
        assert(longest_repeat_length(x) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
