# Bài 3.4: Xử Lý Ngoại Lệ (Exception Handling: `try` / `catch` / `throw`, Stack Unwinding & Exception Safety)

Tài liệu tổng hợp cơ chế báo lỗi bằng **Ngoại lệ (Exception)** trong C++: cú pháp **`try` / `catch` / `throw`**, cây ngoại lệ chuẩn **`<stdexcept>`**, quy tắc **bắt theo tham chiếu hằng** và **thứ tự khối `catch`**, thiết kế **lớp ngoại lệ tự định nghĩa**, quá trình **Stack Unwinding** gắn với **RAII**, 3 mức **An toàn ngoại lệ (Exception Safety Guarantees)**, từ khóa **`noexcept`**, và khi nào nên dùng Exception thay cho mã lỗi hay `std::optional`.

---

## 1. Tại Sao Cần Exception? (So Với Mã Lỗi Kiểu C)

Trong C, hàm thường báo lỗi bằng giá trị trả về đặc biệt (`-1`, `NULL`, `false`). Cách này có 3 nhược điểm lớn:

1. **Dễ bị lờ đi:** Người gọi quên kiểm tra `if (result == -1)` thì chương trình chạy tiếp với dữ liệu sai mà không ai biết.
2. **Lẫn với kết quả hợp lệ:** Hàm `int find_min(...)` không thể dùng `-1` làm mã lỗi nếu `-1` cũng là một giá trị nhỏ nhất hợp lệ.
3. **Không dùng được trong Constructor:** Constructor không có giá trị trả về, nên không có cách nào báo "khởi tạo thất bại".

**Exception** tách hẳn **luồng xử lý lỗi** khỏi **luồng chính**: tầng phát hiện lỗi chỉ cần `throw`, tầng biết cách xử lý mới `catch`, còn các tầng ở giữa không phải viết thêm dòng kiểm tra nào.

```text
  main()            try { load_config(); } catch (const std::out_of_range &e) { ...xử lý... }   ◄──┐
    └─ load_config()      parse_age(text);   (Không cần if kiểm tra lỗi!)                           │
          └─ parse_age()        if (age > 150) throw std::out_of_range("...");  ───(bay ngược lên)──┘
```

---

## 2. Cú Pháp `try` / `catch` / `throw` & Cây Ngoại Lệ Chuẩn

### 2.1. Cú pháp cơ bản

```cpp
double safe_divide(double a, double b) {
    if (b == 0.0) throw std::invalid_argument("Khong the chia cho 0"); // 1. NÉM
    return a / b;
}

try {                                       // 2. THỬ chạy đoạn code có thể lỗi
    double r = safe_divide(10, 0);          //    Ném tại đây -> nhảy thẳng xuống catch, bỏ qua mọi dòng phía dưới
    std::cout << r;
} catch (const std::invalid_argument &e) {  // 3. BẮT đúng kiểu ngoại lệ
    std::cout << e.what();                  //    what() trả về thông báo lỗi
}
// Sau khối catch, chương trình chạy tiếp bình thường
```

### 2.2. Cây ngoại lệ chuẩn trong `<stdexcept>`

```text
                              std::exception  (lớp gốc, có hàm virtual what())
                 ┌──────────────────┼─────────────────────────┬──────────────────┐
         std::logic_error    std::runtime_error        std::bad_alloc     std::bad_cast
         (Lỗi logic, lẽ ra    (Lỗi chỉ phát hiện       (new hết RAM,       (dynamic_cast
          tránh được)          được lúc chạy)            Bài 2.3)           tham chiếu sai)
     ┌──────────┼───────────┐        ┌────────────┐
 invalid_   out_of_   domain_    overflow_   range_error
 argument   range     error      error
 (stoi("abc"), (v.at(10),  (sqrt số âm,
  tham số sai)  stoi số     chia cho 0)
                quá lớn)
```

| Ngoại lệ | Ai ném ra trong thư viện chuẩn? | Khi nào bạn nên tự ném? |
| :--- | :--- | :--- |
| `std::invalid_argument` | `std::stoi("abc")`, `std::stod("x")` | Tham số truyền vào hàm không hợp lệ. |
| `std::out_of_range` | `vector::at()`, `string::at()`, `map::at()`, `std::stoi("99999999999")` | Chỉ số hoặc giá trị nằm ngoài miền cho phép. |
| `std::domain_error` | *(Thư viện chuẩn hầu như không dùng)* | Giá trị nằm ngoài miền xác định của phép toán (chia cho 0, căn số âm). |
| `std::runtime_error` | `std::regex`, `std::system_error`... | Lỗi chỉ biết được lúc chạy: file hỏng, mất mạng, dữ liệu sai định dạng. |
| `std::bad_alloc` | `new` khi hết bộ nhớ | Hiếm khi tự ném. |

> **Lưu ý:** `v[10]` (dùng `operator[]`) **không ném gì cả**, truy cập vượt biên là Undefined Behavior. Chỉ `v.at(10)` mới kiểm tra biên và ném `std::out_of_range`.

### 2.3. Ba quy tắc bắt buộc khi viết `catch`

