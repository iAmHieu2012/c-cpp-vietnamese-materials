/**
 * @file 02_custom_exceptions_and_unwinding.cpp
 * @brief Bài 3.4: Tự thiết kế lớp ngoại lệ kế thừa std::runtime_error, quan sát Stack Unwinding gọi Destructor theo thứ tự LIFO, và so sánh con trỏ thô bị Memory Leak với RAII an toàn.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 02_custom_exceptions_and_unwinding.cpp -o 02_custom_exceptions_and_unwinding
 */

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

// =============================================================================
// 1. LỚP NGOẠI LỆ TỰ ĐỊNH NGHĨA: Kế thừa std::runtime_error để dùng sẵn what()
// =============================================================================
class InsufficientFundsError : public std::runtime_error {
public:
    InsufficientFundsError(double balance, double amount)
        : std::runtime_error("So du " + std::to_string(static_cast<long long>(balance)) +
                             " khong du de rut " + std::to_string(static_cast<long long>(amount))),
          balance_(balance), amount_(amount) {}

    double shortfall() const noexcept { return amount_ - balance_; } // Thông tin bổ sung riêng

private:
    double balance_;
    double amount_;
};

class BankAccount {
public:
    explicit BankAccount(double balance) : balance_(balance) {}

    void withdraw(double amount) {
        if (amount <= 0) throw std::invalid_argument("So tien rut phai > 0");
        if (amount > balance_) throw InsufficientFundsError(balance_, amount);
        balance_ -= amount;
    }
    double balance() const noexcept { return balance_; }

private:
    double balance_;
};

// =============================================================================
// 2. STACK UNWINDING: Destructor được gọi tự động khi ngoại lệ bay qua
// =============================================================================
struct Tracer {
    std::string name;
    explicit Tracer(std::string n) : name(std::move(n)) { std::cout << "    + Tao   " << name << "\n"; }
    ~Tracer() { std::cout << "    - Huy   " << name << "\n"; }
};

void level3() {
    Tracer t("t3 (trong level3)");
    std::cout << "    ! level3 nem ngoai le\n";
    throw std::runtime_error("Loi xay ra o tang sau nhat");
}
void level2() {
    Tracer t("t2 (trong level2)");
    level3();
    std::cout << "    Dong nay trong level2 khong bao gio chay\n";
}
void level1() {
    Tracer t("t1 (trong level1)");
    level2();
}

// =============================================================================
// 3. CON TRỎ THÔ vs RAII khi có ngoại lệ
// =============================================================================
int g_alive = 0; // Đếm số đối tượng Resource còn sống để phát hiện rò rỉ
struct Resource {
    Resource() { ++g_alive; }
    ~Resource() { --g_alive; }
};

void raw_pointer_version() {
    Resource *r = new Resource();
    throw std::runtime_error("loi giua chung"); // 'delete r;' phía dưới bị bỏ qua -> RÒ RỈ!
    delete r;
}

void raii_version() {
    auto r = std::make_unique<Resource>(); // Destructor của unique_ptr luôn chạy khi Unwinding
    throw std::runtime_error("loi giua chung");
}

int main() {
    std::cout << "=== 1. LOP NGOAI LE TU DINH NGHIA ===\n";
    BankAccount acc(500000);
    for (double amount : {200000.0, -5.0, 900000.0}) {
        try {
            acc.withdraw(amount);
            std::cout << "  Rut " << static_cast<long long>(amount)
                      << " thanh cong, so du con " << static_cast<long long>(acc.balance()) << "\n";
        } catch (const InsufficientFundsError &e) { // Kiểu riêng: lấy được thêm shortfall()
            std::cout << "  [InsufficientFunds] " << e.what()
                      << " (thieu " << static_cast<long long>(e.shortfall()) << ")\n";
        } catch (const std::exception &e) {
            std::cout << "  [exception] " << e.what() << "\n";
        }
    }

    std::cout << "\n=== 2. STACK UNWINDING (Huy theo thu tu LIFO) ===\n";
    try {
        level1();
    } catch (const std::exception &e) {
        std::cout << "  [main] Bat duoc: " << e.what() << "\n";
    }

    std::cout << "\n=== 3. CON TRO THO vs RAII ===\n";
    try { raw_pointer_version(); } catch (const std::exception &) {}
    std::cout << "  Sau raw_pointer_version: con " << g_alive << " Resource chua giai phong (Memory Leak!)\n";
    g_alive = 0;
    try { raii_version(); } catch (const std::exception &) {}
    std::cout << "  Sau raii_version       : con " << g_alive << " Resource (unique_ptr tu don dep)\n";

    return 0;
}
