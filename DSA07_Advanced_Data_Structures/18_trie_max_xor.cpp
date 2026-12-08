/**
 * @file 18_trie_max_xor.cpp
 * @brief Thuật toán 7.18 - Binary Trie: XOR lớn nhất của hai số, và XOR lớn nhất của đoạn con liên tiếp.
 *
 * Đề bài    : (a) Cho mảng số không âm, tìm max(a[i] ^ a[j]).
 *             (b) Tìm đoạn con liên tiếp có XOR các phần tử lớn nhất.
 * Ý tưởng   : Lưu mỗi số dưới dạng chuỗi 31 bit (từ bit cao xuống thấp) vào Trie nhị phân.
 *             Muốn XOR với x lớn nhất: đi từ bit cao, ưu tiên nhánh có bit NGƯỢC với bit của x
 *             (để bit đó của kết quả bằng 1); bit cao quan trọng hơn mọi bit thấp cộng lại -> tham lam đúng.
 *             (b) XOR đoạn [l, r] = pre[r + 1] ^ pre[l] (prefix XOR) -> quy về bài (a) trên mảng prefix.
 * Độ phức tạp: O(N * 31)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_trie_max_xor.cpp -o trie_max_xor
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

class BinaryTrie {
    static constexpr int BITS = 31;

public:
    BinaryTrie() : child_(1, {0, 0}) {}
    void insert(int x) {
        int node = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int bit = (x >> b) & 1;
            if (!child_[node][bit]) {
                child_[node][bit] = static_cast<int>(child_.size());
                child_.push_back({0, 0});
            }
            node = child_[node][bit];
        }
    }
    int max_xor_with(int x) const { // Trie phải khác rỗng
        int node = 0, res = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int want = ((x >> b) & 1) ^ 1;
            if (child_[node][want]) { res |= 1 << b; node = child_[node][want]; }
            else node = child_[node][want ^ 1];
        }
        return res;
    }

private:
    std::vector<std::array<int, 2>> child_; // 0 = không có con (nút 0 là gốc, không bao giờ là con)
};

int max_pair_xor(const std::vector<int> &a) {
    BinaryTrie t;
    int best = 0;
    t.insert(a[0]);
    for (size_t i = 1; i < a.size(); ++i) {
        best = std::max(best, t.max_xor_with(a[i]));
        t.insert(a[i]);
    }
    return best;
}

int max_subarray_xor(const std::vector<int> &a) {
    BinaryTrie t;
    t.insert(0); // prefix rỗng
    int pre = 0, best = 0;
    for (int x : a) {
        pre ^= x;
        best = std::max(best, t.max_xor_with(pre));
        t.insert(pre);
    }
    return best;
}

int main() {
    std::vector<int> a = {3, 10, 5, 25, 2, 8};
    std::cout << "XOR lon nhat cua hai so = " << max_pair_xor(a) << " (5 ^ 25)\n";
    assert(max_pair_xor(a) == 28);
    assert(max_subarray_xor({8, 1, 2, 12, 7, 6}) == 15);

    std::mt19937 rng(188);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(1 + rng() % 40);
        for (int &x : v) x = static_cast<int>(rng() % 1000000000);
        int e1 = 0, e2 = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            int x = 0;
            for (size_t j = i; j < v.size(); ++j) {
                if (j > i) e1 = std::max(e1, v[i] ^ v[j]);
                x ^= v[j];
                e2 = std::max(e2, x);
            }
        }
        if (v.size() >= 2) assert(max_pair_xor(v) == e1);
        assert(max_subarray_xor(v) == e2);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
