/**
 * @file 09_interpolation_search.cpp
 * @brief Thuật toán 2.9 - Tìm kiếm nội suy (Interpolation Search).
 *
 * Đề bài    : Tìm target trong mảng sắp xếp có giá trị PHÂN BỐ ĐỀU (ví dụ mã số liên tiếp).
 * Ý tưởng   : Như tra từ điển: tìm "Zebra" thì mở gần cuối sách chứ không mở giữa.
 *             Ước lượng vị trí bằng nội suy tuyến tính:
 *                 pos = lo + (target - a[lo]) * (hi - lo) / (a[hi] - a[lo])
 * Độ phức tạp: Trung bình O(log log N) với dữ liệu phân bố đều; xấu nhất O(N) (ví dụ 1, 2, 3, ..., 10^9).
 * Bẫy       : Phải kiểm tra a[hi] == a[lo] để tránh chia cho 0, và tính bằng long long để tránh tràn.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_interpolation_search.cpp -o interpolation_search
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

int interpolation_search(const std::vector<int> &a, int target, int *steps = nullptr) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1, cnt = 0;
    while (lo <= hi && target >= a[lo] && target <= a[hi]) {
        ++cnt;
        if (a[hi] == a[lo]) { // Mọi phần tử trong đoạn bằng nhau
            if (steps) *steps = cnt;
            return a[lo] == target ? lo : -1;
        }
        long long num = static_cast<long long>(target - a[lo]) * (hi - lo);
        int pos = lo + static_cast<int>(num / (static_cast<long long>(a[hi]) - a[lo]));
        if (a[pos] == target) { if (steps) *steps = cnt; return pos; }
        if (a[pos] < target) lo = pos + 1;
        else hi = pos - 1;
    }
    if (steps) *steps = cnt;
    return -1;
}

int main() {
    std::vector<int> ids(1000000);
    for (int i = 0; i < 1000000; ++i) ids[i] = 1000 + 7 * i; // Phân bố đều tuyệt đối
    int steps = 0;
    int pos = interpolation_search(ids, 1000 + 7 * 777777, &steps);
    std::cout << "Tim thay o vi tri " << pos << " sau " << steps << " buoc (Binary Search can ~20)\n";
    assert(pos == 777777 && steps <= 2);

    std::mt19937 rng(29);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 100);
        for (int &x : v) x = static_cast<int>(rng() % 300) - 100;
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end());
        int target = static_cast<int>(rng() % 300) - 100;
        int p = interpolation_search(v, target);
        bool exists = std::binary_search(v.begin(), v.end(), target);
        assert(exists ? (p >= 0 && v[p] == target) : p == -1);
    }
    assert(interpolation_search({5, 5, 5}, 5) >= 0 && interpolation_search({5, 5, 5}, 4) == -1);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
