/**
 * @file 04_find_the_bugs.cpp
 * @brief Bài 7.6: Bài tập thực hành — chương trình thống kê lượt xem có 3 lỗi ẩn, tự tìm và sửa bằng Sanitizer, GDB và Unit Test (gợi ý ở cuối README).
 *
 * Bước 1 - Chạy bình thường (có vẻ đúng?):
 *   g++ -Wall -Wextra -std=c++17 -g -O0 04_find_the_bugs.cpp -o find_bugs && ./find_bugs
 * Bước 2 - Chạy với Sanitizer để lộ lỗi:
 *   g++ -std=c++17 -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 04_find_the_bugs.cpp -o find_bugs_asan
 *   ./find_bugs_asan
 */

#include <iostream>

// Tính tổng lượt xem video bài giảng của n lớp học (mỗi lớp có thể tới vài trăm triệu lượt)
int total_points(const int *points, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) sum += points[i];
    return sum;
}

// Tìm lớp có lượt xem cao nhất
int max_points(const int *points, int n) {
    int best = points[0];
    for (int i = 1; i <= n; ++i) {
        if (points[i] > best) best = points[i];
    }
    return best;
}

// Tạo dữ liệu mẫu trên Heap
int *make_sample(int n) {
    int *points = new int[n];
    for (int i = 0; i < n; ++i) points[i] = 450000000 + i * 10000000;
    return points;
}

int report(int n) {
    int *points = make_sample(n);
    if (n > 3) {
        std::cout << "Nhieu lop, chi in tong luot xem\n";
        return total_points(points, n);
    }
    int best = max_points(points, n);
    delete[] points;
    return best;
}

int main() {
    const int n = 5;
    int *points = make_sample(n);

    std::cout << "Tong luot xem  : " << total_points(points, n) << "\n";
    std::cout << "Lop cao nhat   : " << max_points(points, n) << "\n";
    int summary = report(n);
    std::cout << "Bao cao        : " << summary << "\n";

    delete[] points;
    return 0;
}
