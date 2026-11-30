/**
 * @file 03_exception_safety_and_noexcept.cpp
 * @brief Bài 3.4: Minh họa 3 mức An toàn ngoại lệ (Basic / Strong / No-throw), Strong Guarantee bằng Copy-and-Swap, noexcept và std::terminate, và so sánh mã lỗi / std::optional / exception.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 03_exception_safety_and_noexcept.cpp -o 03_exception_safety_and_noexcept
 */

#include <iostream>
#include <optional>
#include <utility>  // std::declval
#include <stdexcept>
#include <string>
#include <vector>

// =============================================================================
// 1. BASIC vs STRONG GUARANTEE trên cùng một thao tác "thêm nhiều phần tử"
// =============================================================================
// Hàm kiểm tra giả lập: từ chối số âm bằng cách ném ngoại lệ
int validate(int x) {
    if (x < 0) throw std::invalid_argument("Gap so am: " + std::to_string(x));
    return x;
}

// BASIC GUARANTEE: Không rò rỉ, đối tượng vẫn hợp lệ, nhưng có thể đã bị sửa DỞ DANG
void add_all_basic(std::vector<int> &data, const std::vector<int> &items) {
    for (int x : items) {
        data.push_back(validate(x)); // Nếu lỗi ở phần tử thứ 3 thì 2 phần tử đầu ĐÃ được thêm
    }
}

// STRONG GUARANTEE (Commit or Rollback): Thành công trọn vẹn, hoặc dữ liệu giữ NGUYÊN như cũ
void add_all_strong(std::vector<int> &data, const std::vector<int> &items) {
    std::vector<int> temp = data;   // 1. Làm việc trên BẢN SAO (có thể ném, nhưng data chưa bị đụng tới)
    for (int x : items) {
        temp.push_back(validate(x));
    }
    data.swap(temp);                // 2. Hoán đổi: swap() không bao giờ ném (No-throw) -> "commit"
}

void print(const std::string &label, const std::vector<int> &v) {
    std::cout << "  " << label << ": [";
    for (size_t i = 0; i < v.size(); ++i) std::cout << (i ? ", " : "") << v[i];
    std::cout << "]\n";
}

// =============================================================================
// 2. noexcept: Cam kết "không ném" — vi phạm thì chương trình bị std::terminate()
// =============================================================================
void promise_no_throw() noexcept {
    // Nếu bỏ comment dòng dưới: ngoại lệ thoát ra khỏi hàm noexcept
    // -> C++ gọi std::terminate() ngay lập tức, KHÔNG catch được ở main!
    // throw std::runtime_error("vi pham noexcept");
}

struct Widget {
    ~Widget() {} // Destructor mặc định là noexcept: KHÔNG BAO GIỜ ném ngoại lệ từ Destructor!
};

// =============================================================================
// 3. BA CÁCH BÁO LỖI: Mã lỗi, std::optional, Exception
// =============================================================================
// (a) Mã lỗi kiểu C: trả về bool, kết quả qua tham chiếu (dễ bị người gọi lờ đi)
bool find_index_code(const std::vector<int> &v, int target, size_t &out) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (v[i] == target) { out = i; return true; }
    }
    return false;
}

// (b) std::optional: "Không tìm thấy" là chuyện BÌNH THƯỜNG, không phải lỗi
std::optional<size_t> find_index_opt(const std::vector<int> &v, int target) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (v[i] == target) return i;
    }
    return std::nullopt;
}

// (c) Exception: dành cho tình huống BẤT THƯỜNG mà tầng hiện tại không xử lý được
size_t find_index_or_throw(const std::vector<int> &v, int target) {
    if (auto idx = find_index_opt(v, target)) return *idx;
    throw std::runtime_error("Khong tim thay " + std::to_string(target) + " trong cau hinh bat buoc");
}

int main() {
    std::cout << "=== 1. BASIC vs STRONG EXCEPTION SAFETY ===\n";
    std::vector<int> items = {4, 5, -1, 6}; // Phần tử thứ 3 sẽ gây lỗi

    std::vector<int> a = {1, 2, 3};
    try { add_all_basic(a, items); } catch (const std::exception &e) { std::cout << "  Loi: " << e.what() << "\n"; }
    print("Basic  (bi sua do dang)", a);

    std::vector<int> b = {1, 2, 3};
    try { add_all_strong(b, items); } catch (const std::exception &e) { std::cout << "  Loi: " << e.what() << "\n"; }
    print("Strong (giu nguyen)    ", b);

    std::cout << "\n=== 2. noexcept ===\n";
    promise_no_throw();
    std::cout << "  promise_no_throw() noexcept? " << std::boolalpha << noexcept(promise_no_throw()) << "\n";
    std::cout << "  Widget::~Widget() noexcept?  " << noexcept(std::declval<Widget &>().~Widget()) << "\n";
    std::cout << "  validate(1) noexcept?        " << noexcept(validate(1)) << "\n";

    std::cout << "\n=== 3. MA LOI vs std::optional vs EXCEPTION ===\n";
    std::vector<int> v = {10, 20, 30};
    size_t pos;
    if (find_index_code(v, 20, pos)) std::cout << "  (a) Ma loi    : tim thay 20 tai " << pos << "\n";
    if (auto idx = find_index_opt(v, 99); !idx) std::cout << "  (b) optional  : 99 khong co (khong phai loi)\n";
    try {
        find_index_or_throw(v, 99);
    } catch (const std::exception &e) {
        std::cout << "  (c) exception : " << e.what() << "\n";
    }

    return 0;
}
