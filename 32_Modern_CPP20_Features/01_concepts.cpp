/**
 * @file 01_concepts.cpp
 * @brief Bài 6.5: C++20 <concepts> — Định nghĩa Concept tùy chỉnh (Numeric, Printable, SortableContainer), biểu thức requires và cú pháp viết tắt Numeric auto thay thế SFINAE.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++20 01_concepts.cpp -o 01_concepts
 */

#include <iostream>
#include <concepts>
#include <algorithm>
#include <iterator>
#include <ranges>
#include <string>
#include <vector>
#include <list>

// =============================================================================
// 1. ĐỊNH NGHĨA CÁC CONCEPT TÙY CHỈNH (CUSTOM CONCEPTS)
// =============================================================================

// Concept 1: Chấp nhận kiểu số nguyên hoặc số thực
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Concept 2: Kiểm tra kiểu T có hỗ trợ toán tử xuất `std::cout << x` hay không
template <typename T>
concept Printable = requires(T x) {
    { std::cout << x } -> std::same_as<std::ostream&>;
};

// Concept 3: Kiểm tra Container hỗ trợ truy cập ngẫu nhiên (để chạy std::sort),
// có hàm .size(), và phần tử bên trong có thể so sánh toàn phần (<, ==, ...)
template <typename C>
concept SortableContainer =
    std::ranges::random_access_range<C> &&
    requires(C &c) {
        { c.size() } -> std::convertible_to<std::size_t>;
    } &&
    std::totally_ordered<std::ranges::range_value_t<C>>;

// =============================================================================
// 2. CÁC CÚ PHÁP SỬ DỤNG CONCEPT THAY THẾ SFINAE (std::enable_if_t)
// =============================================================================

// Cách 1: Cú pháp viết tắt (Abbreviated Function Template) với `Numeric auto`
// Cho phép truyền 2 tham số số khác kiểu nhau (vd: int và double) mà vẫn an toàn kiểu!
Numeric auto compute_average(Numeric auto a, Numeric auto b) {
    return (a + b) / 2.0;
}

// Cách 2: Dùng mệnh đề `requires` tách riêng khỏi danh sách template
template <typename T>
    requires Numeric<T>
T clamp_non_negative(T value) {
    return value < T{0} ? T{0} : value;
}

// Cách 3: Thay thế trực tiếp từ khóa `typename` bằng tên Concept
template <Printable T>
void log_item(const T &item) {
    std::cout << "  [Printable Concept] " << item << "\n";
}

// Kết hợp nhiều Concept: Container phải sắp xếp được VÀ phần tử phải in ra được
template <SortableContainer C>
    requires Printable<std::ranges::range_value_t<C>>
void sort_and_print(const char *label, C &container) {
    std::sort(std::ranges::begin(container), std::ranges::end(container));
    std::cout << "  " << label << " (size=" << container.size() << "): ";
    for (const auto &item : container) {
        std::cout << item << " ";
    }
    std::cout << "\n";
}

// Kiểu dữ liệu không nạp chồng operator<< và không có phép so sánh <
struct OpaqueRecord {
    int raw_id;
};

// Kiểm chứng hợp đồng Concept ngay tại thời điểm biên dịch (Compile-time)
static_assert(Numeric<int>);
static_assert(Numeric<double>);
static_assert(!Numeric<std::string>);
static_assert(Printable<std::string>);
static_assert(!Printable<OpaqueRecord>);
static_assert(SortableContainer<std::vector<int>>);
static_assert(!SortableContainer<std::list<int>>);          // std::list không hỗ trợ Random Access
static_assert(!SortableContainer<std::vector<OpaqueRecord>>); // OpaqueRecord không có toán tử <

int main() {
    std::cout << "=== 1. ABBREVIATED FUNCTION TEMPLATE (NUMERIC AUTO) ===\n";
    std::cout << "  compute_average(10, 25)     = " << compute_average(10, 25) << "\n";
    std::cout << "  compute_average(3.5, 8.5)   = " << compute_average(3.5, 8.5) << "\n";
    std::cout << "  compute_average(10, 25.5)   = " << compute_average(10, 25.5) << "\n";
    // compute_average("abc", "def"); // LỖI BIÊN DỊCH RÕ RÀNG: const char* không thỏa mãn concept 'Numeric'!

    std::cout << "\n=== 2. MENH DE REQUIRES & PRINTABLE CONCEPT ===\n";
    std::cout << "  clamp_non_negative(-42)     = " << clamp_non_negative(-42) << "\n";
    std::cout << "  clamp_non_negative(3.14)    = " << clamp_non_negative(3.14) << "\n";
    log_item(2026);
    log_item("C++20 Concepts Rock!");
    // log_item(OpaqueRecord{1}); // LỖI BIÊN DỊCH RÕ RÀNG: OpaqueRecord không thỏa mãn concept 'Printable'!

    std::cout << "\n=== 3. SORTABLECONTAINER CONCEPT ===\n";
    std::vector<int> numbers = {42, 7, 19, 3, 25};
    std::vector<std::string> langs = {"Rust", "C++20", "Go", "Ada"};

    sort_and_print("vector<int>   ", numbers);
    sort_and_print("vector<string>", langs);

    // std::list<int> linked = {3, 1, 2};
    // sort_and_print("list<int>", linked); // LỖI BIÊN DỊCH: std::list không phải random_access_range!

    std::cout << "\n  Tat ca static_assert kiem tra Concept deu hop le tai thoi diem bien dich!\n";
    return 0;
}
