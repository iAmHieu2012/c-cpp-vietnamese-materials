# Bài 7.6: Hệ Sinh Thái Công Cụ (Build với Make & CMake, Debug với GDB, Sanitizers & Valgrind, Unit Test với GoogleTest)

Tài liệu hướng dẫn bộ công cụ mà mọi dự án C/C++ chuyên nghiệp đều dùng hằng ngày: tự động hóa biên dịch nhiều file bằng **Make** và **CMake**, tìm lỗi crash bằng trình gỡ lỗi **GDB**, phát hiện lỗi bộ nhớ và Undefined Behavior bằng **AddressSanitizer / UndefinedBehaviorSanitizer** và **Valgrind**, và bảo vệ code khỏi lỗi tái phát bằng **Unit Test với GoogleTest**.

---

## 1. Bức Tranh Tổng Quan

| Công cụ | Giải quyết vấn đề gì? | Khi nào dùng? |
| :--- | :--- | :--- |
| **Make** (`Makefile`) | Gõ lệnh `g++` dài cho hàng chục file rất mệt, và chỉ muốn **dịch lại file vừa sửa**. | Dự án nhỏ/vừa trên Linux/macOS. |
| **CMake** (`CMakeLists.txt`) | Mỗi hệ điều hành / IDE một kiểu build (Makefile, Ninja, Visual Studio, Xcode). | **Chuẩn công nghiệp** cho mọi dự án C++ đa nền tảng. |
| **GDB** | Chương trình **crash** (Segmentation Fault) hoặc chạy sai mà không biết vì sao. | Dừng chương trình tại dòng bất kỳ, xem giá trị biến, xem Call Stack. |
| **Sanitizers** (`-fsanitize=...`) | Lỗi bộ nhớ và UB **chạy "bình thường" mà không báo gì** (Bài 1.2, 2.1, 2.2). | Bật thường xuyên khi phát triển và khi chạy Unit Test. |
| **Valgrind** | Như Sanitizer nhưng **không cần biên dịch lại** (chạy trên máy ảo). | Khi không biên dịch lại được, hoặc cần kiểm tra file thực thi có sẵn. |
| **GoogleTest** | Sửa chỗ này lại làm hỏng chỗ khác mà không ai biết. | Viết test cho mọi hàm quan trọng, chạy lại sau **mỗi lần sửa code**. |

Toàn bộ bài thực hành dùng chung một dự án nhỏ: thư viện thống kê `01_stats.h` / `01_stats.cpp`, chương trình `01_main.cpp`, bộ test `02_stats_test.cpp`, cùng 2 chương trình **cố ý chứa lỗi** (`03_bug_zoo.cpp`, `04_find_the_bugs.cpp`) để luyện dùng công cụ.

---

## 2. Tự Động Hóa Biên Dịch Với Make

### 2.1. Vì sao cần Make?

Ở Bài 1.5 ta đã thấy chương trình nhiều file được dịch riêng từng file `.cpp` thành `.o` rồi mới liên kết. **Make** đọc file `Makefile` mô tả **target nào phụ thuộc vào file nào**, rồi chỉ chạy lại những lệnh có file nguồn **mới hơn** target. Sửa 1 file trong dự án 500 file thì chỉ dịch lại đúng 1 file đó.

### 2.2. Giải phẫu một quy tắc (Rule)

```makefile
# target: các_file_phụ_thuộc (prerequisites)
# <TAB>lệnh để tạo ra target (recipe)
stats_app: 01_main.o 01_stats.o
    g++ -std=c++17 -g 01_main.o 01_stats.o -o stats_app
```

* **Dòng lệnh phải thụt lề bằng 1 phím TAB**, không phải dấu cách (sai sẽ báo lỗi `missing separator`).
* Make kiểm tra: nếu `stats_app` chưa tồn tại, hoặc `01_main.o` / `01_stats.o` **mới hơn** `stats_app`, thì mới chạy lệnh. Ngược lại báo `'stats_app' is up to date`.

### 2.3. Biến, biến tự động & quy tắc mẫu (rút gọn từ `Makefile` của bài)