1. **Luôn bắt theo tham chiếu hằng `catch (const std::exception &e)`:**
   * Bắt theo giá trị `catch (std::exception e)` sẽ **copy** đối tượng và gây **Object Slicing** (Bài 3.2): phần dữ liệu của lớp con bị cắt mất, `e.what()` có thể trả về thông báo chung chung thay vì thông báo thật.
2. **Khối `catch` cho lớp CON phải đặt TRƯỚC khối `catch` cho lớp CHA:**
   * C++ thử các khối `catch` **từ trên xuống** và chọn khối **đầu tiên khớp**. Nếu đặt `catch (const std::exception &)` lên đầu, nó "nuốt" mọi ngoại lệ và các khối phía sau không bao giờ chạy (g++ cảnh báo: `exception of type 'std::out_of_range' will be caught by earlier handler`).
3. **Ném lại bằng `throw;` (không có đối số), không viết `throw e;`:**
   * `throw;` ném lại **đúng đối tượng gốc** với kiểu thật của nó. `throw e;` tạo một bản sao theo kiểu tĩnh của `e` (thường là `std::exception`), làm mất kiểu cụ thể.

* **`catch (...)`:** Bắt **mọi** kiểu ngoại lệ (kể cả `throw 42;`), nhưng không lấy được thông tin gì. Chỉ dùng làm **lưới an toàn cuối cùng**, ví dụ trong `main()` để ghi log trước khi thoát. *(Nên luôn ném các lớp kế thừa `std::exception`, đừng ném `int` hay chuỗi.)*

---

## 3. Lớp Ngoại Lệ Tự Định Nghĩa

Khi cần mang thêm thông tin về lỗi, hãy kế thừa một lớp chuẩn (thường là `std::runtime_error`) để **dùng sẵn `what()`** và vẫn bắt được bằng `catch (const std::exception &)`:

```cpp
class InsufficientFundsError : public std::runtime_error {
public:
    InsufficientFundsError(double balance, double amount)
        : std::runtime_error("So du khong du"), balance_(balance), amount_(amount) {}
    double shortfall() const noexcept { return amount_ - balance_; } // Thông tin bổ sung
private:
    double balance_, amount_;
};

try { acc.withdraw(900000); }
catch (const InsufficientFundsError &e) { std::cout << e.what() << ", thieu " << e.shortfall(); }
catch (const std::exception &e)         { std::cout << e.what(); }
```

---

## 4. Stack Unwinding & RAII — Vì Sao C++ Không Cần `finally`

Khi một ngoại lệ được ném ra và bay ngược lên qua nhiều tầng hàm, C++ **tự động gọi Destructor của mọi biến cục bộ** trên đường đi theo thứ tự **LIFO** (tạo sau thì hủy trước). Quá trình này gọi là **Stack Unwinding**:

```text
  Gọi:  main() ──► level1() [tạo t1] ──► level2() [tạo t2] ──► level3() [tạo t3] ──► throw!
  Unwinding:                                     ~t3()  ◄──  ~t2()  ◄──  ~t1()  ◄──  catch ở main()
```

* **Hệ quả cực kỳ quan trọng:** Tài nguyên giữ bằng **con trỏ thô** sẽ bị rò rỉ, còn tài nguyên bọc trong **đối tượng RAII** luôn được giải phóng:

  ```cpp
  void raw_pointer_version() {
      Resource *r = new Resource();
      throw std::runtime_error("loi");   // 'delete r;' phía dưới bị bỏ qua -> MEMORY LEAK!
      delete r;
  }

  void raii_version() {
      auto r = std::make_unique<Resource>(); // Destructor của unique_ptr luôn chạy khi Unwinding
      throw std::runtime_error("loi");       // -> Không rò rỉ
  }
  ```

* Đây là lý do C++ **không có khối `finally`** như Java/C#: mọi việc dọn dẹp (đóng file, mở khóa mutex, giải phóng bộ nhớ) đặt trong **Destructor** của một đối tượng RAII là đủ (Bài 3.3 & Bài 6.3).
* **Ngoại lệ:** Nếu ngoại lệ **không được `catch` ở bất kỳ đâu**, chương trình gọi `std::terminate()` và chuẩn **không bảo đảm** Stack Unwinding có diễn ra. Vì vậy nên đặt một khối `try` / `catch (const std::exception &)` bao quanh thân `main()`.

---

## 5. Ba Mức An Toàn Ngoại Lệ (Exception Safety Guarantees)

| Mức bảo đảm | Cam kết khi có ngoại lệ xảy ra giữa chừng | Ví dụ |
| :--- | :--- | :--- |
| **No-throw** *(`noexcept`)* | Hàm **không bao giờ ném**. | Destructor, `swap()`, Move Constructor, `std::vector::size()`. |
| **Strong** *(Commit or Rollback)* | Thành công trọn vẹn, **hoặc** mọi thứ giữ **nguyên như trước khi gọi**. | `vector::push_back` (khi Move không ném), Copy-and-Swap (Bài 3.3). |
| **Basic** | Không rò rỉ tài nguyên, đối tượng vẫn hợp lệ, nhưng có thể **đã bị sửa dở dang**. | Vòng lặp `push_back` nhiều phần tử, lỗi ở phần tử thứ 3 thì 2 phần tử đầu đã được thêm. |
| *(Không bảo đảm)* | Có thể rò rỉ hoặc để đối tượng ở trạng thái hỏng. | Code dùng `new` / `delete` thủ công không có RAII. |

