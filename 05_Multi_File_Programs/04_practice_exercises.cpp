/**
 * @file 04_practice_exercises.cpp
 * @brief Bài 1.5: Menu bài tập thực hành về sửa Macro sai, macro đếm phần tử mảng, chống đụng độ tên bằng namespace, bộ sinh mã ID nội bộ và Log có điều kiện.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 04_practice_exercises.cpp -o 04_practice_exercises
 * Bật Log  : g++ -Wall -Wextra -std=c++17 -DDEBUG 04_practice_exercises.cpp -o 04_practice_exercises
 */

#include <iostream>

// =============================================================================
// BÀI 1: SỬA MACRO TÍNH LẬP PHƯƠNG
// =============================================================================
#define CUBE_BAD(x)  x * x * x
#define CUBE_GOOD(x) ((x) * (x) * (x))
inline long long cube_fn(long long x) { return x * x * x; }

// =============================================================================
// BÀI 2: MACRO ĐẾM SỐ PHẦN TỬ CỦA MẢNG TĨNH
// =============================================================================
// Chỉ đúng với mảng tĩnh khai báo ngay tại chỗ. Nếu truyền con trỏ (mảng đã bị
// "Array Decay" khi đưa vào hàm, xem Bài 1.6) thì kết quả sai!
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// =============================================================================
// BÀI 3: HAI THƯ VIỆN CÓ HÀM TRÙNG TÊN area()
// =============================================================================
namespace geometry {
double area(double w, double h) { return w * h; } // Diện tích hình chữ nhật (m^2)
} // namespace geometry

namespace land {
double area(double w, double h) { return w * h / 10000.0; } // Diện tích đất (hecta)
} // namespace land

// =============================================================================
// BÀI 4: BỘ SINH MÃ ID TỰ TĂNG — biến đếm ẩn trong namespace ẩn danh
// =============================================================================
namespace {
int g_next_id = 1000; // Chỉ file này thấy, không ai bên ngoài sửa trộm được
} // namespace

int generate_id() {
    return ++g_next_id;
}

// =============================================================================
// BÀI 5: LOG CÓ ĐIỀU KIỆN (chỉ in khi biên dịch với -DDEBUG)
// =============================================================================
#ifdef DEBUG
    #define LOG_DEBUG(msg) std::cout << "  [DEBUG dong " << __LINE__ << "] " << msg << "\n"
#else
    #define LOG_DEBUG(msg) ((void)0)
#endif

long long sum_to(int n) {
    long long s = 0;
    for (int k = 1; k <= n; ++k) {
        s += k;
        if (k % 25 == 0) {
            LOG_DEBUG("k = " << k << ", tong tam = " << s);
        }
    }
    return s;
}

int main() {
    int choice;
    do {
        std::cout << "\n================ MENU BAI TAP 1.5 ================\n";
        std::cout << "1. Sua macro CUBE(x) bi thieu ngoac\n";
        std::cout << "2. Macro ARRAY_SIZE dem so phan tu mang tinh\n";
        std::cout << "3. Chong dung do ten area() bang namespace\n";
        std::cout << "4. Bo sinh ma ID tu tang (bien dem noi bo)\n";
        std::cout << "5. Log co dieu kien voi -DDEBUG\n";
        std::cout << "0. Thoat chuong trinh\n";
        std::cout << "==================================================\n";
        std::cout << "Nhap lua chon (0-5): ";
        if (!(std::cin >> choice)) break;

        switch (choice) {
            case 1: {
                long long x;
                std::cout << "\n[Bai 1] Nhap x: ";
                std::cin >> x;
                std::cout << "-> CUBE_BAD(x + 1)  = " << CUBE_BAD(x + 1) << "  (SAI: thanh x + 1*x + 1*x + 1)\n";
                std::cout << "-> CUBE_GOOD(x + 1) = " << CUBE_GOOD(x + 1) << "\n";
                std::cout << "-> cube_fn(x + 1)   = " << cube_fn(x + 1) << "\n";
                break;
            }
            case 2: {
                int scores[] = {85, 90, 78, 92, 66, 74};
                std::cout << "\n[Bai 2] Mang scores co " << ARRAY_SIZE(scores) << " phan tu:";
                for (size_t k = 0; k < ARRAY_SIZE(scores); ++k) std::cout << " " << scores[k];
                std::cout << "\n";
                break;
            }
            case 3: {
                double w, h;
                std::cout << "\n[Bai 3] Nhap chieu dai va chieu rong (met): ";
                std::cin >> w >> h;
                std::cout << "-> geometry::area = " << geometry::area(w, h) << " m^2\n";
                std::cout << "-> land::area     = " << land::area(w, h) << " hecta\n";
                break;
            }
            case 4: {
                int n;
                std::cout << "\n[Bai 4] Can sinh bao nhieu ma ID? ";
                std::cin >> n;
                std::cout << "->";
                for (int k = 0; k < n; ++k) std::cout << " SV" << generate_id();
                std::cout << "\n";
                break;
            }
            case 5: {
                int n;
                std::cout << "\n[Bai 5] Tinh tong 1 + 2 + ... + n. Nhap n: ";
                std::cin >> n;
                long long total = sum_to(n); // Tính trước để log không chen vào giữa dòng kết quả
                std::cout << "-> Tong = " << total << "\n";
#ifndef DEBUG
                std::cout << "   (Bien dich lai voi -DDEBUG de xem log trung gian)\n";
#endif
                break;
            }
            case 0:
                std::cout << "-> Tam biet!\n";
                break;
            default:
                std::cout << "-> Lua chon khong hop le!\n";
        }
    } while (choice != 0);

    return 0;
}
