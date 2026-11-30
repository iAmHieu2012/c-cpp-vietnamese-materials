/**
 * @file 03_bug_zoo.cpp
 * @brief Bài 7.6: "Vườn thú lỗi" — 5 lỗi bộ nhớ / UB cố ý để luyện phát hiện bằng AddressSanitizer, UndefinedBehaviorSanitizer, Valgrind và GDB.
 *
 * Chạy bình thường (lỗi thường IM LẶNG, không báo gì!):
 *   g++ -std=c++17 -g -O0 03_bug_zoo.cpp -o bug_zoo && ./bug_zoo 1
 * Bật Sanitizer để bắt lỗi:
 *   g++ -std=c++17 -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 03_bug_zoo.cpp -o bug_zoo_asan
 *   ./bug_zoo_asan 1        (thử lần lượt 1 -> 5)
 * Debug lỗi số 5 bằng GDB:
 *   gdb -q --args ./bug_zoo 5     rồi gõ: run, backtrace, frame 1, print student, quit
 *
 * LƯU Ý: Code trong file này SAI CÓ CHỦ Ý để minh họa. Đừng chép vào chương trình thật!
 */

#include <climits>
#include <cstdlib>
#include <iostream>
#include <string>

// LỖI 1: Heap Buffer Overflow — ghi vượt quá cuối mảng cấp phát động (lỗi off-by-one kinh điển)
void bug_heap_overflow() {
    int *scores = new int[5];
    for (int i = 0; i <= 5; ++i) { // SAI: phải là i < 5
        scores[i] = i * 10;        // Lần i = 5 ghi đè lên vùng nhớ không thuộc về mảng
    }
    std::cout << "scores[0] = " << scores[0] << "\n";
    delete[] scores;
}

// LỖI 2: Use-After-Free — đọc vùng nhớ đã bị delete (Dangling Pointer, Bài 2.2)
void bug_use_after_free() {
    int *p = new int(2026);
    delete p;
    std::cout << "*p sau khi delete = " << *p << "\n"; // SAI: p đang treo
}

// LỖI 3: Memory Leak — cấp phát mà không bao giờ giải phóng
void bug_memory_leak() {
    for (int i = 0; i < 3; ++i) {
        int *buffer = new int[256];
        buffer[0] = i;
        // SAI: quên delete[] buffer; -> mỗi vòng lặp rò rỉ 1 KB
    }
    std::cout << "Da cap phat 3 buffer va quen giai phong\n";
}

// LỖI 4: Signed Integer Overflow — Undefined Behavior (Bài 1.2)
void bug_signed_overflow(int extra) {
    int total = INT_MAX;
    total += extra; // SAI: tràn số có dấu là UB, không được chuẩn bảo đảm "vòng về INT_MIN"
    std::cout << "INT_MAX + " << extra << " = " << total << "\n";
}

// LỖI 5: Null Pointer Dereference — crash ngay (Segmentation Fault), dùng GDB để tìm chỗ sập
struct Student {
    std::string name;
    double gpa;
};

Student *find_student(const std::string &name) {
    if (name == "An") {
        static Student an{"An", 8.5};
        return &an;
    }
    return nullptr; // Không tìm thấy
}

void print_gpa(const Student *student) {
    std::cout << "GPA = " << student->gpa << "\n"; // SAI: không kiểm tra nullptr
}

void bug_null_deref() {
    print_gpa(find_student("An"));
    print_gpa(find_student("Binh")); // find_student trả về nullptr -> crash bên trong print_gpa
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Cach dung: " << argv[0] << " <so_loi 1-5>\n"
                  << "  1. Heap Buffer Overflow\n"
                  << "  2. Use-After-Free\n"
                  << "  3. Memory Leak\n"
                  << "  4. Signed Integer Overflow (UB)\n"
                  << "  5. Null Pointer Dereference (Crash)\n";
        return 0;
    }

    switch (std::atoi(argv[1])) {
        case 1: bug_heap_overflow(); break;
        case 2: bug_use_after_free(); break;
        case 3: bug_memory_leak(); break;
        case 4: bug_signed_overflow(argc - 1); break; // Dùng argc để trình biên dịch không tính sẵn lúc biên dịch
        case 5: bug_null_deref(); break;
        default: std::cout << "So loi khong hop le\n";
    }
    std::cout << "Chuong trinh ket thuc \"binh thuong\"\n";
    return 0;
}
