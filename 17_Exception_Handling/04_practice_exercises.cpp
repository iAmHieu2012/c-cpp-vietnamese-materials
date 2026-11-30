/**
 * @file 04_practice_exercises.cpp
 * @brief Bài 3.4: Menu bài tập thực hành về nhập số an toàn với std::stoi, máy tính bỏ túi ném ngoại lệ, lớp ngoại lệ tự định nghĩa cho kho hàng, giao dịch Strong Guarantee và ScopeGuard RAII.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 04_practice_exercises.cpp -o 04_practice_exercises
 */

#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>

// =============================================================================
// BÀI 1: ĐỌC SỐ NGUYÊN AN TOÀN — bắt đúng 2 ngoại lệ của std::stoi
// =============================================================================
int parse_int_strict(const std::string &s) {
    size_t used = 0;
    int value = std::stoi(s, &used); // Ném invalid_argument hoặc out_of_range
    if (used != s.size()) {          // "42abc": stoi dừng ở 'a' mà không báo -> tự kiểm tra
        throw std::invalid_argument("Con ky tu thua sau so: \"" + s.substr(used) + "\"");
    }
    return value;
}

// =============================================================================
// BÀI 2: MÁY TÍNH BỎ TÚI — mỗi loại lỗi một kiểu ngoại lệ
// =============================================================================
double calculate(double a, char op, double b) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) throw std::domain_error("Phep chia cho 0");
            return a / b;
        default:
            throw std::invalid_argument(std::string("Toan tu khong ho tro: '") + op + "'");
    }
}

// =============================================================================
// BÀI 3: KHO HÀNG VỚI LỚP NGOẠI LỆ TỰ ĐỊNH NGHĨA
// =============================================================================
class OutOfStockError : public std::runtime_error {
public:
    OutOfStockError(const std::string &item, int have, int want)
        : std::runtime_error("Mat hang '" + item + "' chi con " + std::to_string(have) +
                             ", khong du " + std::to_string(want)) {}
};

class Inventory {
public:
    Inventory() : stock_{{"but", 10}, {"vo", 5}, {"thuoc", 2}} {}

    void take(const std::string &item, int qty) {
        auto it = stock_.find(item);
        if (it == stock_.end()) throw std::out_of_range("Khong co mat hang '" + item + "'");
        if (qty <= 0) throw std::invalid_argument("So luong phai > 0");
        if (qty > it->second) throw OutOfStockError(item, it->second, qty);
        it->second -= qty;
    }

    // BÀI 4: Lấy NHIỀU món cùng lúc theo kiểu "tất cả hoặc không gì cả" (Strong Guarantee)
    void take_all(const std::map<std::string, int> &order) {
        Inventory temp = *this;            // Làm trên bản sao
        for (const auto &[item, qty] : order) {
            temp.take(item, qty);          // Lỗi ở đây thì *this chưa hề bị sửa
        }
        stock_.swap(temp.stock_);          // Commit: swap không ném ngoại lệ
    }

    void print() const {
        std::cout << "   Kho:";
        for (const auto &[item, qty] : stock_) std::cout << " " << item << "=" << qty;
        std::cout << "\n";
    }

private:
    std::map<std::string, int> stock_;
};

// =============================================================================
// BÀI 5: SCOPE GUARD — chạy việc dọn dẹp dù hàm kết thúc bình thường hay do ngoại lệ
// =============================================================================
class ScopeGuard {
public:
    explicit ScopeGuard(std::string task) : task_(std::move(task)) {}
    ~ScopeGuard() { std::cout << "   [ScopeGuard] Don dep: " << task_ << "\n"; }
    ScopeGuard(const ScopeGuard &) = delete;
    ScopeGuard &operator=(const ScopeGuard &) = delete;

private:
    std::string task_;
};

