# Bài 6.5: Các Tính Năng Đột Phá Của C++20 (Concepts, Ranges `<ranges>`, Coroutines, Modules, `<=>` & `std::span`)

Tài liệu hệ thống hóa 4 trụ cột lớn nhất của chuẩn **C++20** (Big Four: **Concepts**, **Ranges**, **Coroutines**, **Modules**) cùng hai công cụ thực chiến **`operator<=>` (Spaceship)** và **`std::span<T>`**.

---

## 1. Concepts (`<concepts>`)

### Tại sao cần Concepts? (Chấm dứt cơn ác mộng lỗi Template & SFINAE)

Trước C++20, nếu bạn truyền một kiểu dữ liệu không có toán tử `+` hoặc `<` vào hàm Template, trình biên dịch sẽ bung ra hàng trăm dòng lỗi khó hiểu sâu bên trong thư viện chuẩn, hoặc buộc lập trình viên phải viết SFINAE (`std::enable_if_t`) cực kỳ dài dòng. **Concepts** cho phép đặt **hợp đồng ràng buộc kiểu dữ liệu ngay trên chữ ký hàm**:

```cpp
#include <concepts>

// 1. Tự định nghĩa các Concept tùy chỉnh (vd: Numeric, Printable, SortableContainer):
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// 2. Ba cú pháp sử dụng Concept trong C++20:
template <Numeric T>        T add_v1(T a, T b) { return a + b; }          // Cách 1: Thay trực tiếp từ khóa typename
template <typename T> requires Numeric<T> T add_v2(T a, T b) { return a + b; } // Cách 2: Mệnh đề requires trước hàm
Numeric auto add_v3(Numeric auto a, Numeric auto b) { return a + b; }     // Cách 3: Cú pháp rút gọn (Abbreviated)
```

> **Lưu ý:** Cách 1 và Cách 2 hoàn toàn tương đương (`a` và `b` cùng kiểu `T`). Riêng **Cách 3 không tương đương**: mỗi `Numeric auto` là **một tham số kiểu riêng**, nên `add_v3(1, 2.5)` hợp lệ (`int` + `double`), còn `add_v1(1, 2.5)` báo lỗi vì không suy ra được `T` duy nhất.

---

## 2. Toán Tử Ba Chiều Spaceship (`<=>`) & Designated Initializers

Thay vì phải viết thủ công cả 6 hàm nạp chồng toán tử (`==`, `!=`, `<`, `<=`, `>`, `>=`), trong C++20 bạn chỉ cần viết **đúng 1 dòng duy nhất** kết hợp cú pháp **Designated Initializers (`.field = val`)** khi khởi tạo `struct`:

```cpp
struct AppVersion {
    int major = 0, minor = 0, patch = 0;
    // Tự động sinh đầy đủ cả 6 phép so sánh ==, !=, <, <=, >, >= theo thứ tự từ trên xuống!
    auto operator<=>(const AppVersion &other) const = default;
};

AppVersion v1{.major = 2, .minor = 4, .patch = 1}; // Designated Initializers (C++20)
```

* Trả về kết quả kiểu `std::strong_ordering` (hoặc `weak_ordering` / `partial_ordering`): `< 0` (`less`), `== 0` (`equal`), hoặc `> 0` (`greater`).

---

## 3. Thư Viện Ranges & Views (`<ranges>`)

### Tư duy Đường ống (Pipeline `|`) & Tính toán lười (Lazy Evaluation)

```text
  Cách cũ (STL C++11/17):   Vector gốc ──(copy lọc)──► Vector tạm 1 ──(copy nhân)──► Vector tạm 2 (Tốn 2 lần cấp phát Heap!)
  C++20 Views Pipeline:     v | views::filter(chan) | views::transform(binh_phuong) | views::take(3)
                            ===> 0 cấp phát Heap! Chỉ khi vòng lặp `for` đọc tới phần tử nào thì mới tính phần tử đó!
```

