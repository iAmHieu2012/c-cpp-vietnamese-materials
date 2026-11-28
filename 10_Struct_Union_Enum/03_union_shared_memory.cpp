/**
 * @file 03_union_shared_memory.cpp
 * @brief Bài 2.5: Minh họa bản chất dùng chung vùng nhớ của union qua chuyển đổi IPv4 32-bit sang 4 octets, kiểm tra kiến trúc Little-Endian và mô hình Tagged Union cơ bản.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 03_union_shared_memory.cpp -o 03_union_shared_memory
 */

#include <iostream>
#include <iomanip>
#include <cstdint> // uint32_t, uint8_t

// 1. Ứng dụng thực tế của UNION: Tách 1 địa chỉ IPv4 (32-bit) thành 4 cụm 8-bit (octets)
// Lưu ý: Đọc thành viên không hoạt động của union để diễn giải byte (type-punning)
// hợp lệ trong C và được GCC/Clang hỗ trợ làm mở rộng trong C++ (C++20 khuyến nghị std::bit_cast).
union IPv4Converter {
    uint32_t full_address; // 4 bytes nguyên khối
    uint8_t  octets[4];    // Mảng 4 phần tử 1 byte dùng chung chính xác 4 bytes của full_address!
};

// 2. Dùng UNION kiểm tra thứ tự lưu trữ byte của CPU (Little-Endian vs Big-Endian)
union EndianChecker {
    uint32_t value;
    uint8_t  bytes[4];
};

// 3. Tagged Union cơ bản: Gắn thêm thẻ (tag) cho union để luôn biết kiểu dữ liệu đang hoạt động
enum class ValueTag : uint8_t {
    Int,
    Double,
    Char
};

struct TaggedUnion {
    ValueTag tag;
    union {
        int    i_val;
        double d_val;
        char   c_val;
    } data;
};

void print_tagged_union(const TaggedUnion &item) {
    switch (item.tag) {
        case ValueTag::Int:
            std::cout << "  [INT]    gia tri = " << item.data.i_val << "\n";
            break;
        case ValueTag::Double:
            std::cout << "  [DOUBLE] gia tri = " << item.data.d_val << "\n";
            break;
        case ValueTag::Char:
            std::cout << "  [CHAR]   gia tri = '" << item.data.c_val << "'\n";
            break;
    }
}

int main() {
    std::cout << "=== 1. BAN CHAT DUNG CHUNG VUNG NHO CUA UNION (IPv4 32-BIT) ===\n";
    IPv4Converter ip{};
    std::cout << "sizeof(IPv4Converter)   = " << sizeof(ip)
              << " bytes (Bang kich thuoc thanh vien lon nhat)\n";
    std::cout << "Dia chi &ip.full_address: " << &ip.full_address << "\n";
    std::cout << "Dia chi &ip.octets[0]   : " << static_cast<void*>(&ip.octets[0])
              << " (TRUNG KHIT 100%!)\n\n";

    // Gán từng byte của địa chỉ IP: 192.168.1.100 (trên máy Little-Endian: octets[0] là byte thấp nhất)
    ip.octets[3] = 192;
    ip.octets[2] = 168;
    ip.octets[1] = 1;
    ip.octets[0] = 100;

    std::cout << "Ghi 4 octets (192.168.1.100):\n";
    std::cout << "  Bieu dien 4 octets : "
              << static_cast<int>(ip.octets[3]) << "."
              << static_cast<int>(ip.octets[2]) << "."
              << static_cast<int>(ip.octets[1]) << "."
              << static_cast<int>(ip.octets[0]) << "\n";
    std::cout << "  Gia tri 32-bit Hex : 0x"
              << std::hex << std::uppercase << std::setw(8) << std::setfill('0')
              << ip.full_address << std::dec << std::setfill(' ') << "\n\n";

    // Ngược lại: Ghi đè full_address -> 4 octets tự động thay đổi theo cùng vùng RAM!
    ip.full_address = 0x0A000001; // 10.0.0.1
    std::cout << "Ghi de ip.full_address = 0x0A000001 -> 4 octets tu cap nhat: "
              << static_cast<int>(ip.octets[3]) << "."
              << static_cast<int>(ip.octets[2]) << "."
              << static_cast<int>(ip.octets[1]) << "."
              << static_cast<int>(ip.octets[0]) << "\n\n";


    std::cout << "=== 2. KIEM TRA KIEN TRUC LITTLE-ENDIAN BANG UNION ===\n";
    EndianChecker checker{};
    checker.value = 0x12345678;

    std::cout << "Gia tri 32-bit: 0x12345678\n";
    std::cout << "Cac byte tu dia chi thap den cao:\n";
    for (int i = 0; i < 4; ++i) {
        std::cout << "  bytes[" << i << "] = 0x"
                  << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
                  << static_cast<int>(checker.bytes[i])
                  << std::dec << std::setfill(' ') << "\n";
    }
    if (checker.bytes[0] == 0x78) {
        std::cout << "-> He thong nay la LITTLE-ENDIAN (Byte thap nhat 0x78 luu o dia chi thap nhat).\n\n";
    } else {
        std::cout << "-> He thong nay la BIG-ENDIAN (Byte cao nhat 0x12 luu o dia chi thap nhat).\n\n";
    }


    std::cout << "=== 3. TAGGED UNION CO BAN (TRANG THAI AN TOAN CHO UNION) ===\n";
    std::cout << "sizeof(TaggedUnion) = " << sizeof(TaggedUnion)
              << " bytes (1B tag + padding + 8B union)\n";

    TaggedUnion val{};
    val.tag = ValueTag::Int;
    val.data.i_val = 2026;
    print_tagged_union(val);

    // Chuyển sang lưu kiểu double: Luôn cập nhật đồng thời cả tag và thành viên tương ứng!
    val.tag = ValueTag::Double;
    val.data.d_val = 3.14159;
    print_tagged_union(val);

    val.tag = ValueTag::Char;
    val.data.c_val = 'Z';
    print_tagged_union(val);

    return 0;
}
