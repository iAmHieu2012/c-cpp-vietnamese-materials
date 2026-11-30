/**
 * @file 01_math_utils.h
 * @brief Bài 1.5: File Header (Giao diện) của thư viện toán nhỏ — chỉ chứa KHAI BÁO, được nhiều file .cpp #include.
 *
 * Biên dịch (cùng 01_main.cpp và 01_math_utils.cpp):
 *   g++ -Wall -Wextra -std=c++17 01_main.cpp 01_math_utils.cpp -o 01_main
 */

// =============================================================================
// HEADER GUARD (Chống #include lặp)
// =============================================================================
// Nếu một file .cpp vô tình #include header này 2 lần (trực tiếp hoặc gián tiếp
// qua header khác), lần thứ 2 macro MATH_UTILS_H đã được định nghĩa nên toàn bộ
// nội dung bị bỏ qua -> không bị lỗi "redefinition".
// (Cách viết ngắn hơn, được mọi trình biên dịch phổ biến hỗ trợ: #pragma once)
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

namespace mathx {

// -----------------------------------------------------------------------------
// 1. KHAI BÁO biến toàn cục dùng chung giữa nhiều file bằng 'extern'
// -----------------------------------------------------------------------------
// 'extern' chỉ báo "biến này tồn tại ở đâu đó", KHÔNG cấp phát bộ nhớ.
// Định nghĩa thật (cấp phát RAM) nằm DUY NHẤT 1 lần trong 01_math_utils.cpp.
extern int g_call_count;

// -----------------------------------------------------------------------------
// 2. KHAI BÁO hàm (Prototype) — phần thân nằm trong 01_math_utils.cpp
// -----------------------------------------------------------------------------
long long gcd(long long a, long long b);
long long lcm(long long a, long long b);
bool is_prime(long long n);

// -----------------------------------------------------------------------------
// 3. Những thứ ĐƯỢC PHÉP định nghĩa luôn trong Header
// -----------------------------------------------------------------------------
// Hàm 'inline': được phép xuất hiện ở nhiều file .cpp mà Linker không báo lỗi
// "multiple definition" (xem lại ghi chú về inline ở Bài 1.4).
inline int square(int x) { return x * x; }

// Hằng 'constexpr' ở phạm vi namespace tự động có liên kết nội bộ (mỗi file
// .cpp có bản riêng), nên đặt trong header không gây lỗi.
constexpr double PI = 3.141592653589793;

} // namespace mathx

#endif // MATH_UTILS_H
