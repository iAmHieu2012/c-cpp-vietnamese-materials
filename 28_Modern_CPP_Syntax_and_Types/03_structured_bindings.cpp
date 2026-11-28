/**
 * @file 03_structured_bindings.cpp
 * @brief Bài 6.1: Structured Bindings (C++17) giải nén struct, std::tuple, std::pair, mảng cố định và duyệt std::map.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 03_structured_bindings.cpp -o 03_structured_bindings
 */

#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <utility>

struct EmployeeRecord {
    int id;
    std::string name;
    double salary;
};

// Trả về std::tuple chứa nhiều giá trị khác kiểu
std::tuple<int, int, double> analyze_scores(const int a[], int n) {
    int min_v = a[0];
    int max_v = a[0];
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] < min_v) min_v = a[i];
        if (a[i] > max_v) max_v = a[i];
        sum += a[i];
    }
    return {min_v, max_v, static_cast<double>(sum) / n};
}

int main() {
    std::cout << "=== 1. GIAI NEN STRUCT (CONST AUTO&) ===\n";
    EmployeeRecord emp{1001, "Nguyen Van An", 2500.0};
    // Dùng const auto& để tránh copy std::string và đảm bảo chỉ đọc
    const auto &[id, full_name, pay] = emp;
    std::cout << "  Unpack Struct : ID=" << id
              << " | Name=" << full_name
              << " | Pay=$" << pay << "\n\n";

    std::cout << "=== 2. GIAI NEN STD::TUPLE ===\n";
    int scores[] = {70, 85, 90, 95, 60};
    auto [min_s, max_s, avg_s] = analyze_scores(scores, 5);
    std::cout << "  Unpack Tuple  : Min=" << min_s
              << " | Max=" << max_s
              << " | Avg=" << avg_s << "\n\n";

    std::cout << "=== 3. GIAI NEN STD::PAIR ===\n";
    std::pair<std::string, int> endpoint{"127.0.0.1", 8080};
    const auto &[host, port_num] = endpoint;
    std::cout << "  Unpack Pair   : Host=" << host << " | Port=" << port_num << "\n\n";

    std::cout << "=== 4. GIAI NEN MANG CO DINH (FIXED-SIZE ARRAY) ===\n";
    int rgb[3] = {255, 128, 64};
    auto [r, g, b] = rgb;
    std::cout << "  Unpack Array  : R=" << r << " | G=" << g << " | B=" << b << "\n\n";

    std::cout << "=== 5. DUYET STD::MAP BANG CONST AUTO &[K, V] ===\n";
    std::map<std::string, int> ports = {{"HTTP", 80}, {"HTTPS", 443}, {"SSH", 22}};
    // try_emplace trả về std::pair<iterator, bool> -> giải nén cực gọn
    auto [it, inserted] = ports.try_emplace("DNS", 53);
    std::cout << "  try_emplace(\"DNS\", 53): inserted=" << (inserted ? "true" : "false")
              << " (" << it->first << ":" << it->second << ")\n";

    std::cout << "  Duyet std::map: ";
    for (const auto &[protocol, port] : ports) {
        std::cout << "[" << protocol << ":" << port << "] ";
    }
    std::cout << "\n";

    return 0;
}
