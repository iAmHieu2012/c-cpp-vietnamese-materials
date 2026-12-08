/**
 * @file 12_largest_number_concat.cpp
 * @brief Thuật toán 10.12 - Ghép các số thành số LỚN NHẤT (Largest Number): sắp xếp với comparator tùy chỉnh.
 *
 * Đề bài    : [3, 30, 34, 5, 9] -> "9534330".
 * Ý tưởng   : Đặt a trước b khi chuỗi a + b > b + a. Ví dụ "3" và "30": "330" > "303" nên 3 đứng trước 30.
 *             Sắp xếp theo so sánh từ điển thông thường SAI ("30" > "3" theo từ điển).
 *             Quan hệ này là Strict Weak Ordering hợp lệ (có tính bắc cầu - có thể chứng minh), nên dùng được với std::sort.
 *             Trường hợp đặc biệt: toàn số 0 -> trả về "0" chứ không phải "000".
 * Độ phức tạp: O(N log N * L) với L là số chữ số
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_largest_number_concat.cpp -o largest_number
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::string largest_number(const std::vector<int> &nums) {
    std::vector<std::string> s;
    for (int x : nums) s.push_back(std::to_string(x));
    std::sort(s.begin(), s.end(), [](const std::string &a, const std::string &b) { return a + b > b + a; });
    if (!s.empty() && s[0] == "0") return "0";
    std::string out;
    for (auto &x : s) out += x;
    return out;
}

int main() {
    std::cout << "[3, 30, 34, 5, 9] -> " << largest_number({3, 30, 34, 5, 9}) << '\n';
    assert(largest_number({3, 30, 34, 5, 9}) == "9534330" && largest_number({10, 2}) == "210");
    assert(largest_number({0, 0, 0}) == "0");

    std::mt19937 rng(412);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(1 + rng() % 6);
        for (int &x : v) x = static_cast<int>(rng() % 120);
        std::vector<std::string> s;
        for (int x : v) s.push_back(std::to_string(x));
        std::sort(s.begin(), s.end());
        std::string best;
        do {
            std::string cat;
            for (auto &x : s) cat += x;
            if (cat.size() > 1 && cat[0] == '0') cat = "0";
            if (cat > best) best = cat; // Cùng độ dài nên so chuỗi = so số
        } while (std::next_permutation(s.begin(), s.end()));
        assert(largest_number(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
