# Bài 1.5: Chương Trình Nhiều File, Namespace & Bộ Tiền Xử Lý (Header, `extern`, Linkage, Macro)

Tài liệu tổng hợp cách tổ chức một chương trình C/C++ thành **nhiều file** (`.h` + `.cpp`), cơ chế **biên dịch riêng lẻ rồi liên kết**, quy tắc **Header Guard**, **liên kết ngoài / nội bộ** (`extern`, `static`, namespace ẩn danh), **Quy tắc Một Định Nghĩa (ODR)**, cách dùng **`namespace`** chống đụng độ tên, và các cạm bẫy của **Macro** trong Bộ tiền xử lý.

---

## 1. Tại Sao Phải Tách Chương Trình Thành Nhiều File?

Khi chương trình dài hàng nghìn dòng, để chung trong 1 file `main.cpp` sẽ khó đọc, khó làm việc nhóm, và mỗi lần sửa 1 dòng lại phải biên dịch lại toàn bộ. C/C++ giải quyết bằng cách chia thành nhiều **Đơn vị biên dịch (Translation Unit)**: mỗi file `.cpp` (cùng các header nó `#include`) được biên dịch **độc lập** thành 1 file `.o`, sau đó **Linker** mới ghép tất cả lại (xem lại 4 giai đoạn biên dịch ở Bài 1.1):

```text
  01_math_utils.h  (Chỉ KHAI BÁO: "có hàm gcd nhận 2 số long long")
        │ #include                         │ #include
        ▼                                  ▼
  01_main.cpp ──(g++ -c)──► 01_main.o    01_math_utils.cpp ──(g++ -c)──► 01_math_utils.o
  (Gọi gcd)                 (gcd = ???)  (ĐỊNH NGHĨA thân hàm gcd)      (gcd = mã máy thật)
                                 │                                          │
                                 └───────────────► LINKER ◄─────────────────┘
                                                      │  Nối lời gọi gcd trong main.o
                                                      ▼  với mã máy của gcd trong math_utils.o
                                                  01_main (File thực thi)
```

* **Ưu điểm lớn nhất:** Sửa `01_math_utils.cpp` thì chỉ cần biên dịch lại đúng file đó rồi liên kết lại, không phải dịch lại `01_main.cpp`. Với dự án hàng trăm file, điều này tiết kiệm rất nhiều thời gian (công cụ **Make / CMake** ở Bài 7.6 tự động hóa việc này).

---

## 2. File Header (`.h`) vs File Source (`.cpp`)

### 2.1. Cái gì đặt ở đâu?

| Thành phần | Đặt trong Header (`.h`) | Đặt trong Source (`.cpp`) |
| :--- | :---: | :---: |
| Khai báo hàm (Prototype): `long long gcd(long long, long long);` | **Có** | — |
| Thân hàm thông thường: `long long gcd(...) { ... }` | **Không** *(lỗi `multiple definition`)* | **Có** |
| Khai báo biến dùng chung: `extern int g_count;` | **Có** | — |
| Định nghĩa biến toàn cục: `int g_count = 0;` | **Không** *(lỗi `multiple definition`)* | **Có** *(đúng 1 lần)* |
| Hàm `inline`, hằng `constexpr`, `struct` / `class`, Template | **Có** | — |
| Hàm / biến chỉ dùng nội bộ (`static`, namespace ẩn danh) | — | **Có** |
| `using namespace std;` | **TUYỆT ĐỐI KHÔNG** | Được (nhưng nên hạn chế) |

* **`#include "..."` vs `#include <...>`:** Dấu ngoặc kép `"01_math_utils.h"` tìm header **trong thư mục dự án trước**, còn ngoặc nhọn `<iostream>` chỉ tìm trong **thư mục thư viện hệ thống**.

### 2.2. Header Guard — Chống `#include` lặp

`#include` chỉ là **copy-paste văn bản** (Bài 1.1). Nếu `main.cpp` include `a.h` và `b.h`, mà `b.h` lại include `a.h`, thì nội dung `a.h` bị dán 2 lần $\rightarrow$ lỗi **`redefinition`**. Luôn bọc mọi header bằng 1 trong 2 cách:

```cpp
// Cách 1: Header Guard chuẩn (chạy trên MỌI trình biên dịch)
#ifndef MATH_UTILS_H
#define MATH_UTILS_H
    // ... nội dung header ...
#endif

// Cách 2: Ngắn gọn, không thuộc chuẩn nhưng GCC / Clang / MSVC đều hỗ trợ
#pragma once
```

---

## 3. Liên Kết (Linkage), `extern`, `static` & Quy Tắc Một Định Nghĩa (ODR)

### 3.1. Liên kết ngoài vs Liên kết nội bộ

