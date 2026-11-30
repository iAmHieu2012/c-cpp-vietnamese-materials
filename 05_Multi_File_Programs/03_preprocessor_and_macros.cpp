/**
 * @file 03_preprocessor_and_macros.cpp
 * @brief Bài 1.5: Minh họa Bộ tiền xử lý (Preprocessor) — cạm bẫy của Macro hàm, thay Macro bằng constexpr/inline, biên dịch có điều kiện với -DDEBUG và các macro dựng sẵn.
 *
 * Biên dịch bình thường : g++ -Wall -Wextra -std=c++17 03_preprocessor_and_macros.cpp -o 03_preprocessor_and_macros
 * Bật chế độ DEBUG      : g++ -Wall -Wextra -std=c++17 -DDEBUG 03_preprocessor_and_macros.cpp -o 03_preprocessor_and_macros
 * Xem code sau khi mở rộng macro: g++ -E 03_preprocessor_and_macros.cpp | tail -80
 */

#include <iostream>

// =============================================================================
// 1. MACRO HẰNG SỐ vs constexpr
// =============================================================================
#define MAX_STUDENTS_MACRO 100           // Chỉ là thay thế văn bản, không có kiểu dữ liệu
constexpr int MAX_STUDENTS = 100;        // Có kiểu int, có phạm vi (scope), debugger nhìn thấy được

// =============================================================================
// 2. MACRO HÀM & CẠM BẪY
// =============================================================================
#define SQUARE_BAD(x)  x * x             // SAI: thiếu ngoặc
#define SQUARE_GOOD(x) ((x) * (x))       // ĐÚNG hơn: bọc ngoặc từng tham số và cả biểu thức
#define MAX_MACRO(a, b) ((a) > (b) ? (a) : (b))

// Cách C++ khuyên dùng: hàm inline (an toàn kiểu, mỗi đối số chỉ được tính 1 lần)
inline int square_fn(int x) { return x * x; }
inline int max_fn(int a, int b) { return a > b ? a : b; }

// =============================================================================
// 3. TOÁN TỬ # (Stringize) và ## (Token Pasting)
// =============================================================================
#define SHOW(expr) std::cout << "  " << #expr << " = " << (expr) << "\n"  // #expr -> chuỗi "expr"
#define MAKE_VAR(name, num) name##num                                    // ghép thành 1 tên: name##num

// =============================================================================
// 4. BIÊN DỊCH CÓ ĐIỀU KIỆN: Log chỉ xuất hiện khi biên dịch với -DDEBUG
// =============================================================================
#ifdef DEBUG
    #define LOG(msg) std::cout << "  [DEBUG " << __FILE__ << ":" << __LINE__ << "] " << msg << "\n"
#else
    #define LOG(msg) ((void)0) // Bản Release: macro biến mất hoàn toàn, không tốn chi phí
#endif

int main() {
    std::cout << "=== 1. MACRO HANG SO vs constexpr ===\n";
    std::cout << "  MAX_STUDENTS_MACRO = " << MAX_STUDENTS_MACRO
              << " | MAX_STUDENTS = " << MAX_STUDENTS << "\n";

    std::cout << "\n=== 2. CAM BAY CUA MACRO HAM ===\n";
    // SQUARE_BAD(1 + 2) được thay thành: 1 + 2 * 1 + 2 = 5 (không phải 9!)
    std::cout << "  SQUARE_BAD(1 + 2)  = " << SQUARE_BAD(1 + 2) << "  <-- SAI\n";
    std::cout << "  SQUARE_GOOD(1 + 2) = " << SQUARE_GOOD(1 + 2) << "\n";
    std::cout << "  square_fn(1 + 2)   = " << square_fn(1 + 2) << "\n";

    // Bọc ngoặc vẫn KHÔNG cứu được trường hợp đối số có tác dụng phụ (side effect):
    // MAX_MACRO(i++, j) thành ((i++) > (j) ? (i++) : (j)) -> i bị tăng 2 lần!
    int i = 5, j = 3;
    int m = MAX_MACRO(i++, j);
    std::cout << "  MAX_MACRO(i++, j): m = " << m << ", i = " << i << "  <-- i tang 2 lan!\n";
    i = 5;
    m = max_fn(i++, j);
    std::cout << "  max_fn(i++, j)   : m = " << m << ", i = " << i << "  <-- dung\n";

    std::cout << "\n=== 3. TOAN TU # VA ## ===\n";
    SHOW(3 * 4 + 1);
    int MAKE_VAR(score, 1) = 85; // Tạo biến tên score1
    SHOW(score1);

    std::cout << "\n=== 4. MACRO DUNG SAN & BIEN DICH CO DIEU KIEN ===\n";
    std::cout << "  __FILE__     = " << __FILE__ << "\n";
    std::cout << "  __LINE__     = " << __LINE__ << "\n";
    std::cout << "  __cplusplus  = " << __cplusplus << "L";
#if __cplusplus >= 202002L
    std::cout << " (C++20 tro len)\n";
#elif __cplusplus >= 201703L
    std::cout << " (C++17)\n";
#else
    std::cout << " (Chuan cu hon C++17)\n";
#endif

    LOG("Dong nay chi hien khi bien dich voi -DDEBUG");
#ifdef DEBUG
    std::cout << "  -> Dang chay ban DEBUG.\n";
#else
    std::cout << "  -> Dang chay ban RELEASE (bien dich lai voi -DDEBUG de thay log).\n";
#endif

    return 0;
}
