/**
 * @file 25_find_duplicate_floyd.cpp
 * @brief Thuật toán 3.25 - Tìm số trùng lặp bằng thuật toán phát hiện chu trình Floyd (Rùa và Thỏ).
 *
 * Đề bài    : Mảng N + 1 phần tử, mỗi giá trị trong [1, N], có đúng MỘT giá trị lặp lại (có thể nhiều lần).
 *             Tìm giá trị đó KHÔNG sửa mảng và chỉ dùng O(1) bộ nhớ.
 * Ý tưởng   : Coi mảng là danh sách liên kết: nút i trỏ tới nút a[i]. Hai chỉ số khác nhau cùng trỏ vào
 *             giá trị trùng -> giá trị trùng chính là ĐIỂM BẮT ĐẦU CHU TRÌNH.
 *             Pha 1: rùa đi 1 bước, thỏ đi 2 bước cho tới khi gặp nhau trong chu trình.
 *             Pha 2: đặt một con về 0, cả hai cùng đi 1 bước; chỗ gặp nhau là điểm vào chu trình.
 *             (Chứng minh: quãng từ đầu tới điểm vào = quãng từ điểm gặp tới điểm vào, theo modulo độ dài chu trình.)
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 25_find_duplicate_floyd.cpp -o find_duplicate
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

int find_duplicate(const std::vector<int> &a) {
    int slow = a[0], fast = a[a[0]];
    while (slow != fast) {
        slow = a[slow];
        fast = a[a[fast]];
    }
    slow = 0;
    while (slow != fast) {
        slow = a[slow];
        fast = a[fast];
    }
    return slow;
}

int main() {
    std::cout << "{1, 3, 4, 2, 2} -> " << find_duplicate({1, 3, 4, 2, 2}) << '\n';
    assert(find_duplicate({1, 3, 4, 2, 2}) == 2);
    assert(find_duplicate({3, 1, 3, 4, 2}) == 3);
    assert(find_duplicate({2, 2, 2, 2, 2}) == 2);

    std::mt19937 rng(65);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 20);
        std::vector<int> v(n + 1);
        std::iota(v.begin(), v.begin() + n, 1); // 1..n
        int dup = 1 + static_cast<int>(rng() % n);
        v[n] = dup;
        int extra = static_cast<int>(rng() % n); // Ghi đè thêm vài vị trí bằng dup (vẫn đúng ràng buộc)
        for (int i = 0; i < extra; ++i) v[rng() % (n + 1)] = dup;
        if (std::count(v.begin(), v.end(), dup) < 2) continue;
        std::shuffle(v.begin(), v.end(), rng);
        assert(find_duplicate(v) == dup);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