void process_file(bool fail) {
    ScopeGuard guard("dong file + xoa file tam");
    std::cout << "   Dang xu ly file...\n";
    if (fail) throw std::runtime_error("File bi hong giua chung");
    std::cout << "   Xu ly xong.\n";
}

int main() {
    Inventory inv;
    int choice;
    do {
        std::cout << "\n================ MENU BAI TAP 3.4 ================\n";
        std::cout << "1. Doc so nguyen an toan (std::stoi + kiem tra ky tu thua)\n";
        std::cout << "2. May tinh bo tui nem ngoai le\n";
        std::cout << "3. Lay hang trong kho (ngoai le tu dinh nghia)\n";
        std::cout << "4. Dat nhieu mon cung luc (Strong Guarantee)\n";
        std::cout << "5. ScopeGuard don dep khi co ngoai le\n";
        std::cout << "0. Thoat chuong trinh\n";
        std::cout << "==================================================\n";
        std::cout << "Nhap lua chon (0-5): ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break; // Hết dữ liệu nhập (Ctrl+D) -> thoát, tránh lặp vô tận
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
            std::cout << "-> Vui long nhap so!\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    std::string s;
                    std::cout << "\n[Bai 1] Nhap mot so nguyen: ";
                    std::cin >> s;
                    try {
                        int value = parse_int_strict(s); // Tính trước, ném lỗi thì chưa in gì
                        std::cout << "-> Gia tri hop le: " << value << "\n";
                    } catch (const std::invalid_argument &e) {
                        std::cout << "-> Khong phai so nguyen hop le (" << e.what() << ")\n";
                    } catch (const std::out_of_range &) {
                        std::cout << "-> So vuot qua mien cua int\n";
                    }
                    break;
                }
                case 2: {
                    double a, b;
                    char op;
                    std::cout << "\n[Bai 2] Nhap bieu thuc (vi du: 8 / 2): ";
                    std::cin >> a >> op >> b;
                    double result = calculate(a, op, b);
                    std::cout << "-> Ket qua = " << result << "\n";
                    break;
                }
                case 3: {
                    std::string item;
                    int qty;
                    inv.print();
                    std::cout << "[Bai 3] Nhap <ten_mat_hang> <so_luong>: ";
                    std::cin >> item >> qty;
                    try {
                        inv.take(item, qty);
                        std::cout << "-> Da lay " << qty << " " << item << "\n";
                    } catch (const OutOfStockError &e) {
                        std::cout << "-> [Het hang] " << e.what() << "\n";
                    }
                    inv.print();
                    break;
                }
                case 4: {
                    std::map<std::string, int> order = {{"but", 3}, {"thuoc", 5}};
                    inv.print();
                    std::cout << "[Bai 4] Dat don: but=3, thuoc=5 (thuoc khong du)\n";
                    try {
                        inv.take_all(order);
                        std::cout << "-> Dat don thanh cong\n";
                    } catch (const std::exception &e) {
                        std::cout << "-> Huy toan bo don: " << e.what() << "\n";
                    }
                    inv.print();
                    std::cout << "   (So 'but' khong bi tru vi ca don da duoc rollback)\n";
                    break;
                }
                case 5: {
                    std::cout << "\n[Bai 5] Lan 1 - xu ly thanh cong:\n";
                    process_file(false);
                    std::cout << "[Bai 5] Lan 2 - xu ly that bai:\n";
                    try {
                        process_file(true);
                    } catch (const std::exception &e) {
                        std::cout << "-> Bat duoc: " << e.what() << "\n";
                    }
                    break;
                }
                case 0:
                    std::cout << "-> Tam biet!\n";
                    break;
                default:
                    std::cout << "-> Lua chon khong hop le!\n";
            }
        } catch (const std::exception &e) {
            // Lưới an toàn cuối cùng: lỗi nào chưa được bắt ở từng bài sẽ rơi vào đây
            std::cout << "-> [Loi] " << e.what() << "\n";
        }
    } while (choice != 0);

    return 0;
}
