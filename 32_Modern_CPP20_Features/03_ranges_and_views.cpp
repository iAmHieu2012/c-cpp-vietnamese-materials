/**
 * @file 03_ranges_and_views.cpp
 * @brief Bài 6.5: C++20 <ranges> — Pipeline lười với toán tử | (views::filter, views::transform, views::take, views::reverse) và std::ranges::sort với Projection.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++20 03_ranges_and_views.cpp -o 03_ranges_and_views
 */

#include <iostream>
#include <ranges>
#include <vector>
#include <string>
#include <algorithm>

struct Developer {
    std::string name;
    int salary;
};

int main() {
    std::cout << "=== 1. RANGES PIPELINE (LAZY EVALUATION - 0 MANG TAM!) ===\n";
    // Bài toán: Từ dãy số ảo 1..999, lọc các số chia hết cho 3, bình phương lên,
    // và chỉ lấy 5 số đầu tiên.
    int filter_checks = 0;
    auto pipeline = std::views::iota(1, 1000)
                  | std::views::filter([&filter_checks](int x) {
                        ++filter_checks;
                        return x % 3 == 0;
                    })
                  | std::views::transform([](int x) { return x * x; })
                  | std::views::take(5);

    std::cout << "  Truoc khi duyet vong lap, so lan goi filter = " << filter_checks << " (chua tinh gi!)\n";
    std::cout << "  5 ket qua dau tien tu Pipeline: ";
    for (int val : pipeline) {
        std::cout << val << " ";
    }
    std::cout << "\n  Sau khi lay du 5 phan tu, tong so lan goi filter = " << filter_checks
              << " / 999 (dung ngay lap tuc!)\n\n";

    std::cout << "=== 2. KET HOP VIEWS::REVERSE + FILTER + TRANSFORM + TAKE ===\n";
    // Từ danh sách điểm số theo thời gian, duyệt ngược từ mới nhất -> cũ nhất,
    // lọc các bài đạt >= 70 điểm, cộng 5 điểm thưởng, lấy 3 bài gần nhất!
    std::vector<int> scores = {45, 82, 60, 91, 74, 55, 88, 96};

    auto recent_top = scores
                    | std::views::reverse
                    | std::views::filter([](int s) { return s >= 70; })
                    | std::views::transform([](int s) { return s + 5; })
                    | std::views::take(3);

    std::cout << "  3 diem dat (>=70) gan nhat sau khi cong thuong +5: ";
    for (int boosted : recent_top) {
        std::cout << boosted << " ";
    }
    std::cout << "\n  Vector scores goc van giu nguyen (0 thay doi)    : ";
    for (int s : scores) {
        std::cout << s << " ";
    }
    std::cout << "\n\n";

    std::cout << "=== 3. STD::RANGES::SORT & FIND VOI PROJECTION (KHONG CAN LAMBDA!) ===\n";
    std::vector<Developer> team = {
        {"Chau", 3100},
        {"An",   2500},
        {"Binh", 4200},
        {"Dung", 3600}
    };

    // Tham số 2: bộ so sánh (std::ranges::greater{}), Tham số 3: Phép chiếu (&Developer::salary)
    std::ranges::sort(team, std::ranges::greater{}, &Developer::salary);
    std::cout << "  Sap xep giam dan theo luong (&Developer::salary):\n";
    for (const auto &dev : team) {
        std::cout << "    - " << dev.name << ": $" << dev.salary << "\n";
    }

    // Dùng mặc định {} (std::ranges::less{}) kết hợp phép chiếu &Developer::name
    std::ranges::sort(team, {}, &Developer::name);
    std::cout << "  Sap xep tang dan theo ten (&Developer::name):\n";
    for (const auto &dev : team) {
        std::cout << "    - " << dev.name << ": $" << dev.salary << "\n";
    }

    // Projection còn hoạt động trên hầu hết thuật toán <ranges> (vd: std::ranges::find)
    if (auto it = std::ranges::find(team, "Binh", &Developer::name); it != team.end()) {
        std::cout << "  Tim thay 'Binh' bang std::ranges::find + Projection: $" << it->salary << "\n";
    }

    return 0;
}
