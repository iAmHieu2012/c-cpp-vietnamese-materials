/**
 * @file 03_open_addressing_probing.cpp
 * @brief Bài 4.5: Cài đặt bảng băm thăm dò mở với 3 chiến lược (Linear Probing, Quadratic Probing, Double Hashing) hỗ trợ xóa an toàn bằng Tombstone.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 03_open_addressing_probing.cpp -o 03_open_addressing_probing
 */

#include <iostream>
#include <vector>
#include <string>

// =============================================================================
// BẢNG BĂM THĂM DÒ MỞ (OPEN ADDRESSING: LINEAR / QUADRATIC PROBING / DOUBLE HASHING)
// Hỗ trợ xóa an toàn bằng Tombstone (DELETED)
// =============================================================================
class OpenAddressingHashTable {
public:
    enum class ProbingMode { LINEAR, QUADRATIC, DOUBLE_HASHING };

private:
    enum class SlotState { EMPTY, OCCUPIED, DELETED }; // DELETED = Tombstone

    struct Slot {
        int key = 0;
        int value = 0;
        SlotState state = SlotState::EMPTY;
    };

    std::vector<Slot> table;
    int capacity;
    ProbingMode mode;

    int base_hash(int key) const {
        return ((key % capacity) + capacity) % capacity;
    }

    // Hàm băm thứ hai cho Double Hashing: hash2(key) = R - (key % R), với R là số nguyên tố < capacity.
    // Luôn nằm trong [1, R] nên KHÁC 0 (bước nhảy 0 sẽ dò mãi một ô). Khi capacity là số nguyên tố,
    // mọi bước nhảy trong [1, capacity - 1] đều đi qua đủ capacity ô trước khi lặp lại.
    int second_hash(int key) const {
        const int R = largest_prime_below(capacity);
        return R - (((key % R) + R) % R);
    }

    static int largest_prime_below(int n) {
        for (int p = n - 1; p >= 2; --p) {
            bool prime = true;
            for (int d = 2; d * d <= p; ++d) if (p % d == 0) { prime = false; break; }
            if (prime) return p;
        }
        return 1;
    }

    // Công thức bước nhảy ở lần thử thứ step:
    //   Linear:         + step
    //   Quadratic:      + step * step
    //   Double Hashing: + step * hash2(key)   (mỗi khóa có bước nhảy RIÊNG)
    int probe_index(int start_idx, int step, int key) const {
        long long offset;
        if (mode == ProbingMode::LINEAR) offset = step;
        else if (mode == ProbingMode::QUADRATIC) offset = 1LL * step * step;
        else offset = 1LL * step * second_hash(key);
        return static_cast<int>((start_idx + offset) % capacity);
    }

public:
    explicit OpenAddressingHashTable(int cap = 7, ProbingMode m = ProbingMode::LINEAR)
        : table(cap), capacity(cap), mode(m) {}

    bool put(int key, int value) {
        int start_idx = base_hash(key);
        int first_deleted = -1;

        for (int step = 0; step < capacity; ++step) {
            int idx = probe_index(start_idx, step, key);
            if (table[idx].state == SlotState::OCCUPIED && table[idx].key == key) {
                table[idx].value = value;
                return true;
            }
            if (table[idx].state == SlotState::DELETED && first_deleted == -1) {
                first_deleted = idx;
            }
            if (table[idx].state == SlotState::EMPTY) {
                int target = (first_deleted != -1) ? first_deleted : idx;
                table[target] = {key, value, SlotState::OCCUPIED};
                return true;
            }
        }
        if (first_deleted != -1) {
            table[first_deleted] = {key, value, SlotState::OCCUPIED};
            return true;
        }
        return false;
    }

    bool get(int key, int &out_val) const {
        int start_idx = base_hash(key);
        for (int step = 0; step < capacity; ++step) {
            int idx = probe_index(start_idx, step, key);
            if (table[idx].state == SlotState::EMPTY) return false;
            if (table[idx].state == SlotState::OCCUPIED && table[idx].key == key) {
                out_val = table[idx].value;
                return true;
            }
        }
        return false;
    }

