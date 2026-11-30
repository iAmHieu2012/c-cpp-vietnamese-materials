# =============================================================================
# Makefile - Bài 7.6: Build chương trình thống kê, Unit Test và các bản Debug/Sanitizer
#
#   make            # Build stats_app (bản Debug, có -g)
#   make run        # Build rồi chạy stats_app với dữ liệu mẫu
#   make test       # Build và chạy bộ Unit Test GoogleTest (cần cài gtest)
#   make asan       # Build bug_zoo và find_bugs với AddressSanitizer + UBSan
#   make release    # Build lại stats_app ở chế độ tối ưu -O2
#   make clean      # Xóa toàn bộ file sinh ra
#   make -j4        # Biên dịch song song 4 file cùng lúc
#
# LƯU Ý: Mỗi dòng lệnh (recipe) bên dưới tên target BẮT BUỘC thụt lề bằng 1 phím TAB,
# không phải dấu cách. Sai chỗ này Make báo lỗi "missing separator".
# =============================================================================

# ---- 1. Biến (Variables) ------------------------------------------------------
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -O0
# -MMD -MP: tự sinh file .d ghi lại mỗi .cpp phụ thuộc header nào,
# nhờ đó sửa 01_stats.h thì mọi file .cpp include nó đều được biên dịch lại.
DEPFLAGS := -MMD -MP
SANFLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer
GTEST_LIBS := -lgtest -lgtest_main -pthread

LIB_SRCS := 01_stats.cpp
# Thay đuôi .cpp -> .o: 01_stats.cpp -> 01_stats.o
LIB_OBJS := $(LIB_SRCS:.cpp=.o)

# ---- 2. Target mặc định (target đầu tiên trong file) --------------------------
all: stats_app

# Cú pháp:  target: các_file_phụ_thuộc
#           <TAB>lệnh_để_tạo_target
# Make chỉ chạy lại lệnh khi target CHƯA tồn tại hoặc CŨ HƠN một file phụ thuộc.
stats_app: 01_main.o $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

stats_test: 02_stats_test.o $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) $^ $(GTEST_LIBS) -o $@

# ---- 3. Quy tắc mẫu (Pattern Rule): cách biến MỌI file .cpp thành .o ------------
# $@ = tên target (vd 01_main.o) | $< = file phụ thuộc đầu tiên (vd 01_main.cpp)
# $^ = toàn bộ file phụ thuộc
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

# ---- 4. Các target tiện ích ----------------------------------------------------
run: stats_app
	./stats_app 8 6 9 5 7

test: stats_test
	./stats_test

# Bản có Sanitizer biên dịch thẳng từ .cpp (không dùng lại .o thường vì khác cờ)
asan: bug_zoo_asan find_bugs_asan

bug_zoo_asan: 03_bug_zoo.cpp
	$(CXX) -std=c++17 -g -O0 $(SANFLAGS) $< -o $@

find_bugs_asan: 04_find_the_bugs.cpp
	$(CXX) -std=c++17 -g -O0 $(SANFLAGS) $< -o $@

release: clean
	$(MAKE) CXXFLAGS="-std=c++17 -Wall -Wextra -O2 -DNDEBUG" stats_app

clean:
	rm -f *.o *.d stats_app stats_test bug_zoo bug_zoo_asan find_bugs find_bugs_asan

# .PHONY: các target này là "tên lệnh", không phải tên file cần tạo ra
.PHONY: all run test asan release clean

# Nạp các file .d đã sinh ra (dấu '-' : bỏ qua nếu chưa có file nào)
-include $(wildcard *.d)