```makefile
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -O0
DEPFLAGS := -MMD -MP                 # Tự sinh file .d ghi lại các header mà mỗi .cpp include

stats_app: 01_main.o 01_stats.o
    $(CXX) $(CXXFLAGS) $^ -o $@      # $^ = mọi file phụ thuộc, $@ = tên target

%.o: %.cpp                           # Quy tắc mẫu: cách biến MỌI file .cpp thành .o
    $(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@    # $< = file phụ thuộc đầu tiên

.PHONY: clean                        # 'clean' là tên lệnh, không phải tên file
clean:
    rm -f *.o *.d stats_app

-include $(wildcard *.d)             # Sửa 01_stats.h -> mọi .cpp include nó được dịch lại
```

| Lệnh | Tác dụng |
| :--- | :--- |
| `make` | Build target đầu tiên trong file (`all` → `stats_app`). |
| `make run` / `make test` | Build rồi chạy chương trình / bộ Unit Test. |
| `make -j4` | Biên dịch song song tối đa 4 file cùng lúc (nhanh hơn nhiều trên máy nhiều nhân). |
| `make clean` | Xóa mọi file sinh ra để build lại từ đầu. |

---

## 3. CMake — Chuẩn Build Đa Nền Tảng

**CMake không tự biên dịch**, mà là **bộ sinh hệ thống build** (Build System Generator): từ 1 file `CMakeLists.txt`, nó sinh ra `Makefile` (Linux), `Ninja`, hoặc project **Visual Studio** / **Xcode**. Hầu hết thư viện C++ mã nguồn mở và IDE (CLion, VS Code, Visual Studio) đều dùng CMake.

