/**
 * @file 09_counting_sort.cpp
 * @brief Thuật toán 1.9 - Counting Sort ổn định (hỗ trợ số âm bằng cách dịch theo giá trị nhỏ nhất).
 *
 * Đề bài    : Sắp xếp N số nguyên nằm trong khoảng giá trị nhỏ [min, max] (K = max - min + 1).
 * Ý tưởng   : Không so sánh. Đếm số lần xuất hiện của từng giá trị, cộng dồn (prefix sum) để biết
 *             vị trí BẮT ĐẦU của mỗi giá trị, rồi duyệt mảng gốc TỪ ĐẦU ĐẾN CUỐI để đặt phần tử
 *             -> phần tử bằng nhau giữ nguyên thứ tự (ổn định). Tính ổn định là chìa khóa của Radix Sort.
 *             (Cách trong sách CLRS tương đương: dùng vị trí KẾT THÚC và duyệt TỪ CUỐI VỀ ĐẦU.)
 * Độ phức tạp: O(N + K) thời gian và bộ nhớ. Chỉ dùng khi K không quá lớn so với N.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_counting_sort.cpp -o counting_sort
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Student {
    std::string name;
    int score; // 0..10
};

// Sắp xếp ổn định theo key(x), key nằm trong [0, k)
template <typename T, typename KeyFn>
std::vector<T> counting_sort_by_key(const std::vector<T> &a, int k, KeyFn key) {
    std::vector<int> count(k + 1, 0);
    for (const T &x : a) ++count[key(x) + 1];
    for (int v = 0; v < k; ++v) count[v + 1] += count[v]; // count[v] = vị trí BẮT ĐẦU của giá trị v
    std::vector<T> out(a.size());
    for (const T &x : a) out[count[key(x)]++] = x; // Duyệt xuôi + vị trí bắt đầu: vẫn ổn định
    return out;
}

std::vector<int> counting_sort(const std::vector<int> &a) {
    if (a.empty()) return {};
    auto [mn, mx] = std::minmax_element(a.begin(), a.end());
    int lo = *mn, k = *mx - *mn + 1;
    return counting_sort_by_key(a, k, [lo](int x) { return x - lo; });
}

int main() {
    std::vector<Student> cls = {{"An", 8}, {"Binh", 5}, {"Chi", 8}, {"Dung", 10}, {"Em", 5}};
    auto sorted = counting_sort_by_key(cls, 11, [](const Student &s) { return s.score; });
    std::cout << "Sap theo diem (on dinh): ";
    for (const auto &s : sorted) std::cout << s.name << '(' << s.score << ") ";
    std::cout << '\n';
    // Binh trước Em, An trước Chi: đúng thứ tự ban đầu
    assert(sorted[0].name == "Binh" && sorted[1].name == "Em");
    assert(sorted[2].name == "An" && sorted[3].name == "Chi");

    std::mt19937 rng(10);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(rng() % 200);
        for (int &x : a) x = static_cast<int>(rng() % 101) - 50; // Có số âm
        std::vector<int> expected = a;
        std::sort(expected.begin(), expected.end());
        assert(counting_sort(a) == expected);
    }

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