| Tính năng trong `<ranges>` | Cú pháp C++20 hiện đại | Ưu thế vượt trội so với STL truyền thống |
| :--- | :--- | :--- |
| **Truyền thẳng Container** | `std::ranges::sort(v);` | Không cần gõ lặp lại `.begin(), .end()`. |
| **Projections (Phép chiếu)** | `std::ranges::sort(emps, {}, &Emp::salary);` | Sắp xếp/tìm kiếm trực tiếp theo một thuộc tính `&Class::member` **mà không cần viết Lambda so sánh!** |
| **`views::filter(pred)`** | `v \| std::views::filter([](int x){...})` | Lọc phần tử thỏa điều kiện theo cơ chế **Lazy (0 Copy)**. |
| **`views::transform(fn)`** | `v \| std::views::transform([](int x){...})` | Biến đổi giá trị từng phần tử trên đường ống. |
| **`views::reverse`** | `v \| std::views::reverse` | Duyệt ngược dãy phần tử trong $O(1)$ không cần đảo mảng gốc. |
| **`views::take(K)` / `drop(K)`** | `v \| std::views::take(5)` | Chỉ lấy $K$ phần tử đầu tiên (hoặc bỏ qua $K$ phần tử đầu) và dừng tính toán ngay khi đủ! |
| **`views::iota(L, R)`** | `std::views::iota(1, 1000000)` | Sinh dãy số ảo từ $L$ đến $R - 1$ trong **$O(1)$ RAM** (không tốn bộ nhớ lưu mảng!). |

---

## 4. Cửa Sổ Mảng Liên Tiếp `std::span<T>` (`<span>`)

Nếu `std::string_view` (C++17) là cửa sổ chỉ đọc cho chuỗi ký tự, thì **`std::span<T>` (C++20)** là cửa sổ nhìn chung (đọc và **sửa được**!) cho **mọi mảng liên tiếp** (Mảng C `int a[5]`, `std::array`, `std::vector`). Hàm nhận `std::span<int>` chỉ tốn 16 bytes trên hệ 64-bit (1 con trỏ + 1 biến `size`), chấp nhận tất cả các loại mảng trên mà không bị Array Decay, và hỗ trợ cắt lát Zero-Copy qua `.first()`, `.last()`, `.subspan()`.

---

## 5. Coroutines (`<coroutine>`: `co_yield`, `co_return`, `co_await`)

```text
  1. Hàm thường (Subroutine):  Gọi hàm ──► Chạy từ đầu đến cuối ──► return (Hủy sạch Stack Frame!)
  2. C++20 Coroutine:          Gọi hàm ──► Chạy tới `co_yield val` (TẠM DỪNG / SUSPEND, đóng băng toàn bộ biến cục bộ!)
                                       ◄── Gọi `.next()` (TIẾP TỤC / RESUME chạy tiếp ngay dòng dưới `co_yield`!)
```

* Một hàm trong C++20 tự động trở thành **Coroutine** khi chứa ít nhất 1 trong 3 từ khóa:
  * **`co_yield expr`:** Tạm dừng hàm, trả một giá trị ra ngoài cho người gọi, và giữ nguyên trạng thái để lần sau chạy tiếp (ứng dụng viết **Lazy Generator** sinh luồng dữ liệu vô hạn với $O(1)$ RAM).
  * **`co_await expr`:** Tạm dừng hàm chờ một tác vụ bất đồng bộ (I/O mạng, đọc đĩa) hoàn tất mà không làm treo luồng (Thread).
  * **`co_return expr`:** Kết thúc hoàn toàn Coroutine.
* **Lưu ý:** C++20 chỉ cung cấp **bộ khung ngôn ngữ** (`<coroutine>`, `std::coroutine_handle`), **chưa có sẵn** kiểu `Generator` dùng ngay. Vì vậy file `05_coroutines_generator.cpp` phải tự cài đặt `Generator<T>` (`promise_type`, `yield_value`...). Thư viện chuẩn chỉ có sẵn `std::generator` từ **C++23**.

---

## 6. C++20 Modules (`export module`, `import`) — Thay Thế `#include` Truyền Thống