### 3.1. Các lệnh cốt lõi trong `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.16)
project(StatsDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)              # Tương đương -std=c++17 cho mọi target
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(stats STATIC 01_stats.cpp)  # Thư viện tĩnh
target_include_directories(stats PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(stats_app 01_main.cpp)   # Chương trình chạy được
target_link_libraries(stats_app PRIVATE stats)

find_package(GTest)                     # Tìm GoogleTest đã cài trên máy
if(GTest_FOUND)
    add_executable(stats_test 02_stats_test.cpp)
    target_link_libraries(stats_test PRIVATE stats GTest::gtest_main)
endif()
```

* **Tư duy "target":** Mỗi `add_library` / `add_executable` tạo một **target**, rồi cấu hình riêng cho target đó bằng các lệnh `target_...`. Từ khóa **`PUBLIC`** nghĩa là thiết lập được truyền tiếp cho target nào liên kết với nó, còn **`PRIVATE`** chỉ áp dụng cho chính nó.

### 3.2. Quy trình build "Out-of-source" (không làm bẩn thư mục mã nguồn)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug   # 1. Cấu hình: sinh file build vào thư mục build/
cmake --build build -j4                        # 2. Biên dịch (tự gọi make/ninja bên dưới)
./build/stats_app 8 6 9 5 7                    # 3. Chạy
ctest --test-dir build --output-on-failure     # 4. Chạy Unit Test
```

| `CMAKE_BUILD_TYPE` | Cờ tương ứng (GCC) | Khi nào dùng |
| :--- | :--- | :--- |
| `Debug` | `-g` (không tối ưu) | Khi đang viết code và gỡ lỗi bằng GDB. |
| `Release` | `-O3 -DNDEBUG` | Bản phát hành cho người dùng (nhanh nhất, `assert` bị tắt). |
| `RelWithDebInfo` | `-O2 -g -DNDEBUG` | Đo hiệu năng hoặc debug lỗi chỉ xuất hiện khi bật tối ưu. |

---

## 4. Gỡ Lỗi Với GDB (GNU Debugger)

### 4.1. Chuẩn bị: Biên dịch với `-g -O0`

* **`-g`** nhúng thông tin gỡ lỗi (tên biến, số dòng) vào file thực thi.
* **`-O0`** tắt tối ưu, để code máy khớp từng dòng với mã nguồn. Ở `-O2`, GDB hay báo `<optimized out>` vì biến bị trình biên dịch loại bỏ.

### 4.2. Bảng lệnh GDB thường dùng

| Lệnh (viết tắt) | Tác dụng |
| :--- | :--- |
| `gdb -q --args ./bug_zoo 5` | Mở GDB với chương trình và tham số dòng lệnh. |
| `run` (`r`) | Chạy chương trình từ đầu. |
| `break print_gpa` / `break 03_bug_zoo.cpp:70` (`b`) | Đặt điểm dừng (Breakpoint) tại hàm hoặc tại dòng. |
| `next` (`n`) | Chạy dòng tiếp theo, **không** đi vào bên trong hàm được gọi. |
| `step` (`s`) | Chạy dòng tiếp theo, **đi vào** bên trong hàm được gọi. |
| `finish` | Chạy cho tới khi hàm hiện tại `return`. |
| `continue` (`c`) | Chạy tiếp tới breakpoint kế tiếp. |
| `print x` (`p`) / `info locals` | In giá trị một biến / mọi biến cục bộ. |
| `backtrace` (`bt`) | In **Call Stack**: chuỗi hàm đã gọi dẫn tới vị trí hiện tại (Bài 1.4). |
| `frame 1` (`f 1`) | Nhảy lên khung hàm gọi để xem biến của hàm đó. |
| `watch total` | Dừng mỗi khi giá trị biến `total` thay đổi. |
| `quit` (`q`) | Thoát GDB. |

### 4.3. Ví dụ thật: Tìm nguyên nhân Segmentation Fault

```text
$ gdb -q --args ./bug_zoo 5
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
0x...5ed in print_gpa (student=0x0) at 03_bug_zoo.cpp:70        <-- Crash tại dòng 70, student = nullptr!
(gdb) backtrace
#0  print_gpa (student=0x0) at 03_bug_zoo.cpp:70
#1  bug_null_deref () at 03_bug_zoo.cpp:75                      <-- Ai truyền nullptr vào?
#2  main (argc=2, argv=...) at 03_bug_zoo.cpp:94
(gdb) frame 1
#1  bug_null_deref () at 03_bug_zoo.cpp:75
75          print_gpa(find_student("Binh"));                     <-- find_student("Binh") trả về nullptr
```

---

## 5. Phát Hiện Lỗi Bộ Nhớ & UB: Sanitizers và Valgrind

### 5.1. Vấn đề: Lỗi bộ nhớ thường IM LẶNG

Chạy `03_bug_zoo.cpp` bình thường, cả 4 lỗi đầu đều in ra `Chuong trinh ket thuc "binh thuong"`: ghi vượt mảng, đọc vùng nhớ đã `delete` (in ra số rác `1481552650`), rò rỉ bộ nhớ, tràn số có dấu. Chương trình không hề crash, nên lỗi có thể nằm im hàng tháng rồi mới bùng phát ở máy khách hàng.

### 5.2. AddressSanitizer (ASan) & UndefinedBehaviorSanitizer (UBSan)

Thêm cờ khi biên dịch, trình biên dịch sẽ chèn thêm mã kiểm tra vào chương trình:

```bash
g++ -std=c++17 -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 03_bug_zoo.cpp -o bug_zoo_asan
```

| Lỗi trong `03_bug_zoo.cpp` | Chạy thường | Báo cáo của Sanitizer |
| :--- | :--- | :--- |
| `1` Ghi `scores[5]` với mảng 5 phần tử | Im lặng | `ERROR: AddressSanitizer: heap-buffer-overflow ... 03_bug_zoo.cpp:25` |
| `2` Đọc `*p` sau `delete p` | In số rác | `ERROR: AddressSanitizer: heap-use-after-free ... 03_bug_zoo.cpp:35` |
| `3` Quên `delete[]` | Im lặng | `ERROR: LeakSanitizer: detected memory leaks ... in bug_memory_leak() 03_bug_zoo.cpp:41` |
| `4` `INT_MAX + 1` | In `-2147483648` | `runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'` |

* **Cách đọc báo cáo:** Tìm **dòng `#0` đầu tiên trỏ vào file của bạn**, đó là nơi xảy ra lỗi. Các dòng `#1`, `#2`... là Call Stack dẫn tới đó. ASan còn in thêm *"allocated by thread T0 here"* cho biết vùng nhớ được cấp phát ở dòng nào.
* **Chi phí:** Chương trình chậm khoảng **2 lần** và tốn thêm RAM, nên chỉ bật khi phát triển và kiểm thử, không bật ở bản phát hành.
* **ASan dừng ngay ở lỗi đầu tiên.** Sửa xong lỗi đó, chạy lại thì mới thấy lỗi tiếp theo.

### 5.3. Valgrind (Memcheck)

```bash
g++ -std=c++17 -g -O0 03_bug_zoo.cpp -o bug_zoo          # Biên dịch thường, KHÔNG dùng -fsanitize
valgrind --leak-check=full ./bug_zoo 3
```

| Tiêu chí | Sanitizers (ASan / UBSan) | Valgrind (Memcheck) |
| :--- | :--- | :--- |
| Cần biên dịch lại? | **Có** (thêm `-fsanitize=...`) | **Không**, chạy được cả file thực thi có sẵn |
| Tốc độ | Chậm ~**2 lần** | Chậm ~**20–50 lần** |
| Phát hiện UB (tràn số, dịch bit sai) | **Có** (UBSan) | Không |
| Nền tảng | GCC / Clang trên Linux, macOS (MSVC có ASan) | Linux (và một phần macOS) |

> **Lưu ý:** Không chạy Valgrind trên chương trình đã biên dịch với `-fsanitize=address`, vì hai công cụ xung đột với nhau. Mỗi lần chỉ dùng một.

---

## 6. Unit Test Với GoogleTest

### 6.1. Cài đặt & cấu trúc một bài test

```bash
sudo apt install libgtest-dev     # Ubuntu / Debian
sudo pacman -S gtest              # Arch Linux
brew install googletest           # macOS
```

```cpp
#include <gtest/gtest.h>
#include "01_stats.h"

TEST(MeanTest, ComputesAverageOfPositiveNumbers) {   // TEST(Tên nhóm, Tên bài test)
    std::vector<double> values = {2.0, 4.0, 6.0};    // Arrange: Chuẩn bị dữ liệu
    double result = stats::mean(values);             // Act:     Gọi hàm cần kiểm tra
    EXPECT_DOUBLE_EQ(result, 4.0);                   // Assert:  Kiểm tra kết quả
}

TEST(MeanTest, ThrowsOnEmptyInput) {
    EXPECT_THROW(stats::mean({}), std::invalid_argument);   // Kiểm tra ném đúng ngoại lệ (Bài 3.4)
}
```

### 6.2. Các macro kiểm tra thường dùng

| Macro | Kiểm tra điều gì |
| :--- | :--- |
| `EXPECT_EQ(a, b)` / `EXPECT_NE(a, b)` | `a == b` / `a != b` (số nguyên, chuỗi, `vector`...). |
| `EXPECT_TRUE(cond)` / `EXPECT_FALSE(cond)` | Điều kiện đúng / sai. |
| `EXPECT_DOUBLE_EQ(a, b)` | Hai số thực bằng nhau với sai số cực nhỏ. **Không dùng `EXPECT_EQ` cho số thực** (Bài 1.2). |
| `EXPECT_NEAR(a, b, eps)` | `\|a - b\| <= eps` với dung sai tự chọn. |
| `EXPECT_THROW(stmt, ExceptionType)` / `EXPECT_NO_THROW(stmt)` | Câu lệnh có ném đúng kiểu ngoại lệ / không ném. |

* **`EXPECT_*` vs `ASSERT_*`:** `EXPECT_*` ghi nhận lỗi rồi **chạy tiếp** phần còn lại của test (báo được nhiều lỗi cùng lúc). `ASSERT_*` **dừng ngay** test hiện tại. Dùng `ASSERT_*` khi các dòng phía sau phụ thuộc vào điều kiện đó (ví dụ `ASSERT_EQ(v.size(), 3)` trước khi truy cập `v[2]`).
* **Test Fixture (`TEST_F`):** Tạo lớp kế thừa `::testing::Test` có hàm `SetUp()` chuẩn bị dữ liệu dùng chung. `SetUp()` chạy lại trước **mỗi** test, nên các test luôn độc lập với nhau.
* **Biên dịch:** Liên kết thêm `-lgtest -lgtest_main -pthread`. Thư viện `gtest_main` đã có sẵn hàm `main()` tự chạy mọi test, bạn không cần viết `main()`.

```text
$ make test
[==========] Running 9 tests from 3 test suites.
[ RUN      ] MeanTest.ComputesAverageOfPositiveNumbers
[       OK ] MeanTest.ComputesAverageOfPositiveNumbers (0 ms)
...
[  PASSED  ] 9 tests.
```

---

## 7. Bài Tập Thực Hành: Săn Lỗi Trong `04_find_the_bugs.cpp`

Chương trình thống kê lượt xem video bài giảng này **chạy không crash** và in ra kết quả trông có vẻ hợp lý, nhưng chứa **3 lỗi ẩn**. Hãy:

1. Chạy bình thường và quan sát: có con số nào vô lý không?
2. Biên dịch với `-fsanitize=address,undefined` (hoặc `make asan`), chạy `./find_bugs_asan`, đọc báo cáo và sửa **từng lỗi một** (ASan dừng ở lỗi đầu tiên, sửa xong chạy lại để thấy lỗi tiếp theo).
3. Khi Sanitizer không còn báo gì, viết thêm 1 bài Unit Test cho hàm `max_points` để lỗi không tái phát.

**Gợi ý** (chỉ đọc sau khi đã tự thử):

* **Lỗi 1:** `Tong luot xem` ra số **âm**, vì tổng 5 lớp (~2.35 tỷ) vượt `INT_MAX` và gây tràn số có dấu. UBSan báo `signed integer overflow` ở dòng 17. Cách sửa: dùng `long long` cho biến tổng và kiểu trả về.
* **Lỗi 2:** Vòng lặp `for (int i = 1; i <= n; ++i)` trong `max_points` đọc vượt mảng 1 phần tử (`heap-buffer-overflow` ở dòng 25). Cách sửa: `i < n`.
* **Lỗi 3:** Hàm `report` `return` sớm khi `n > 3` mà quên `delete[] points` (`LeakSanitizer: 20 byte(s) leaked`). Cách sửa: `delete[]` trước khi `return`, hoặc tốt hơn là dùng `std::vector<int>` (RAII, Bài 6.3) để không bao giờ phải nhớ `delete`.

---

## 8. Danh Sách File Thực Hành & Lệnh Biên Dịch

* `01_stats.h`, `01_stats.cpp`: Thư viện thống kê (`mean`, `median`, `stddev`, `min_max`) có kiểm tra dãy rỗng bằng ngoại lệ.
* `01_main.cpp`: Chương trình chính nhận dãy số từ tham số dòng lệnh và in kết quả thống kê.
* `02_stats_test.cpp`: 9 Unit Test bằng GoogleTest (`TEST`, `TEST_F`, `EXPECT_DOUBLE_EQ`, `EXPECT_NEAR`, `EXPECT_THROW`, `ASSERT_EQ`).
* `03_bug_zoo.cpp`: 5 lỗi cố ý (Heap Overflow, Use-After-Free, Memory Leak, Signed Overflow, Null Dereference) để luyện ASan, UBSan, Valgrind và GDB.
* `04_find_the_bugs.cpp`: Bài tập săn 3 lỗi ẩn (gợi ý ở mục 7).
* `Makefile`, `CMakeLists.txt`: Hai cách build cùng một dự án *(hai file này không hiện trong trình xem code của trang web, hãy mở trực tiếp trong thư mục bài học)*.

**Lệnh biên dịch và khởi chạy trên Terminal:**

```bash
# ---- Cách 1: Dùng Make ----
make                 # Build stats_app
make run             # Chạy với dữ liệu mẫu: ./stats_app 8 6 9 5 7
make test            # Build và chạy Unit Test (cần cài GoogleTest)
make asan            # Build bug_zoo_asan và find_bugs_asan
./bug_zoo_asan 1     # Thử lần lượt 1 -> 4
make clean

# ---- Cách 2: Dùng CMake ----
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j4
./build/stats_app 8 6 9 5 7
ctest --test-dir build --output-on-failure

# ---- Gỡ lỗi crash (lỗi số 5) bằng GDB ----
g++ -std=c++17 -g -O0 03_bug_zoo.cpp -o bug_zoo
gdb -q --args ./bug_zoo 5        # Trong GDB gõ: run, backtrace, frame 1, print student, quit

# ---- Kiểm tra rò rỉ bằng Valgrind (biên dịch thường, không -fsanitize) ----
valgrind --leak-check=full ./bug_zoo 3

# ---- Bài tập săn lỗi ----
g++ -Wall -Wextra -std=c++17 -g -O0 04_find_the_bugs.cpp -o find_bugs
./find_bugs
g++ -std=c++17 -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer 04_find_the_bugs.cpp -o find_bugs_asan
./find_bugs_asan
```
