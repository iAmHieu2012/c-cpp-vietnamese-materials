# Ngân hàng Thuật toán 5: Xử lý Chuỗi (Strings)

Nhóm này đi từ các bài chuỗi cơ bản (đảo từ, palindrome, anagram) tới các thuật toán so khớp mẫu kinh điển (KMP, Z, Rabin-Karp, Aho-Corasick) và cấu trúc dữ liệu chuỗi nâng cao (Trie, Suffix Array, LCP, Manacher). Lý thuyết nền: **Bài 2.4 (`10_Strings_C_and_CPP`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 07_kmp.cpp -o kmp && ./kmp
```

## Danh sách bài

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 1 | `01_reverse_words.cpp` | Đảo thứ tự từ, chuẩn hóa khoảng trắng tại chỗ | Dễ | O(N) |
| 2 | `02_valid_palindrome.cpp` | Palindrome (bỏ ký tự đặc biệt), xóa tối đa 1 ký tự | Dễ | O(N) |
| 3 | `03_anagram_check.cpp` | Kiểm tra anagram | Dễ | O(N) |
| 4 | `04_group_anagrams.cpp` | Gom nhóm anagram | Trung bình | O(N·K log K) |
| 5 | `05_longest_common_prefix.cpp` | Tiền tố chung dài nhất | Dễ | O(S) |
| 6 | `06_naive_pattern_search.cpp` | Tìm mẫu vét cạn | Dễ | O(N·M) |
| 7 | `07_kmp.cpp` | **KMP** và prefix function | Trung bình | O(N + M) |
| 8 | `08_z_algorithm.cpp` | **Z-Algorithm**, chu kỳ nhỏ nhất | Trung bình | O(N + M) |
| 9 | `09_rabin_karp.cpp` | **Rabin-Karp** (Rolling Hash) | Trung bình | TB O(N + M) |
| 10 | `10_longest_palindromic_substring.cpp` | Palindrome con dài nhất (mở rộng từ tâm) | Trung bình | O(N²) |
| 11 | `11_manacher.cpp` | **Manacher**: palindrome dài nhất, đếm palindrome | Khó | O(N) |
| 12 | `12_trie.cpp` | **Trie**: thêm, xóa, đếm tiền tố, autocomplete | Trung bình | O(L) mỗi thao tác |
| 13 | `13_string_compression.cpp` | Nén/giải nén RLE | Dễ | O(N) |
| 14 | `14_roman_numerals.cpp` | Số La Mã ↔ số nguyên | Dễ | O(1) |
| 15 | `15_string_to_integer.cpp` | Tự cài `atoi` chặn tràn số, `std::from_chars` | Trung bình | O(N) |
| 16 | `16_big_integer.cpp` | Cộng, trừ, nhân số lớn; tính 50! | Trung bình | O(N·M) |
| 17 | `17_isomorphic_strings.cpp` | Chuỗi đẳng cấu, Word Pattern | Dễ | O(N) |
| 18 | `18_suffix_array.cpp` | **Suffix Array** O(N log N), tìm mẫu | Khó | O(N log N) |
| 19 | `19_lcp_kasai.cpp` | **Mảng LCP (Kasai)**, chuỗi con lặp dài nhất | Khó | O(N) |
| 20 | `20_count_distinct_substrings.cpp` | Đếm chuỗi con phân biệt | Khó | O(N log² N) |
| 21 | `21_polynomial_hashing.cpp` | Băm tiền tố, so sánh chuỗi con O(1) | Trung bình | O(1)/truy vấn |
| 22 | `22_aho_corasick.cpp` | **Aho-Corasick**: tìm nhiều mẫu cùng lúc | Khó | O(N + M·Σ) |
| 23 | `23_string_rotation.cpp` | Kiểm tra phép xoay chuỗi | Dễ | O(N) |
| 24 | `24_shortest_palindrome.cpp` | Palindrome ngắn nhất khi thêm ký tự vào đầu | Khó | O(N) |
| 25 | `25_minimal_rotation_booth.cpp` | Phép xoay nhỏ nhất theo từ điển | Khó | O(N) |

## Chọn thuật toán so khớp mẫu nào?

| Nhu cầu | Lựa chọn |
|---------|----------|
| Tìm một mẫu, code ngắn, dữ liệu bình thường | `std::string::find` |
| Bảo đảm O(N + M) ở mọi trường hợp | KMP hoặc Z-Algorithm |
| Nhiều mẫu **cùng độ dài**, hoặc so sánh nhiều chuỗi con | Rabin-Karp / Polynomial Hash |
| Nhiều mẫu **khác độ dài** cùng lúc | Aho-Corasick |
| Văn bản cố định, rất nhiều truy vấn tìm mẫu khác nhau | Suffix Array (hoặc Suffix Automaton) |
| Mọi câu hỏi về palindrome trong O(N) | Manacher |
| Tìm kiếm theo tiền tố, gợi ý từ | Trie |

## Ghi nhớ

* `std::string::size()` trả về `size_t` (không dấu). Phép `s.size() - 1` với chuỗi rỗng ra một số cực lớn chứ không phải −1.
* Các hàm trong `<cctype>` (`isalpha`, `tolower`, ...) **bắt buộc** nhận `unsigned char`. Truyền `char` âm (byte UTF-8 của chữ tiếng Việt) là Undefined Behavior.
* `std::string` trong C++ đếm **byte**, không đếm ký tự. Chữ "ệ" chiếm 3 byte trong UTF-8, nên các thuật toán ở đây chỉ đúng với ASCII.
* Hashing có thể va chạm. Hãy luôn so sánh lại chuỗi thật khi hai hash bằng nhau, hoặc dùng hai modulo (double hashing).
* Nối chuỗi trong vòng lặp bằng `s = s + c` tạo chuỗi mới mỗi lần nên tốn O(N²). Dùng `s += c` hoặc `reserve()` trước.
