/**
 * @file 01_stats.cpp
 * @brief Bài 7.6: Cài đặt thư viện thống kê (mean, median, stddev, min_max) có kiểm tra đầu vào bằng ngoại lệ.
 *
 * Build bằng Make : make
 * Build thủ công  : g++ -Wall -Wextra -std=c++17 -g 01_main.cpp 01_stats.cpp -o stats_app
 */

#include "01_stats.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <string>

namespace stats {

namespace {
void require_not_empty(const std::vector<double> &values, const char *func_name) {
    if (values.empty()) {
        throw std::invalid_argument(std::string(func_name) + ": day so rong");
    }
}
} // namespace

double mean(const std::vector<double> &values) {
    require_not_empty(values, "mean");
    // Truyền 0.0 (double) làm giá trị khởi đầu, không phải 0 (int), xem cạm bẫy ở Bài 5.4
    double sum = std::accumulate(values.begin(), values.end(), 0.0);
    return sum / static_cast<double>(values.size());
}

double median(std::vector<double> values) {
    require_not_empty(values, "median");
    std::sort(values.begin(), values.end());
    size_t n = values.size();
    if (n % 2 == 1) return values[n / 2];
    return (values[n / 2 - 1] + values[n / 2]) / 2.0;
}

double stddev(const std::vector<double> &values) {
    double m = mean(values); // mean() đã tự kiểm tra dãy rỗng
    double sq_sum = 0.0;
    for (double v : values) sq_sum += (v - m) * (v - m);
    return std::sqrt(sq_sum / static_cast<double>(values.size()));
}

std::pair<double, double> min_max(const std::vector<double> &values) {
    require_not_empty(values, "min_max");
    auto [lo, hi] = std::minmax_element(values.begin(), values.end());
    return {*lo, *hi};
}

} // namespace stats