    bool remove(int key) {
        int start_idx = base_hash(key);
        for (int step = 0; step < capacity; ++step) {
            int idx = probe_index(start_idx, step, key);
            if (table[idx].state == SlotState::EMPTY) return false;
            if (table[idx].state == SlotState::OCCUPIED && table[idx].key == key) {
                table[idx].state = SlotState::DELETED; // Đánh dấu Tombstone!
                return true;
            }
        }
        return false;
    }

    void print_slots(const char *title) const {
        std::cout << "  " << title << ":\n    ";
        for (int i = 0; i < capacity; ++i) {
            std::cout << "[" << i << ":";
            if (table[i].state == SlotState::EMPTY)         std::cout << "EMPTY";
            else if (table[i].state == SlotState::DELETED)  std::cout << "TOMB";
            else std::cout << table[i].key << "->" << table[i].value;
            std::cout << "] ";
        }
        std::cout << "\n";
    }
};

int main() {
    // Các khóa 10, 17, 24 đều có (key % 7 == 3) -> Đụng độ 100% tại ô số 3!
    std::cout << "=== 1. LINEAR PROBING (+1, +2, +3...) & TOMBSTONE DELETION ===\n";
    OpenAddressingHashTable linear_ht(7, OpenAddressingHashTable::ProbingMode::LINEAR);
    linear_ht.put(10, 100); // Vào ô 3
    linear_ht.put(17, 170); // Đụng ô 3 -> trượt sang ô 4 (+1)
    linear_ht.put(24, 240); // Đụng ô 3, 4 -> trượt sang ô 5 (+2)
    linear_ht.print_slots("Truoc khi xoa 17 (Dinh chum tai 3, 4, 5)");

    linear_ht.remove(17);   // Ô 4 biến thành TOMB (Tombstone)
    linear_ht.print_slots("Sau khi xoa 17 (O 4 la Tombstone)");

    int val = 0;
    std::cout << "  -> Tra cuu 24 (vuot qua Tombstone o 4 de toi o 5): "
              << (linear_ht.get(24, val) ? std::to_string(val) : "Khong thay") << "\n\n";

    std::cout << "=== 2. QUADRATIC PROBING (+1^2, +2^2...) CHONG DINH CHUM ===\n";
    OpenAddressingHashTable quad_ht(7, OpenAddressingHashTable::ProbingMode::QUADRATIC);
    quad_ht.put(10, 100); // Vào ô 3
    quad_ht.put(17, 170); // Đụng ô 3 -> nhảy sang (3 + 1^2) % 7 = ô 4
    quad_ht.put(24, 240); // Đụng ô 3 -> nhảy sang (3 + 2^2) % 7 = ô 0 (Không dính chùm vào ô 5!)
    quad_ht.print_slots("Phan bo Quadratic Probing (O 3, 4 va 0)");

    std::cout << "\n=== 3. DOUBLE HASHING (+1*h2, +2*h2...) CHONG DINH CHUM THU CAP ===\n";
    // Quadratic Probing vẫn bị "dính chùm thứ cấp": mọi khóa cùng ô gốc đi CÙNG một dãy ô 3 -> 4 -> 0 -> ...
    // Double Hashing: bước nhảy phụ thuộc chính khóa, hash2(key) = 5 - (key % 5) với R = 5 (số nguyên tố < 7):
    //   10 -> h2 = 5,  17 -> h2 = 3,  24 -> h2 = 1   => ba khóa đụng ô 3 nhưng tỏa ra ba hướng khác nhau
    OpenAddressingHashTable double_ht(7, OpenAddressingHashTable::ProbingMode::DOUBLE_HASHING);
    double_ht.put(10, 100); // Vào ô 3
    double_ht.put(17, 170); // Đụng ô 3 -> (3 + 1*3) % 7 = ô 6
    double_ht.put(24, 240); // Đụng ô 3 -> (3 + 1*1) % 7 = ô 4
    double_ht.put(31, 310); // 31 % 7 = 3, h2 = 5 - 1 = 4 -> (3 + 4) % 7 = ô 0
    double_ht.print_slots("Phan bo Double Hashing (O 3, 6, 4 va 0)");
    double_ht.remove(17);
    std::cout << "  -> Sau khi xoa 17, tra cuu 31: "
              << (double_ht.get(31, val) ? std::to_string(val) : "Khong thay") << "\n";

    return 0;
}
