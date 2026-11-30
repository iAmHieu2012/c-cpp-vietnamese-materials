/**
 * @file 04_string_view.cpp
 * @brief Bài 6.1: Xử lý và cắt chuỗi Zero-Copy O(1) với std::string_view (substr, remove_prefix, remove_suffix) và tránh Dangling View.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 04_string_view.cpp -o 04_string_view
 */

#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>

// =============================================================================
// 1. CẮT CHUỖI ZERO-COPY O(1) BẰNG SUBSTR (0 HEAP ALLOCATION)
// =============================================================================
std::string_view extract_domain(std::string_view email) {
    std::size_t at_pos = email.find('@');
    if (at_pos == std::string_view::npos) return {};
    // substr của string_view chỉ dịch con trỏ và giảm size -> O(1), không cấp phát Heap!
    return email.substr(at_pos + 1);
}

// =============================================================================
// 2. THU HẸP CỬA SỔ NHÌN TẠI CHỖ O(1) BẰNG REMOVE_PREFIX & REMOVE_SUFFIX
// =============================================================================
std::string_view trim_spaces(std::string_view sv) {
    while (!sv.empty() && sv.front() == ' ') {
        sv.remove_prefix(1); // Dịch con trỏ đầu sang phải 1 byte (không sửa chuỗi gốc)
    }
    while (!sv.empty() && sv.back() == ' ') {
        sv.remove_suffix(1); // Giảm độ dài cửa sổ đi 1 byte (không sửa chuỗi gốc)
    }
    return sv;
}

// =============================================================================
// 3. AN TOÀN VÒNG ĐỜI: TRẢ VỀ STRING_VIEW TRỎ VÀO CHUỖI HẰNG (.RODATA)
// =============================================================================
// Hợp lệ vì string literal tồn tại suốt vòng đời chương trình (static storage duration).
// Ngược lại, TUYỆT ĐỐI KHÔNG trả về string_view trỏ tới std::string cục bộ trong hàm!
std::string_view status_label(int code) {
    switch (code) {
        case 200: return "OK";
        case 404: return "Not Found";
        default:  return "Unknown";
    }
}

int main() {
    std::cout << "=== 1. STD::STRING_VIEW & SUBSTR ZERO-COPY O(1) ===\n";
    std::string user_email = "developer@google.com";
    std::string_view domain_sv = extract_domain(user_email);

    std::cout << "  sizeof(std::string_view) = " << sizeof(std::string_view)
              << " bytes (1 con tro + 1 bien size)\n";
    std::cout << "  Email goc  : \"" << user_email << "\" (Addr: "
              << static_cast<const void *>(user_email.data()) << ")\n";
    std::cout << "  Domain view: \"" << domain_sv << "\" (Addr: "
              << static_cast<const void *>(domain_sv.data())
              << ", lech +" << (domain_sv.data() - user_email.data())
              << " bytes -> Cung vung RAM, 0 Copy!)\n";

    // Truyền trực tiếp C-string literal mà không cần tạo std::string tạm trên Heap
    std::cout << "  Tu literal : \"" << extract_domain("admin@example.org") << "\"\n\n";

    std::cout << "=== 2. REMOVE_PREFIX & REMOVE_SUFFIX (CAT DAU/CUOI O(1)) ===\n";
    std::string raw_tag = "   [C++17 Zero-Copy]   ";
    std::string_view cleaned = trim_spaces(raw_tag);

    std::cout << "  Chuoi goc  : \"" << raw_tag << "\" (Addr: "
              << static_cast<const void *>(raw_tag.data()) << ")\n";
    std::cout << "  Sau trim   : \"" << cleaned << "\" (Addr: "
              << static_cast<const void *>(cleaned.data())
              << ", lech +" << (cleaned.data() - raw_tag.data()) << " bytes)\n";

    // Bóc tiếp cặp ngoặc '[' và ']' ngay trên view mà không đụng tới raw_tag
    if (cleaned.size() >= 2 && cleaned.front() == '[' && cleaned.back() == ']') {
        cleaned.remove_prefix(1);
        cleaned.remove_suffix(1);
    }
    std::cout << "  Bo ngoac []: \"" << cleaned << "\" | Chuoi goc van nguyen ven: \""
              << raw_tag << "\"\n\n";

    std::cout << "=== 3. LUU Y TRANH DANGLING VIEW (CON TRO TREO) ===\n";
    std::cout << "  An toan (literal .rodata): 200 -> " << status_label(200)
              << " | 404 -> " << status_label(404) << "\n";
    std::cout << "  [CANH BAO] Khong bao gio giu string_view tro vao:\n";
    std::cout << "    - std::string cuc bo da thoat khoi ham (returning view to local string).\n";
    std::cout << "    - std::string tam thoi (VD: string_view sv = std::string(\"abc\") + \"!\").\n";
    std::cout << "    - std::string goc sau khi bi sua doi gay cap phat lai bo nho (reallocate).\n";

    return 0;
}
