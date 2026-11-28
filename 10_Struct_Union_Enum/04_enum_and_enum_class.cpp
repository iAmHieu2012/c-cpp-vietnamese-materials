/**
 * @file 04_enum_and_enum_class.cpp
 * @brief Bài 2.5: So sánh enum truyền thống kiểu C (rò rỉ tên phạm vi, ép kiểu ngầm sang int) và enum class trong C++11 (an toàn kiểu, chỉ định kiểu nền : uint8_t, kết hợp switch-case).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 04_enum_and_enum_class.cpp -o 04_enum_and_enum_class
 */

#include <iostream>
#include <cstdint> // uint8_t

// =============================================================================
// 1. UNSCOPED ENUM (ENUM TRUYỀN THỐNG KIỂU C / C++98)
// =============================================================================
// Nhược điểm 1 (Rò rỉ tên phạm vi - Scope Leakage):
// Các tên RED, GREEN, BLUE bị tràn thẳng ra phạm vi toàn cục!
// Nếu khai báo thêm một enum truyền thống khác cũng có tên RED (vd: enum LegacyLight { RED, YELLOW };)
// ở cùng phạm vi sẽ bị LỖI BIÊN DỊCH do đụng độ tên!
enum LegacyColor {
    RED = 0,
    GREEN = 1,
    BLUE = 2
};

// =============================================================================
// 2. SCOPED ENUM (ENUM CLASS - CHUẨN C++11 HIỆN ĐẠI)
// =============================================================================
// Ưu điểm 1 (Đóng gói phạm vi chặt): Dù RED/GREEN đã tồn tại ở phạm vi toàn cục,
// các enum class vẫn có thể dùng lại tên RED, GREEN mà KHÔNG HỀ đụng độ!
// Ưu điểm 2 (Chỉ định kiểu nền : uint8_t): Giảm kích thước từ 4 bytes xuống còn đúng 1 byte!
enum class Color : uint8_t {
    RED   = 0,
    GREEN = 1,
    BLUE  = 2
};

enum class TrafficLight : uint8_t {
    RED    = 1,
    YELLOW = 2,
    GREEN  = 3
};

enum class OrderStatus : uint8_t {
    Pending   = 1,
    Shipping  = 2,
    Delivered = 3,
    Cancelled = 4
};

const char* traffic_action(TrafficLight light) {
    switch (light) {
        case TrafficLight::RED:    return "DUNG LAI";
        case TrafficLight::YELLOW: return "GIAM TOC DO";
        case TrafficLight::GREEN:  return "DUOC PHEP DI";
    }
    return "Khong xac dinh";
}

const char* status_to_string(OrderStatus st) {
    switch (st) {
        case OrderStatus::Pending:   return "Dang cho xu ly";
        case OrderStatus::Shipping:  return "Dang giao hang";
        case OrderStatus::Delivered: return "Giao thanh cong";
        case OrderStatus::Cancelled: return "Da huy don";
    }
    return "Khong xac dinh";
}

int main() {
    std::cout << "=== 1. HAN CHE CUA ENUM TRUYEN THONG KIEU C ===\n";
    // Rò rỉ phạm vi: Dùng trực tiếp GREEN mà không cần viết LegacyColor::GREEN
    LegacyColor legacy = GREEN;

    // Ép kiểu ngầm sang int: Không có cảnh báo hay lỗi biên dịch!
    int raw_code = legacy;
    int weird_sum = GREEN + BLUE;
    std::cout << "Ro ri pham vi: Truy cap thang GREEN -> raw_code = " << raw_code << "\n";
    std::cout << "Ep ngam sang int: GREEN + BLUE = " << weird_sum << "\n";
    if (legacy == 1) {
        std::cout << "So sanh truc tiep (legacy == 1) -> TRUE (De gay loi logic!)\n";
    }
    std::cout << "sizeof(LegacyColor) = " << sizeof(LegacyColor)
              << " bytes (Mac dinh thuong la int 4B)\n\n";


    std::cout << "=== 2. UU DIEM CUA ENUM CLASS (C++11) & KIEU NEN : uint8_t ===\n";
    // Không đụng độ tên với RED toàn cục hay giữa Color::RED và TrafficLight::RED!
    Color paint = Color::RED;
    TrafficLight signal = TrafficLight::RED;

    // Các dòng dưới đây sẽ BỊ CẤM NGAY KHI BIÊN DỊCH (An toàn kiểu tuyệt đối):
    // int x = paint;          // LOI: Khong tu dong ep sang int!
    // if (paint == signal) {} // LOI: Khong the so sanh 2 enum class khac kieu!
    // if (paint == 0) {}      // LOI: Khong so sanh truc tiep voi so nguyen!

    // Muốn lấy giá trị số nguyên bên dưới, bắt buộc ép kiểu tường minh static_cast:
    std::cout << "Color::RED        -> Ma so (static_cast<int>): " << static_cast<int>(paint) << "\n";
    std::cout << "TrafficLight::RED -> Ma so (static_cast<int>): " << static_cast<int>(signal)
              << " | Hanh dong: " << traffic_action(signal) << "\n";
    std::cout << "sizeof(Color)       = " << sizeof(Color) << " byte  (Chi dinh kieu nen : uint8_t)\n";
    std::cout << "sizeof(OrderStatus) = " << sizeof(OrderStatus)
              << " byte  (Tiet kiem 75% RAM so voi int!)\n\n";


    std::cout << "=== 3. DUNG ENUM CLASS CHUAN MUC VOI SWITCH-CASE ===\n";
    const OrderStatus pipeline[] = {
        OrderStatus::Pending,
        OrderStatus::Shipping,
        OrderStatus::Delivered,
        OrderStatus::Cancelled
    };

    for (OrderStatus st : pipeline) {
        std::cout << "  [Ma " << static_cast<int>(st) << "] "
                  << status_to_string(st) << "\n";
    }

    return 0;
}