```text
  Cơ chế #include cũ (Từ thập niên 1970):                  Cơ chế C++20 Modules mới (export module / import):
  • Preprocessor copy-paste toàn bộ 40,000 dòng của       • Biên dịch module `math.cppm` ĐÚNG 1 LẦN DUY NHẤT ra
    <iostream>, <vector> vào MỌI file .cpp!                 file nhị phân BMI (Binary Module Interface).
  • Rò rỉ Macro (#define) giữa các file header.           • Không rò rỉ Macro, không cần #pragma once / Header Guards.
  • Thời gian build dự án lớn cực chậm.                   • Build nhanh hơn đáng kể (tùy dự án và trình biên dịch).
```

* **Ví dụ cú pháp C++20 Module (Định nghĩa & Sử dụng):**

  ```cpp
  // File 1: math_utils.cppm (Module Interface Unit)
  export module math_utils; // Khai báo tên module

  export int fast_add(int a, int b) { // Chỉ những gì gắn 'export' mới lộ ra ngoài
      return a + b;
  }

  // File 2: main.cpp
  import math_utils; // Nạp trực tiếp BMI trong tích tắc, không copy-paste văn bản!
  ```

* **Hỗ trợ thực tế:** Modules vẫn đang được các trình biên dịch hoàn thiện. Với GCC cần thêm cờ `-fmodules` (bản cũ là `-fmodules-ts`) và phải **biên dịch file module trước** file dùng nó: `g++ -std=c++20 -fmodules -c math_utils.cppm` rồi mới `g++ -std=c++20 -fmodules main.cpp math_utils.o`. Vì vậy bài này chỉ minh họa cú pháp, không kèm file thực hành Modules.

---

## 7. Danh Sách File Thực Hành & Lệnh Biên Dịch

* `01_concepts.cpp`: Tự định nghĩa Concept tùy chỉnh (`Numeric`, `Printable`, `SortableContainer`), mệnh đề `requires` và cú pháp viết tắt `Numeric auto` thay thế SFINAE.
* `02_spaceship_operator.cpp`: Toán tử so sánh 3 chiều `<=>` (`= default` tự sinh 6 toán tử so sánh, `std::strong_ordering`, so sánh `struct` đa trường) kết hợp Designated Initializers (`.field = val`).
* `03_ranges_and_views.cpp`: Pipeline lười `<ranges>` với toán tử `|` (`views::iota`, `views::filter`, `views::transform`, `views::take`, `views::reverse`) và `std::ranges::sort` / `find` với **Projections**.
* `04_span.cpp`: Cửa sổ mảng liên tiếp Zero-Copy `std::span<T>` an toàn kích thước cho C-array, `std::array`, `std::vector` và cắt lát `first()` / `last()` / `subspan()`.
* `05_coroutines_generator.cpp`: Cài đặt `Generator<T>` chuẩn `<coroutine>` với `co_yield` để sinh luồng số Fibonacci lười ($O(1)$ Space).
* `06_practice_exercises.cpp`: Giải 5 bài tập thực chiến C++20 (Concepts cho Container & Số học, Sắp xếp đa năng bằng Ranges Projections, Pipeline phân tích dữ liệu Lazy Views, Xử lý lát cắt mảng tại chỗ bằng `std::span`, Sinh luồng số nguyên tố bằng Coroutine `co_yield`).

**Lệnh biên dịch và khởi chạy trên Terminal:**

```bash
g++ -Wall -Wextra -std=c++20 01_concepts.cpp -o 01_concepts
./01_concepts

g++ -Wall -Wextra -std=c++20 02_spaceship_operator.cpp -o 02_spaceship_operator
./02_spaceship_operator

g++ -Wall -Wextra -std=c++20 03_ranges_and_views.cpp -o 03_ranges_and_views
./03_ranges_and_views

g++ -Wall -Wextra -std=c++20 04_span.cpp -o 04_span
./04_span

g++ -Wall -Wextra -std=c++20 05_coroutines_generator.cpp -o 05_coroutines_generator
./05_coroutines_generator

g++ -Wall -Wextra -std=c++20 06_practice_exercises.cpp -o 06_practice_exercises
./06_practice_exercises
```
