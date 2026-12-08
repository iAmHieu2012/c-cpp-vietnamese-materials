/**
 * @file 01_linear_search.cpp
 * @brief Thuật toán 2.1 - Tìm kiếm tuyến tính (Linear Search) và kỹ thuật lính canh (Sentinel).
 *
 * Đề bài    : Tìm vị trí đầu tiên của target trong mảng KHÔNG sắp xếp, trả về -1 nếu không có.
 * Ý tưởng   : Duyệt lần lượt từng phần tử. Bản Sentinel đặt target vào cuối mảng để vòng lặp
 *             không cần kiểm tra điều kiện i < n ở mỗi bước (giảm một nửa số phép so sánh).
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ. Là lựa chọn DUY NHẤT khi dữ liệu không sắp xếp
 *             và chỉ tìm một lần (sắp xếp trước tốn O(N log N), không đáng).
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 01_linear_search.cpp -o linear_search
 */

#include <cassert>
#include <iostream>
#include <vector>

int linear_search(const std::vector<int> &a, int target) {
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i] == target) return static_cast<int>(i);
    }
    return -1;
}

// Nhận bản sao vì phải ghi tạm lính canh vào cuối mảng
int sentinel_search(std::vector<int> a, int target) {
    const size_t n = a.size();
    a.push_back(target); // Lính canh: chắc chắn vòng lặp sẽ dừng
    size_t i = 0;
    while (a[i] != target) ++i; // Chỉ 1 phép so sánh mỗi vòng
    return i < n ? static_cast<int>(i) : -1;
}

int main() {
    std::vector<int> a = {7, 3, 9, 3, 1};
    std::cout << "Vi tri dau tien cua 3: " << linear_search(a, 3) << '\n';
    assert(linear_search(a, 3) == 1 && sentinel_search(a, 3) == 1);
    assert(linear_search(a, 1) == 4 && sentinel_search(a, 1) == 4);
    assert(linear_search(a, 5) == -1 && sentinel_search(a, 5) == -1);
    assert(linear_search({}, 5) == -1 && sentinel_search({}, 5) == -1);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
