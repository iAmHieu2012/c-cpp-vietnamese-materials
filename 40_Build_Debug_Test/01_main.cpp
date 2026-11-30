/**
 * @file 01_main.cpp
 * @brief Bài 7.6: Chương trình chính dùng thư viện thống kê — nhận dãy số từ tham số dòng lệnh, in mean / median / stddev / min / max.
 *
 * Build bằng Make : make && ./stats_app 8 6 9 5 7
 * Build thủ công  : g++ -Wall -Wextra -std=c++17 -g 01_main.cpp 01_stats.cpp -o stats_app
 */

#include "01_stats.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
    std::vector<double> values;
    for (int i = 1; i < argc; ++i) {
        try {
            values.push_back(std::stod(argv[i]));
        } catch (const std::exception &) {
            std::cerr << "Bo qua tham so khong phai so: \"" << argv[i] << "\"\n";
        }
    }
    if (argc == 1) {
        values = {8.5, 6.0, 9.25, 5.5, 7.75}; // Dữ liệu mẫu khi không truyền tham số
        std::cout << "(Khong co tham so, dung du lieu mau)\n";
    }

    try {
        auto [lo, hi] = stats::min_max(values);
        std::cout << std::fixed << std::setprecision(3);
        std::cout << "So phan tu : " << values.size() << "\n"
                  << "Trung binh : " << stats::mean(values) << "\n"
                  << "Trung vi   : " << stats::median(values) << "\n"
                  << "Do lech chuan: " << stats::stddev(values) << "\n"
                  << "Min / Max  : " << lo << " / " << hi << "\n";
    } catch (const std::exception &e) {
        std::cerr << "Loi: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
