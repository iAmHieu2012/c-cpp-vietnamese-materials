/**
 * @file 14_sort_custom_objects.cpp
 * @brief Thuật toán 1.14 - Sắp xếp đối tượng tùy chỉnh: nhiều tiêu chí, ổn định và Strict Weak Ordering.
 *
 * Đề bài    : Danh sách sinh viên cần sắp theo: điểm GIẢM dần, cùng điểm thì tên TĂNG dần.
 * Ý tưởng   : 1) Comparator nhiều tiêu chí, so sánh gọn bằng std::tie (so sánh tuple theo từ điển).
 *             2) Hoặc dùng std::stable_sort nhiều lượt: sắp theo tiêu chí PHỤ trước, tiêu chí CHÍNH sau.
 * Bẫy       : Comparator phải là Strict Weak Ordering: comp(x, x) == false. Dùng '<=' thay cho '<'
 *             là Undefined Behavior với std::sort (có thể đọc vượt mảng và crash).
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_sort_custom_objects.cpp -o sort_custom_objects
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

struct Student {
    std::string name;
    double gpa;
    int age;
};

int main() {
    std::vector<Student> list = {
        {"Chi", 8.5, 20}, {"An", 9.0, 21}, {"Binh", 8.5, 19}, {"Dung", 7.0, 22}, {"Anh", 9.0, 20},
    };

    // Cách 1: một comparator. Đổi chỗ a và b ở tiêu chí cần sắp GIẢM dần.
    auto by_gpa_desc_name_asc = [](const Student &a, const Student &b) {
        return std::tie(b.gpa, a.name) < std::tie(a.gpa, b.name);
    };
    std::vector<Student> v1 = list;
    std::sort(v1.begin(), v1.end(), by_gpa_desc_name_asc);

    std::cout << "Diem giam dan, cung diem thi ten tang dan:\n";
    for (const auto &s : v1) std::cout << "  " << s.name << " - " << s.gpa << '\n';
    assert(v1[0].name == "An" && v1[1].name == "Anh");
    assert(v1[2].name == "Binh" && v1[3].name == "Chi" && v1[4].name == "Dung");

    // Cách 2: stable_sort hai lượt (tiêu chí phụ trước, tiêu chí chính sau) -> cùng kết quả
    std::vector<Student> v2 = list;
    std::stable_sort(v2.begin(), v2.end(), [](const Student &a, const Student &b) { return a.name < b.name; });
    std::stable_sort(v2.begin(), v2.end(), [](const Student &a, const Student &b) { return a.gpa > b.gpa; });
    for (size_t i = 0; i < v1.size(); ++i) assert(v1[i].name == v2[i].name);

    // Sắp xếp một phần: chỉ cần top-3 tuổi nhỏ nhất -> partial_sort O(N log K)
    std::vector<Student> v3 = list;
    std::partial_sort(v3.begin(), v3.begin() + 3, v3.end(),
                      [](const Student &a, const Student &b) { return a.age < b.age; });
    assert(v3[0].age == 19 && v3[1].age == 20 && v3[2].age == 20);

    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