| Loại liên kết | Cách tạo | File khác dùng được không? | Ví dụ |
| :--- | :--- | :---: | :--- |
| **Liên kết ngoài** *(External Linkage)* | Mặc định của hàm và biến toàn cục | **Được** (qua khai báo trong header) | `long long gcd(...)`, `int g_call_count = 0;` |
| **Liên kết nội bộ** *(Internal Linkage)* | Thêm `static` trước hàm/biến toàn cục (kiểu C), hoặc đặt trong **`namespace { ... }` ẩn danh** (kiểu C++) | **Không** — mỗi file có bản riêng, trùng tên cũng không sao | `namespace { void count_call(); }` |

> **Lưu ý:** Từ khóa `static` có **2 nghĩa khác nhau** tùy vị trí: trước biến/hàm **toàn cục** thì nghĩa là *"liên kết nội bộ"*, còn trước biến **cục bộ trong hàm** thì nghĩa là *"giữ giá trị giữa các lần gọi"* (Bài 1.4).

### 3.2. Dùng chung 1 biến toàn cục giữa nhiều file bằng `extern`

```cpp
// 01_math_utils.h — KHAI BÁO (không cấp phát bộ nhớ):
extern int g_call_count;

// 01_math_utils.cpp — ĐỊNH NGHĨA (cấp phát bộ nhớ, đúng 1 lần duy nhất):
int g_call_count = 0;

// 01_main.cpp — chỉ cần #include "01_math_utils.h" là đọc/ghi được g_call_count
```

### 3.3. Quy tắc Một Định Nghĩa (ODR) & Hai lỗi Linker kinh điển

**ODR (One Definition Rule):** Mỗi hàm / biến có liên kết ngoài có thể được **khai báo nhiều lần**, nhưng chỉ được **định nghĩa đúng 1 lần** trong toàn bộ chương trình (trừ hàm `inline`, Template và `class`, được định nghĩa giống hệt nhau ở nhiều file).

| Thông báo lỗi của Linker | Nguyên nhân | Cách sửa |
| :--- | :--- | :--- |
| **`undefined reference to 'gcd'`** | Có khai báo nhưng **không có định nghĩa** nào được đưa vào lúc liên kết (quên viết thân hàm, hoặc quên thêm `01_math_utils.cpp` vào lệnh `g++`). | Viết thân hàm, và liệt kê **đủ mọi file `.cpp`** trong lệnh biên dịch. |
| **`multiple definition of 'gcd'`** | Có **từ 2 định nghĩa trở lên**, thường do viết thân hàm hoặc `int x = 0;` ngay trong file `.h` rồi `#include` vào 2 file `.cpp`. | Header chỉ để khai báo (hoặc đánh dấu `inline`); định nghĩa chuyển vào `.cpp`. |

---

## 4. Không Gian Tên (`namespace`)

Khi ghép nhiều thư viện, rất dễ có 2 hàm trùng tên (ví dụ cả thư viện âm thanh và đồ họa đều có `init()`). `namespace` gom tên vào từng "họ" riêng để không đụng độ:

| Cú pháp | Ý nghĩa | Ví dụ |
| :--- | :--- | :--- |
| `namespace audio { void init(); }` | Định nghĩa không gian tên. | Gọi bằng `audio::init();` |
| `namespace a::b::c { ... }` *(C++17)* | Viết gọn các namespace lồng nhau. | `company::project::v2::version()` |
| `namespace cur = company::project::v2;` | Bí danh (alias) cho namespace dài. | `cur::version()` |
| `using audio::init;` | **Using-declaration:** chỉ kéo **đúng 1 tên** vào phạm vi hiện tại. | Sau đó gọi `init();` |
| `using namespace audio;` | **Using-directive:** kéo **toàn bộ tên** vào phạm vi hiện tại. | Dễ gây lỗi `ambiguous` nếu 2 namespace có tên trùng. |
| `::volume` | Gọi đích danh tên ở **Global Namespace** (không thuộc namespace nào). | Phân biệt với `audio::volume` |
| `namespace { ... }` | **Namespace ẩn danh:** mọi tên bên trong có liên kết nội bộ. | Thay cho `static` toàn cục kiểu C |

* **Vì sao tuyệt đối không viết `using namespace std;` trong header?** Vì mọi file `#include` header đó sẽ bị **kéo cả nghìn tên** của `std` (`count`, `distance`, `max`, `size`...) vào phạm vi toàn cục mà không hề hay biết, dễ đụng độ với tên do chính họ đặt. Trong file `.cpp` nhỏ để học thì có thể dùng, nhưng tốt nhất vẫn nên ghi rõ `std::`.

---

## 5. Bộ Tiền Xử Lý (Preprocessor) & Cạm Bẫy Của Macro

Mọi dòng bắt đầu bằng `#` được **Preprocessor** xử lý **trước khi biên dịch**, bằng cách **thay thế văn bản thuần túy**, không hề hiểu kiểu dữ liệu hay cú pháp C++. Xem kết quả sau khi thay thế bằng `g++ -E file.cpp`.

### 5.1. Ba cạm bẫy kinh điển của Macro hàm