* **Kỹ thuật đạt Strong Guarantee:** Làm mọi việc trên **bản sao**, cuối cùng mới **`swap`** vào dữ liệu thật (vì `swap` không ném):

  ```cpp
  void add_all_strong(std::vector<int> &data, const std::vector<int> &items) {
      std::vector<int> temp = data;                  // 1. Có thể ném, nhưng data chưa bị đụng tới
      for (int x : items) temp.push_back(validate(x));
      data.swap(temp);                               // 2. "Commit" bằng thao tác No-throw
  }
  ```

---

## 6. Từ Khóa `noexcept`

* **`void f() noexcept;`** cam kết với trình biên dịch rằng hàm **không ném ngoại lệ**. Nếu bên trong vẫn có ngoại lệ thoát ra ngoài, C++ **gọi ngay `std::terminate()`** để dừng chương trình, và không có khối `catch` nào bắt được.
* **Destructor mặc định đã là `noexcept`.** Tuyệt đối **không ném ngoại lệ từ Destructor**: nếu Destructor ném trong lúc đang Stack Unwinding vì một ngoại lệ khác, chương trình bị `std::terminate()`.
* **Toán tử `noexcept(expr)`** trả về `true` / `false` lúc biên dịch, cho biết biểu thức có được cam kết không ném hay không. `std::vector` dùng chính kiểm tra này để quyết định chọn Move hay Copy khi mở rộng bộ nhớ (Bài 3.3, Bài 6.4).

---

## 7. Khi Nào Dùng Exception, Mã Lỗi hay `std::optional`?

| Tình huống | Nên dùng | Ví dụ |
| :--- | :--- | :--- |
| "Không có kết quả" là chuyện **bình thường, hay xảy ra** | **`std::optional<T>`** (Bài 6.1) | Tìm kiếm không thấy phần tử, tra cứu cấu hình tùy chọn. |
| Lỗi **bất thường**, tầng hiện tại **không biết xử lý**, cần báo lên nhiều tầng trên | **Exception** | File cấu hình bắt buộc bị thiếu, dữ liệu hỏng, Constructor thất bại. |
| Code C, vòng lặp siêu nóng cần hiệu năng tuyệt đối, hoặc dự án cấm Exception (một số hệ thống nhúng, game engine) | **Mã lỗi** / `bool` | Hàm thư viện C (`fopen` trả `NULL`), hệ thống nhúng biên dịch với `-fno-exceptions`. |

> **Hiệu năng:** Với các trình biên dịch hiện đại, đoạn code trong `try` **không tốn thêm chi phí** khi không có lỗi (*Zero-cost Exception*). Chi phí chỉ phát sinh khi thực sự `throw` (khá đắt), vì vậy **đừng dùng Exception để điều khiển luồng thông thường** (ví dụ thoát vòng lặp).

---

## 8. Danh Sách File Thực Hành & Lệnh Biên Dịch

* `01_try_catch_throw.cpp`: Cú pháp `try` / `catch` / `throw`, cây ngoại lệ chuẩn, thứ tự khối `catch`, ném lại bằng `throw;` qua nhiều tầng hàm và `catch (...)`.
* `02_custom_exceptions_and_unwinding.cpp`: Lớp ngoại lệ `InsufficientFundsError` kế thừa `std::runtime_error`, quan sát Stack Unwinding hủy đối tượng theo thứ tự LIFO, và so sánh con trỏ thô bị Memory Leak với `std::unique_ptr`.
* `03_exception_safety_and_noexcept.cpp`: Basic vs Strong Guarantee (làm trên bản sao + `swap`), toán tử `noexcept(...)`, và so sánh mã lỗi / `std::optional` / Exception.
* `04_practice_exercises.cpp`: Giải 5 bài tập (Đọc số nguyên an toàn với `std::stoi`, Máy tính bỏ túi ném ngoại lệ, Kho hàng với `OutOfStockError`, Đặt đơn nhiều món theo Strong Guarantee, `ScopeGuard` dọn dẹp bằng RAII).

**Lệnh biên dịch và khởi chạy trên Terminal:**

```bash
g++ -Wall -Wextra -std=c++17 01_try_catch_throw.cpp -o 01_try_catch_throw
./01_try_catch_throw

g++ -Wall -Wextra -std=c++17 02_custom_exceptions_and_unwinding.cpp -o 02_custom_exceptions_and_unwinding
./02_custom_exceptions_and_unwinding

g++ -Wall -Wextra -std=c++17 03_exception_safety_and_noexcept.cpp -o 03_exception_safety_and_noexcept
./03_exception_safety_and_noexcept

g++ -Wall -Wextra -std=c++17 04_practice_exercises.cpp -o 04_practice_exercises
./04_practice_exercises
```
