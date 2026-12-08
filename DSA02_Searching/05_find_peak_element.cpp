/**
 * @file 05_find_peak_element.cpp
 * @brief Thuật toán 2.5 - Tìm phần tử đỉnh (Peak Element) trong mảng KHÔNG sắp xếp bằng Binary Search.
 *
 * Đề bài    : a[i] là đỉnh nếu lớn hơn hai phần tử kề (coi a[-1] = a[n] = -vô cực, a[i] != a[i+1]).
 *             Tìm một đỉnh bất kỳ.
 * Ý tưởng   : Nếu a[mid] < a[mid + 1] thì đang "leo dốc lên" -> chắc chắn có đỉnh bên phải mid.
 *             Ngược lại có đỉnh ở [lo, mid]. Binary Search không chỉ dùng cho mảng sắp xếp: chỉ cần
 *             một tiêu chí cho biết chắc chắn nửa nào chứa đáp án.
 * Độ phức tạp: O(log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_find_peak_element.cpp -o find_peak_element
 */

#include <cassert>
#include <iostream>
#include <random>
#include <vector>

int find_peak(const std::vector<int> &a) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2; // mid < hi nên a[mid + 1] luôn hợp lệ
        if (a[mid] < a[mid + 1]) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

static bool is_peak(const std::vector<int> &a, int i) {
    bool left_ok = (i == 0) || a[i - 1] < a[i];
    bool right_ok = (i + 1 == static_cast<int>(a.size())) || a[i + 1] < a[i];
    return left_ok && right_ok;
}

int main() {
    std::vector<int> a = {1, 2, 1, 3, 5, 6, 4};
    int p = find_peak(a);
    std::cout << "Mot dinh tai vi tri " << p << " (gia tri " << a[p] << ")\n";
    assert(is_peak(a, p));

    std::mt19937 rng(25);
    for (int t = 0; t < 1000; ++t) {
        std::vector<int> v(1 + rng() % 50);
        v[0] = static_cast<int>(rng() % 100);
        for (size_t i = 1; i < v.size(); ++i) { // Bảo đảm hai phần tử kề khác nhau
            do { v[i] = static_cast<int>(rng() % 100); } while (v[i] == v[i - 1]);
        }
        assert(is_peak(v, find_peak(v)));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
