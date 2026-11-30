/**
 * @file 01_math_utils.cpp
 * @brief Bài 1.5: File Source (Cài đặt) của thư viện toán — chứa ĐỊNH NGHĨA hàm, biến extern và hàm nội bộ ẩn khỏi các file khác.
 *
 * Biên dịch (cùng 01_main.cpp):
 *   g++ -Wall -Wextra -std=c++17 01_main.cpp 01_math_utils.cpp -o 01_main
 *
 * Hoặc biên dịch riêng từng file rồi mới liên kết:
 *   g++ -Wall -Wextra -std=c++17 -c 01_math_utils.cpp -o 01_math_utils.o
 *   g++ -Wall -Wextra -std=c++17 -c 01_main.cpp       -o 01_main.o
 *   g++ 01_main.o 01_math_utils.o -o 01_main
 */

#include "01_math_utils.h" // Dùng "..." cho header của dự án, <...> cho thư viện hệ thống

namespace mathx {

// ĐỊNH NGHĨA biến toàn cục đã khai báo 'extern' ở header (chỉ được viết ĐÚNG 1 LẦN
// trong toàn bộ chương trình, nếu không Linker báo "multiple definition").
int g_call_count = 0;

// -----------------------------------------------------------------------------
// Hàm NỘI BỘ (Internal Linkage): chỉ dùng được bên trong file .cpp này
// -----------------------------------------------------------------------------
// Đặt trong 'namespace { ... }' ẩn danh (cách C++ hiện đại), tương đương với việc
// viết 'static void count_call()' theo kiểu C. File khác không gọi được hàm này,
// và nếu file khác cũng có hàm tên 'count_call' thì không bị đụng độ tên.
namespace {
void count_call() {
    ++g_call_count;
}
} // namespace (ẩn danh)

long long gcd(long long a, long long b) {
    count_call();
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

long long lcm(long long a, long long b) {
    count_call();
    if (a == 0 || b == 0) return 0;
    return a / gcd(a, b) * b; // Chia trước rồi mới nhân để tránh tràn số
}

bool is_prime(long long n) {
    count_call();
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

} // namespace mathx
