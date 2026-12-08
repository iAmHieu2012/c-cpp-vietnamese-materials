/**
 * @file 16_boyer_moore_majority.cpp
 * @brief Thuật toán 3.16 - Bỏ phiếu Boyer-Moore (Majority Vote): phần tử chiếm quá nửa với bộ nhớ O(1).
 *
 * Đề bài    : (a) Tìm phần tử xuất hiện NHIỀU HƠN N/2 lần (nếu có).
 *             (b) Mở rộng: mọi phần tử xuất hiện nhiều hơn N/3 lần (tối đa 2 phần tử).
 * Ý tưởng   : Giữ một ứng viên và bộ đếm. Gặp phần tử giống ứng viên thì +1, khác thì -1 (hai phần tử
 *             khác nhau "triệt tiêu" nhau). Bộ đếm về 0 thì chọn ứng viên mới.
 *             Phần tử quá bán không thể bị triệt tiêu hết nên sẽ còn lại cuối cùng.
 *             BẮT BUỘC đếm lại lần 2 để xác nhận nếu đề không bảo đảm có phần tử quá bán.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ (so với O(N) khi dùng hash map)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 16_boyer_moore_majority.cpp -o boyer_moore_majority
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <random>
#include <vector>

std::optional<int> majority_element(const std::vector<int> &a) {
    int candidate = 0, count = 0;
    for (int x : a) {
        if (count == 0) candidate = x;
        count += (x == candidate) ? 1 : -1;
    }
    // Lượt 2: xác nhận
    if (std::count(a.begin(), a.end(), candidate) * 2 > static_cast<long>(a.size())) return candidate;
    return std::nullopt;
}

std::vector<int> majority_n3(const std::vector<int> &a) {
    int c1 = 0, c2 = 1, n1 = 0, n2 = 0; // c1 != c2 ban đầu
    for (int x : a) {
        if (x == c1) ++n1;
        else if (x == c2) ++n2;
        else if (n1 == 0) { c1 = x; n1 = 1; }
        else if (n2 == 0) { c2 = x; n2 = 1; }
        else { --n1; --n2; } // Ba phần tử khác nhau triệt tiêu nhau
    }
    std::vector<int> res;
    for (int c : {c1, c2})
        if (std::count(a.begin(), a.end(), c) * 3 > static_cast<long>(a.size())) res.push_back(c);
    std::sort(res.begin(), res.end());
    res.erase(std::unique(res.begin(), res.end()), res.end());
    return res;
}

int main() {
    auto m = majority_element({2, 2, 1, 1, 1, 2, 2});
    std::cout << "Phan tu qua ban: " << *m << '\n';
    assert(m == 2);
    assert(!majority_element({1, 2, 3}).has_value());
    assert(majority_n3({3, 2, 3}) == std::vector<int>({3}));
    assert(majority_n3({1, 2}) == std::vector<int>({1, 2}));

    std::mt19937 rng(56);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(1 + rng() % 20);
        for (int &x : v) x = static_cast<int>(rng() % 3);
        std::map<int, long> freq;
        for (int x : v) ++freq[x];
        std::optional<int> exp1;
        std::vector<int> exp3;
        for (auto [val, f] : freq) {
            if (f * 2 > static_cast<long>(v.size())) exp1 = val;
            if (f * 3 > static_cast<long>(v.size())) exp3.push_back(val);
        }
        assert(majority_element(v) == exp1 && majority_n3(v) == exp3);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
