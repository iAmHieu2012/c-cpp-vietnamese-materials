/**
 * @file 01_main.cpp
 * @brief Bài 1.5: Chương trình chính dùng thư viện toán tách file — minh họa #include, Header Guard, namespace, biến extern và hàm nội bộ.
 *
 * Biên dịch (cùng 01_math_utils.cpp):
 *   g++ -Wall -Wextra -std=c++17 01_main.cpp 01_math_utils.cpp -o 01_main
 *
 * Thử quên file 01_math_utils.cpp để thấy lỗi của Linker:
 *   g++ -Wall -Wextra -std=c++17 01_main.cpp -o 01_main
 *   ==> undefined reference to `mathx::gcd(long long, long long)'
 */

#include <iostream>
#include "01_math_utils.h"
#include "01_math_utils.h" // Cố tình include 2 lần: nhờ Header Guard nên KHÔNG bị lỗi redefinition

int main() {
    std::cout << "=== 1. GOI HAM TU FILE KHAC QUA HEADER ===\n";
    std::cout << "gcd(48, 18)   = " << mathx::gcd(48, 18) << "\n";
    std::cout << "lcm(12, 18)   = " << mathx::lcm(12, 18) << "\n";
    std::cout << "is_prime(97)  = " << (mathx::is_prime(97) ? "true" : "false") << "\n";

    std::cout << "\n=== 2. HAM INLINE & HANG CONSTEXPR DINH NGHIA NGAY TRONG HEADER ===\n";
    std::cout << "square(12)    = " << mathx::square(12) << "\n";
    std::cout << "PI            = " << mathx::PI << "\n";

    std::cout << "\n=== 3. BIEN TOAN CUC DUNG CHUNG (extern) ===\n";
    // g_call_count được ĐỊNH NGHĨA trong 01_math_utils.cpp, nhưng main.cpp vẫn đọc được
    // nhờ dòng khai báo 'extern int g_call_count;' trong header.
    // lcm() gọi thêm gcd() bên trong nên tổng cộng có 4 lần gọi.
    std::cout << "So lan goi ham thu vien: " << mathx::g_call_count << "\n";

    std::cout << "\n=== 4. HAM NOI BO (Internal Linkage) ===\n";
    // mathx::count_call(); // LỖI BIÊN DỊCH: count_call nằm trong namespace ẩn danh
    //                      // của 01_math_utils.cpp, file này không nhìn thấy nó.
    std::cout << "count_call() an trong 01_math_utils.cpp, main() khong goi duoc.\n";

    return 0;
}
