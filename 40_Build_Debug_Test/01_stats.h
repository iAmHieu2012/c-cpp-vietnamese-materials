/**
 * @file 01_stats.h
 * @brief Bài 7.6: Header của thư viện thống kê nhỏ (mean, median, stddev, min_max) — được dùng chung bởi chương trình chính và bộ Unit Test.
 *
 * Build bằng Make : make            (xem Makefile)
 * Build bằng CMake: cmake -S . -B build && cmake --build build   (xem CMakeLists.txt)
 */

#pragma once

#include <utility>
#include <vector>

namespace stats {

// Trung bình cộng. Ném std::invalid_argument nếu dãy rỗng.
double mean(const std::vector<double> &values);

// Trung vị (nhận bản sao để được phép sắp xếp). Ném std::invalid_argument nếu dãy rỗng.
double median(std::vector<double> values);

// Độ lệch chuẩn tổng thể (Population Standard Deviation). Ném std::invalid_argument nếu dãy rỗng.
double stddev(const std::vector<double> &values);

// Cặp {nhỏ nhất, lớn nhất}. Ném std::invalid_argument nếu dãy rỗng.
std::pair<double, double> min_max(const std::vector<double> &values);

} // namespace stats
