/**
 * @file 04_span.cpp
 * @brief Bài 6.5: C++20 std::span<T> — Cửa sổ mảng liên tiếp Zero-Copy an toàn kích thước cho C-array, std::array, std::vector và cắt lát subspan()/first()/last().
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++20 04_span.cpp -o 04_span
 */

#include <iostream>
#include <span>
#include <array>
#include <vector>
#include <numeric>

// =============================================================================
// 1. STD::SPAN<CONST T>: CỬA SỔ CHỈ ĐỌC NHẬN CHUNG MỌI MẢNG LIÊN TIẾP (ZERO-COPY)
// Không cần viết template, không copy dữ liệu, không bị Array Decay mất kích thước!
// =============================================================================
void print_span(const char *label, std::span<const int> data) {
    std::cout << "  " << label << " (size=" << data.size() << "): [ ";
    for (int x : data) {
        std::cout << x << " ";
    }
    std::cout << "]\n";
}

int sum_span(std::span<const int> data) {
    return std::accumulate(data.begin(), data.end(), 0);
}

// =============================================================================
// 2. STD::SPAN<T>: SỬA ĐỔI DỮ LIỆU TẠI CHỖ (IN-PLACE) QUA CỬA SỔ MẢNG
// =============================================================================
void double_elements_in_place(std::span<int> slice) {
    for (int &x : slice) {
        x *= 2;
    }
}

// =============================================================================
// 3. STATIC EXTENT SPAN (STD::SPAN<CONST INT, 3>): RÀNG BUỘC KÍCH THƯỚC CỐ ĐỊNH
// =============================================================================
void print_rgb(std::span<const int, 3> rgb) {
    std::cout << "  RGB(" << rgb[0] << ", " << rgb[1] << ", " << rgb[2] << ")\n";
}

int main() {
    int c_arr[] = {1, 2, 3, 4, 5, 6};
    std::array<int, 5> std_arr = {10, 20, 30, 40, 50};
    std::vector<int> vec = {100, 200, 300, 400};

    std::cout << "=== 1. NHAN CHUNG C-ARRAY, STD::ARRAY, STD::VECTOR BANG 1 HAM DUY NHAT ===\n";
    print_span("C-array   ", c_arr);
    print_span("std::array", std_arr);
    print_span("std::vector", vec);
    std::cout << "  Tong std_arr = " << sum_span(std_arr)
              << " | Tong vec = " << sum_span(vec) << "\n";
    std::cout << "  sizeof(std::span<int>)    = " << sizeof(std::span<int>)
              << " bytes (con tro + size)\n";
    std::cout << "  sizeof(std::span<int, 3>) = " << sizeof(std::span<int, 3>)
              << " bytes (chi con tro, size biet luc bien dich)\n";

    std::cout << "\n=== 2. CAT LAT ZERO-COPY VOI FIRST(), LAST(), SUBSPAN() ===\n";
    std::span<int> full_span(c_arr);
    print_span("first(2)     ", full_span.first(2));
    print_span("last(2)      ", full_span.last(2));
    print_span("subspan(1, 3)", full_span.subspan(1, 3));

    std::cout << "\n=== 3. SUA DOI TAI CHO (IN-PLACE) TREN LAT CAT VA CONTAINER ===\n";
    // Chỉ nhân đôi 3 phần tử ở giữa của c_arr (từ chỉ số 1, độ dài 3) bằng subspan
    double_elements_in_place(full_span.subspan(1, 3));
    double_elements_in_place(std_arr);
    double_elements_in_place(vec);

    print_span("c_arr sau nhan doi [1..3]", c_arr);
    print_span("std_arr sau nhan doi     ", std_arr);
    print_span("vec sau nhan doi         ", vec);

    std::cout << "\n=== 4. STATIC EXTENT SPAN (AN TOAN KICH THUOC LUC BIEN DICH) ===\n";
    std::array<int, 3> accent_color = {52, 152, 219};
    print_rgb(accent_color);
    print_rgb(full_span.first<3>()); // Cắt lát 3 phần tử đầu kiểu Static Extent

    return 0;
}
