/**
 * @file 01_try_catch_throw.cpp
 * @brief Bài 3.4: Minh họa cú pháp try / catch / throw, cây ngoại lệ chuẩn <stdexcept>, bắt theo tham chiếu hằng, thứ tự các khối catch, catch(...) và ném lại bằng throw;.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 01_try_catch_throw.cpp -o 01_try_catch_throw
 */

#include <iostream>
#include <stdexcept> // std::runtime_error, std::invalid_argument, std::out_of_range...
#include <string>
#include <vector>

// Hàm chia an toàn: ném ngoại lệ thay vì trả về một "số ma thuật" như -1
double safe_divide(double a, double b) {
    if (b == 0.0) {
        throw std::invalid_argument("Khong the chia cho 0");
    }
    return a / b;
}

// Hàm tầng thấp phát hiện lỗi nhưng KHÔNG biết xử lý thế nào -> ném lên cho tầng trên
int parse_age(const std::string &text) {
    int age = std::stoi(text); // Tự ném std::invalid_argument nếu text không phải số
    if (age < 0 || age > 150) {
        throw std::out_of_range("Tuoi " + std::to_string(age) + " nam ngoai [0, 150]");
    }
    return age;
}

// Ghi log rồi NÉM LẠI cho tầng trên xử lý tiếp
void load_config(const std::string &age_text) {
    try {
        int age = parse_age(age_text);
        std::cout << "  -> Doc duoc tuoi = " << age << "\n";
    } catch (const std::exception &e) {
        std::cout << "  [load_config] Ghi log loi: " << e.what() << "\n";
        throw; // 'throw;' ném lại ĐÚNG đối tượng ngoại lệ gốc (giữ nguyên kiểu out_of_range...)
    }
}

int main() {
    std::cout << "=== 1. TRY / CATCH / THROW CO BAN ===\n";
    try {
        std::cout << "  10 / 4 = " << safe_divide(10, 4) << "\n";
        double r = safe_divide(10, 0); // Ném ngoại lệ tại đây -> nhảy thẳng xuống khối catch
        std::cout << "  10 / 0 = " << r << "\n";
        std::cout << "  Dong nay KHONG BAO GIO duoc chay\n";
    } catch (const std::invalid_argument &e) { // Luôn bắt bằng THAM CHIẾU HẰNG (const &)
        std::cout << "  Bat duoc invalid_argument: " << e.what() << "\n";
    }
    std::cout << "  Chuong trinh tiep tuc chay binh thuong sau khoi catch.\n";

    std::cout << "\n=== 2. CAY NGOAI LE CHUAN & THU TU CATCH ===\n";
    std::vector<int> v = {1, 2, 3};
    try {
        int x = v.at(10); // .at() kiểm tra biên -> ném std::out_of_range (còn v[10] thì là UB, không ném gì!)
        std::cout << "  v.at(10) = " << x << "\n";
    } catch (const std::out_of_range &e) {         // 1. Bắt kiểu CỤ THỂ trước
        std::cout << "  [out_of_range] " << e.what() << "\n";
    } catch (const std::logic_error &e) {          // 2. Rồi tới lớp cha
        std::cout << "  [logic_error] " << e.what() << "\n";
    } catch (const std::exception &e) {            // 3. Lớp gốc của mọi ngoại lệ chuẩn
        std::cout << "  [exception] " << e.what() << "\n";
    }
    // Nếu đặt catch(std::exception&) LÊN ĐẦU, nó sẽ "nuốt" mọi ngoại lệ con và các khối
    // catch phía sau không bao giờ chạy (g++ còn cảnh báo: "exception ... will be caught by earlier handler").

    std::cout << "\n=== 3. NEM LAI NGOAI LE (throw;) QUA NHIEU TANG HAM ===\n";
    for (const char *text : {"25", "abc", "200"}) {
        std::cout << "  Input \"" << text << "\":\n";
        try {
            load_config(text);
        } catch (const std::invalid_argument &e) {
            std::cout << "  [main] Du lieu khong phai so: " << e.what() << "\n";
        } catch (const std::out_of_range &e) {
            std::cout << "  [main] Gia tri ngoai mien: " << e.what() << "\n";
        }
    }

    std::cout << "\n=== 4. catch(...) BAT MOI THU ===\n";
    try {
        throw 42; // C++ cho phép ném cả kiểu int (nhưng KHÔNG nên — hãy ném lớp kế thừa std::exception)
    } catch (const std::exception &e) {
        std::cout << "  Khong vao day vi int khong phai std::exception\n";
    } catch (...) { // Bắt mọi kiểu còn lại, nhưng không biết thông tin gì về lỗi
        std::cout << "  catch(...) bat duoc mot ngoai le khong ro kieu\n";
    }

    return 0;
}
