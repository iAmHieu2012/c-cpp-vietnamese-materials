# =============================================================================
# CMakeLists.txt - Bài 7.6: Cùng dự án như Makefile nhưng mô tả bằng CMake
#
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug      # Bước 1: Cấu hình (sinh Makefile/Ninja vào thư mục build/)
#   cmake --build build                               # Bước 2: Biên dịch
#   ./build/stats_app 8 6 9 5 7
#   ctest --test-dir build --output-on-failure        # Chạy Unit Test (nếu đã cài GoogleTest)
#
#   cmake -S . -B build-asan -DENABLE_SANITIZERS=ON   # Bản có AddressSanitizer + UBSan
#   cmake --build build-asan && ./build-asan/bug_zoo 1
# =============================================================================

cmake_minimum_required(VERSION 3.16)
project(StatsDemo LANGUAGES CXX)

# ---- 1. Chuẩn C++ dùng chung cho mọi target -----------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)        # Dùng -std=c++17 thay vì -std=gnu++17

# Mặc định build Debug (-g) nếu người dùng không chỉ định CMAKE_BUILD_TYPE
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ---- 2. Tùy chọn bật Sanitizer: cmake ... -DENABLE_SANITIZERS=ON ----------------
option(ENABLE_SANITIZERS "Build voi AddressSanitizer + UndefinedBehaviorSanitizer" OFF)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

# ---- 3. Thư viện tĩnh 'stats' từ 01_stats.cpp -----------------------------------
add_library(stats STATIC 01_stats.cpp)
# PUBLIC: target nào liên kết với 'stats' cũng tự động thấy thư mục chứa 01_stats.h
target_include_directories(stats PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(stats PRIVATE -Wall -Wextra)

# ---- 4. Chương trình chính & chương trình chứa lỗi cố ý --------------------------
add_executable(stats_app 01_main.cpp)
target_link_libraries(stats_app PRIVATE stats)
target_compile_options(stats_app PRIVATE -Wall -Wextra)

add_executable(bug_zoo 03_bug_zoo.cpp)
add_executable(find_bugs 04_find_the_bugs.cpp)

# ---- 5. Unit Test với GoogleTest (bỏ qua nếu máy chưa cài) -----------------------
enable_testing()
find_package(GTest)
if(GTest_FOUND)
    add_executable(stats_test 02_stats_test.cpp)
    target_link_libraries(stats_test PRIVATE stats GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(stats_test)   # Đăng ký từng TEST(...) để 'ctest' chạy được
else()
    message(STATUS "Khong tim thay GoogleTest -> bo qua target stats_test")
endif()
