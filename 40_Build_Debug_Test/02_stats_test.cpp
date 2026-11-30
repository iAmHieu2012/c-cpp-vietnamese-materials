/**
 * @file 02_stats_test.cpp
 * @brief Bài 7.6: Bộ Unit Test bằng GoogleTest cho thư viện thống kê — TEST, EXPECT_EQ / EXPECT_NEAR / EXPECT_THROW, ASSERT vs EXPECT và Test Fixture.
 *
 * Cần cài GoogleTest trước: Ubuntu/Debian: sudo apt install libgtest-dev | Arch: sudo pacman -S gtest | macOS: brew install googletest
 * Build bằng Make : make test
 * Build thủ công  : g++ -Wall -Wextra -std=c++17 02_stats_test.cpp 01_stats.cpp -lgtest -lgtest_main -pthread -o stats_test
 */

#include "01_stats.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

// =============================================================================
// 1. TEST CƠ BẢN: TEST(TênNhóm, TênTest) { ... }
// =============================================================================
TEST(MeanTest, ComputesAverageOfPositiveNumbers) {
    // Arrange (Chuẩn bị) -> Act (Thực thi) -> Assert (Kiểm tra)
    std::vector<double> values = {2.0, 4.0, 6.0};
    double result = stats::mean(values);
    EXPECT_DOUBLE_EQ(result, 4.0); // So sánh số thực có dung sai cực nhỏ (4 ULP)
}

TEST(MeanTest, WorksWithNegativeNumbers) {
    EXPECT_DOUBLE_EQ(stats::mean({-3.0, 3.0, -6.0}), -2.0);
}

TEST(MeanTest, ThrowsOnEmptyInput) {
    // Kiểm tra hàm NÉM ĐÚNG KIỂU ngoại lệ (Bài 3.4)
    EXPECT_THROW(stats::mean({}), std::invalid_argument);
}

// =============================================================================
// 2. NHIỀU TRƯỜNG HỢP BIÊN CHO median()
// =============================================================================
TEST(MedianTest, OddCountReturnsMiddleElement) {
    EXPECT_DOUBLE_EQ(stats::median({9.0, 1.0, 5.0}), 5.0); // Chưa sắp xếp vẫn phải đúng
}

TEST(MedianTest, EvenCountReturnsAverageOfTwoMiddles) {
    EXPECT_DOUBLE_EQ(stats::median({4.0, 1.0, 3.0, 2.0}), 2.5);
}

TEST(MedianTest, SingleElement) {
    EXPECT_DOUBLE_EQ(stats::median({42.0}), 42.0);
}

// =============================================================================
// 3. TEST FIXTURE: Dùng chung dữ liệu chuẩn bị sẵn cho nhiều test
// =============================================================================
class StatsFixture : public ::testing::Test {
protected:
    // Chạy lại trước MỖI test, nên mỗi test nhận một bản dữ liệu mới, độc lập
    void SetUp() override { data = {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0}; }
    std::vector<double> data;
};

TEST_F(StatsFixture, StddevOfKnownDataset) {
    // Bộ dữ liệu kinh điển: mean = 5, độ lệch chuẩn tổng thể = 2
    EXPECT_NEAR(stats::stddev(data), 2.0, 1e-9); // EXPECT_NEAR(thực tế, mong đợi, dung sai)
}

TEST_F(StatsFixture, MinMaxReturnsBothEnds) {
    auto [lo, hi] = stats::min_max(data);
    EXPECT_EQ(lo, 2.0);
    EXPECT_EQ(hi, 9.0);
}

TEST_F(StatsFixture, MedianDoesNotModifyInput) {
    std::vector<double> before = data;
    stats::median(data);
    // ASSERT_* dừng test NGAY nếu sai (dùng khi các dòng sau phụ thuộc vào điều kiện này),
    // còn EXPECT_* ghi nhận lỗi rồi vẫn chạy tiếp để báo được nhiều lỗi cùng lúc.
    ASSERT_EQ(data.size(), before.size());
    EXPECT_EQ(data, before);
}

// Không cần viết main(): thư viện gtest_main (liên kết bằng -lgtest_main) đã có sẵn main()
// tự động chạy mọi TEST và in báo cáo.
