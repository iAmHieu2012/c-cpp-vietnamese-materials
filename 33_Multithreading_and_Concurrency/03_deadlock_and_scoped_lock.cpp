/**
 * @file 03_deadlock_and_scoped_lock.cpp
 * @brief Bài 7.1: Phân tích 4 điều kiện gây Deadlock, phòng chống bằng Lock Ordering và std::scoped_lock (C++17).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 -pthread 03_deadlock_and_scoped_lock.cpp -o 03_deadlock_and_scoped_lock
 */

#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <utility>

// ============================================================================
// PHÂN TÍCH 4 ĐIỀU KIỆN GÂY DEADLOCK (ĐIỀU KIỆN COFFMAN):
// Deadlock xảy ra khi và chỉ khi đồng thời thỏa mãn cả 4 điều kiện sau:
//   1. Mutual Exclusion (Loại trừ tương hỗ): Mutex chỉ thuộc 1 luồng tại 1 thời điểm.
//   2. Hold and Wait (Giữ và chờ)          : Đang giữ mutex A và tiếp tục chờ khóa mutex B.
//   3. No Preemption (Không trưng dụng)    : Không thể cưỡng chế lấy lại mutex từ luồng khác.
//   4. Circular Wait (Chờ vòng tròn)       : Luồng 1 giữ A chờ B, Luồng 2 giữ B chờ A.
//
// Ví dụ dễ gây Deadlock (KHÔNG NÊN VIẾT):
//   void unsafeTransfer(BankAccount &from, BankAccount &to, long long amount) {
//       std::lock_guard<std::mutex> lk1(from.mtx); // Luồng 1 khóa A, Luồng 2 khóa B
//       std::lock_guard<std::mutex> lk2(to.mtx);   // Luồng 1 chờ B, Luồng 2 chờ A -> TREO!
//       ...
//   }
// => Chỉ cần phá vỡ 1 trong 4 điều kiện (như Circular Wait) là triệt tiêu Deadlock.
// ============================================================================

struct BankAccount {
    int id;
    std::string owner;
    long long balance;
    std::mutex mtx;

    BankAccount(int accountId, std::string name, long long initBal)
        : id(accountId), owner(std::move(name)), balance(initBal) {}
};

// ============================================================================
// 1. GIẢI PHÁP LOCK ORDERING (PHÁ VỠ ĐIỀU KIỆN CIRCULAR WAIT)
// Quy ước toàn hệ thống: Mọi luồng luôn khóa tài khoản có id nhỏ hơn trước.
// ============================================================================
void transferWithLockOrdering(BankAccount &from, BankAccount &to, long long amount) {
    if (&from == &to) return;

    BankAccount *first  = (from.id < to.id) ? &from : &to;
    BankAccount *second = (from.id < to.id) ? &to   : &from;

    std::lock_guard<std::mutex> lock1(first->mtx);
    std::lock_guard<std::mutex> lock2(second->mtx);

    if (from.balance >= amount) {
        from.balance -= amount;
        to.balance += amount;
    }
}

// ============================================================================
// 2. GIẢI PHÁP STD::SCOPED_LOCK (C++17 — KHÓA ĐỒNG THỜI CHỐNG DEADLOCK)
// ============================================================================
void transferWithScopedLock(BankAccount &from, BankAccount &to, long long amount) {
    if (&from == &to) return;

    // std::scoped_lock khóa đồng thời cả 2 mutex bằng thuật toán Deadlock Avoidance,
    // an toàn tuyệt đối bất kể thứ tự truyền đối số và tự động unlock theo RAII.
    std::scoped_lock lock(from.mtx, to.mtx);

    if (from.balance >= amount) {
        from.balance -= amount;
        to.balance += amount;
    }
}

int main() {
    std::cout << "=== 1. 4 DIEU KIEN GAY DEADLOCK (COFFMAN) ===\n";
    std::cout << "  (1) Mutual Exclusion | (2) Hold and Wait | (3) No Preemption | (4) Circular Wait\n";
    std::cout << "  -> Pha vo it nhat 1 dieu kien (vd: Circular Wait) se triet tieu Deadlock.\n\n";

    std::cout << "=== 2. PHONG CHONG DEADLOCK BANG LOCK ORDERING ===\n";
    BankAccount accA(101, "An", 10000);
    BankAccount accB(102, "Binh", 10000);

    std::thread t1([&]() {
        for (int i = 0; i < 10000; ++i) transferWithLockOrdering(accA, accB, 1);
    });
    std::thread t2([&]() {
        for (int i = 0; i < 10000; ++i) transferWithLockOrdering(accB, accA, 2);
    });

    t1.join();
    t2.join();
    std::cout << "  Sau 20,000 giao dich cheo (Lock Ordering): "
              << accA.owner << " = " << accA.balance
              << " | " << accB.owner << " = " << accB.balance
              << " (Tong bao toan = " << (accA.balance + accB.balance) << ")\n\n";

    std::cout << "=== 3. PHONG CHONG DEADLOCK BANG STD::SCOPED_LOCK (C++17) ===\n";
    BankAccount accC(201, "Chi", 10000);
    BankAccount accD(202, "Dung", 10000);

    std::thread t3([&]() {
        for (int i = 0; i < 10000; ++i) transferWithScopedLock(accC, accD, 1);
    });
    std::thread t4([&]() {
        for (int i = 0; i < 10000; ++i) transferWithScopedLock(accD, accC, 2);
    });

    t3.join();
    t4.join();
    std::cout << "  Sau 20,000 giao dich cheo (scoped_lock)  : "
              << accC.owner << " = " << accC.balance
              << " | " << accD.owner << " = " << accD.balance
              << " (Tong bao toan = " << (accC.balance + accD.balance) << ")\n";

    return 0;
}