| Macro | Gọi | Sau khi Preprocessor thay thế | Kết quả |
| :--- | :--- | :--- | :---: |
| `#define SQUARE(x) x * x` | `SQUARE(1 + 2)` | `1 + 2 * 1 + 2` | **5** *(sai, mong đợi 9)* |
| `#define SQUARE(x) ((x) * (x))` | `SQUARE(1 + 2)` | `((1 + 2) * (1 + 2))` | **9** |
| `#define MAX(a, b) ((a) > (b) ? (a) : (b))` | `MAX(i++, j)` với `i = 5, j = 3` | `((i++) > (j) ? (i++) : (j))` | `m = 6`, **`i` bị tăng 2 lần** thành `7`! |

* **Quy tắc:** Nếu bắt buộc viết Macro hàm, phải **bọc ngoặc từng tham số và cả biểu thức**. Nhưng ngoặc **không cứu được** đối số có tác dụng phụ (`i++`, gọi hàm) vì đối số bị tính nhiều lần.
* **Cách C++ khuyên dùng:** Thay Macro hằng bằng **`constexpr`**, thay Macro hàm bằng **hàm `inline`** (hoặc Template ở Bài 5.1). Chúng có kiểu dữ liệu, có phạm vi, mỗi đối số chỉ được tính **đúng 1 lần**, và hiện rõ tên khi debug.

### 5.2. Những việc mà Macro vẫn làm tốt nhất

1. **Header Guard** (`#ifndef` / `#define` / `#endif`).
2. **Biên dịch có điều kiện** — bật/tắt đoạn code lúc biên dịch:

   ```cpp
   #ifdef DEBUG
       #define LOG(msg) std::cout << "[" << __FILE__ << ":" << __LINE__ << "] " << msg << "\n"
   #else
       #define LOG(msg) ((void)0)   // Bản Release: dòng log biến mất hoàn toàn
   #endif
   ```

   Bật bằng cờ **`-DDEBUG`** khi biên dịch: `g++ -DDEBUG main.cpp` (tương đương viết `#define DEBUG` ở đầu file).
3. **Macro dựng sẵn:** `__FILE__` (tên file), `__LINE__` (số dòng), `__cplusplus` (phiên bản chuẩn: `201703L` là C++17, `202002L` là C++20).
4. **Toán tử `#` và `##`:** `#x` biến tham số thành chuỗi (`SHOW(3 * 4)` in ra `"3 * 4 = 12"`), còn `a##b` ghép 2 token thành 1 tên.

---

## 6. Danh Sách File Thực Hành & Lệnh Biên Dịch

* `01_math_utils.h`, `01_math_utils.cpp`, `01_main.cpp`: Một chương trình **3 file** hoàn chỉnh — Header Guard, khai báo/định nghĩa tách rời, biến dùng chung `extern`, hàm nội bộ trong namespace ẩn danh, hàm `inline` và hằng `constexpr` trong header.
* `02_namespaces.cpp`: Chống đụng độ tên bằng `namespace`, namespace lồng nhau C++17, bí danh, `using`-declaration vs `using`-directive (lỗi `ambiguous`) và namespace ẩn danh.
* `03_preprocessor_and_macros.cpp`: Cạm bẫy `SQUARE_BAD(1 + 2)` và `MAX(i++, j)`, thay Macro bằng `constexpr` / `inline`, toán tử `#` / `##`, macro dựng sẵn và Log có điều kiện với `-DDEBUG`.
* `04_practice_exercises.cpp`: Giải 5 bài tập (Sửa macro `CUBE`, Macro `ARRAY_SIZE`, Chống đụng độ `area()` bằng namespace, Bộ sinh mã ID nội bộ, Log có điều kiện).

**Lệnh biên dịch và khởi chạy trên Terminal:**

```bash
# Chương trình nhiều file: liệt kê ĐỦ mọi file .cpp (KHÔNG liệt kê file .h)
g++ -Wall -Wextra -std=c++17 01_main.cpp 01_math_utils.cpp -o 01_main
./01_main

# Hoặc biên dịch riêng từng file thành .o rồi liên kết (cách Make / CMake làm bên dưới)
g++ -Wall -Wextra -std=c++17 -c 01_math_utils.cpp -o 01_math_utils.o
g++ -Wall -Wextra -std=c++17 -c 01_main.cpp -o 01_main.o
g++ 01_main.o 01_math_utils.o -o 01_main

g++ -Wall -Wextra -std=c++17 02_namespaces.cpp -o 02_namespaces
./02_namespaces

g++ -Wall -Wextra -std=c++17 03_preprocessor_and_macros.cpp -o 03_preprocessor_and_macros
./03_preprocessor_and_macros

# Bật chế độ DEBUG để thấy các dòng LOG
g++ -Wall -Wextra -std=c++17 -DDEBUG 03_preprocessor_and_macros.cpp -o 03_preprocessor_and_macros
./03_preprocessor_and_macros

g++ -Wall -Wextra -std=c++17 04_practice_exercises.cpp -o 04_practice_exercises
./04_practice_exercises
```
