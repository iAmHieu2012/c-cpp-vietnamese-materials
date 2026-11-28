/**
 * @file 04_atomic_lock_free.cpp
 * @brief Bài 7.1: Lập trình không khóa (Lock-Free) với std::atomic, kiểm tra is_lock_free(), fetch_add, CAS và cờ dừng atomic<bool>.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 -pthread 04_atomic_lock_free.cpp -o 04_atomic_lock_free
 */

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

// ============================================================================
// CẬP NHẬT GIÁ TRỊ LỚN NHẤT KHÔNG KHÓA BẰNG VÒNG LẶP COMPARE-AND-SWAP (CAS)
// ============================================================================
void updatePeakLockFree(std::atomic<int> &peak, int candidate) {
    int currentPeak = peak.load(std::memory_order_relaxed);
    // Nếu currentPeak < candidate, thử hoán đổi nguyên tử peak: currentPeak -> candidate.
    // Nếu thất bại (luồng khác vừa cập nhật hoặc spurious failure), compare_exchange_weak
    // tự động ghi giá trị mới nhất của peak vào currentPeak để kiểm tra ở vòng lặp kế tiếp.
    while (currentPeak < candidate &&
           !peak.compare_exchange_weak(currentPeak, candidate,
                                       std::memory_order_release,
                                       std::memory_order_relaxed)) {
    }
}

int main() {
    std::atomic<long long> atomicCounter{0};
    std::atomic<int> peakValue{0};
    std::atomic<bool> stopFlag{false};

    std::cout << "=== 1. KIEM TRA TINH LOCK-FREE CUA STD::ATOMIC ===\n";
    std::cout << std::boolalpha;
    std::cout << "  atomic<bool>::is_lock_free()        = " << stopFlag.is_lock_free() << "\n";
    std::cout << "  atomic<int>::is_lock_free()         = " << peakValue.is_lock_free() << "\n";
    std::cout << "  atomic<long long>::is_lock_free()   = " << atomicCounter.is_lock_free()
              << " (is_always_lock_free = " << std::atomic<long long>::is_always_lock_free << ")\n\n";

    std::cout << "=== 2. BO DEM FETCH_ADD & CAP NHAT PEAK BANG COMPARE_EXCHANGE_WEAK (CAS) ===\n";
    std::vector<std::thread> pool;
    for (int id = 1; id <= 4; ++id) {
        pool.emplace_back([&, id]() {
            for (int i = 0; i < 50000; ++i) {
                atomicCounter.fetch_add(1, std::memory_order_relaxed);
            }
            for (int val = 1; val <= id * 250; ++val) {
                updatePeakLockFree(peakValue, val);
            }
        });
    }
    for (auto &t : pool) t.join();

    std::cout << "  Atomic Counter (4 x 50,000, fetch_add) = " << atomicCounter.load() << "\n";
    std::cout << "  Atomic Peak Value (CAS loop)           = " << peakValue.load()
              << " (Ky vong: 1000)\n\n";

    std::cout << "=== 3. CO DUNG AN TOAN KHONG KHOA VOI STD::ATOMIC<BOOL> ===\n";
    long long completedCycles = 0;
    std::thread backgroundWorker([&]() {
        while (!stopFlag.load(std::memory_order_acquire)) {
            ++completedCycles;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    stopFlag.store(true, std::memory_order_release); // Phát tín hiệu dừng không cần mutex
    backgroundWorker.join();

    std::cout << "  Worker da nhan co stopFlag va dung an toan sau "
              << completedCycles << " chu ky.\n";

    return 0;
}
