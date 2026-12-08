# Ngân hàng Thuật toán 12: Toán học, Thao tác Bit & Hình học

Nhóm cuối gom các "viên gạch" toán học hay gặp trong lập trình:
* **Số học**: ước, bội, số nguyên tố, số học modulo, tổ hợp.
* **Thao tác bit**: các mẹo O(1) mà lập trình hệ thống và thi đấu dùng hằng ngày.
* **Hình học tính toán**: tích có hướng, giao đoạn thẳng, bao lồi, đa giác.

Lý thuyết nền: **Bài 1.2 (`02_Variables_DataTypes_Operators`)** cho tràn số và toán tử bit, và **Bài 4.1 (`18_DSA_Algorithm_Complexity`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 11_miller_rabin.cpp -o miller_rabin && ./miller_rabin
```

Mọi công thức đều được kiểm chứng bằng vét cạn hoặc bằng các định lý đã biết (Fermat nhỏ, Euler, Pick, OEIS...).

## Danh sách bài

### Số học & Lý thuyết số

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 1 | `01_gcd_lcm.cpp` | GCD (Euclid, Stein), LCM | Dễ | O(log n) |
| 2 | `02_extended_gcd.cpp` | Euclid mở rộng, phương trình Diophantine | Trung bình | O(log n) |
| 3 | `03_sieve_of_eratosthenes.cpp` | Sàng Eratosthenes, sàng tuyến tính, sàng phân đoạn | Trung bình | O(N log log N) |
| 4 | `04_prime_factorization.cpp` | Phân tích thừa số, mảng SPF | Dễ | O(√n) / O(log n) |
| 5 | `05_fast_power_mod.cpp` | Lũy thừa nhanh, nhân modulo 64 bit | Dễ | O(log b) |
| 6 | `06_modular_inverse.cpp` | Nghịch đảo modulo (Fermat, Euclid, bảng O(N)) | Trung bình | O(log m) |
| 7 | `07_ncr_mod_p.cpp` | C(n, k) mod p: Pascal, giai thừa, Lucas | Trung bình | O(1)/truy vấn |
| 8 | `08_euler_totient.cpp` | Hàm φ Euler, sàng φ | Trung bình | O(√n) |
| 9 | `09_chinese_remainder.cpp` | Định lý số dư Trung Hoa (modulo bất kỳ) | Khó | O(k log M) |
| 10 | `10_matrix_exponentiation.cpp` | Lũy thừa ma trận: Fibonacci 10¹⁸, đếm đường đi | Trung bình | O(d³ log n) |
| 11 | `11_miller_rabin.cpp` | **Miller-Rabin** tất định 64 bit, **Pollard's Rho** | Khó | O(k log³ n) |
| 12 | `12_divisors_count_sum.cpp` | Liệt kê ước, số ước, tổng ước, số hoàn hảo | Dễ | O(√n) |

### Thao tác Bit

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 13 | `13_bit_basics.cpp` | Bật/tắt/đảo/đọc bit, lowbit, lũy thừa của 2 | Dễ | O(1) |
| 14 | `14_count_set_bits.cpp` | Popcount: Kernighan, SWAR, DP | Dễ | O(1) |
| 15 | `15_single_number_xor.cpp` | Mẹo XOR: số lẻ lần, hai số, số thiếu, số trong bộ ba | Trung bình | O(N), O(1) bộ nhớ |
| 16 | `16_submask_enumeration.cpp` | Duyệt tập con của mask, O(3ⁿ), Gosper's Hack | Khó | O(2^popcount) |
| 17 | `17_reverse_bits.cpp` | Đảo bit, bit cao nhất, endianness | Trung bình | O(1) |
| 18 | `18_xor_ranges.cpp` | XOR 1..n trong O(1), prefix XOR | Dễ | O(1) |
| 19 | `19_base_conversion.cpp` | Cơ số 2..36, cơ số −2, tên cột Excel | Trung bình | O(log n) |

### Hình học tính toán

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 20 | `20_cross_product_orientation.cpp` | Tích có hướng, hướng ba điểm, diện tích tam giác | Dễ | O(1) |
| 21 | `21_segment_intersection.cpp` | Giao hai đoạn thẳng (đủ trường hợp biên), giao điểm | Trung bình | O(1) |
| 22 | `22_polygon_area_shoelace.cpp` | Diện tích đa giác (Shoelace), chiều đỉnh, định lý Pick | Trung bình | O(N) |
| 23 | `23_convex_hull.cpp` | **Bao lồi** Monotone Chain | Trung bình | O(N log N) |
| 24 | `24_point_in_polygon.cpp` | Điểm trong đa giác: ray casting, đa giác lồi O(log N) | Khó | O(N) / O(log N) |
| 25 | `25_closest_pair_of_points.cpp` | **Cặp điểm gần nhất** (chia để trị) | Khó | O(N log N) |

## Ghi nhớ

* **Tràn số** là kẻ thù số 1. `a * b % m` với `a, b < 10⁹` cần `long long`; với `a, b < 10¹⁸` cần `__int128` hoặc nhân kiểu nhân đôi (bài 5).
* `lcm(a, b) = a / gcd(a, b) * b`: **chia trước, nhân sau**.
* Phép **chia** trong số học modulo phải dùng **nghịch đảo modulo** (bài 6). Tính `(a / b) % m` trực tiếp là sai.
* `1 << 31` với `int` là Undefined Behavior. Dùng `1u << k` hoặc `1ULL << k`. Dịch quá độ rộng kiểu (`x << 64`) cũng là UB.
* Toán tử bit có **độ ưu tiên thấp hơn** `==`: `x & 1 == 0` được hiểu là `x & (1 == 0)`. Luôn thêm ngoặc: `(x & 1) == 0`.
* Hình học: dùng **tọa độ nguyên** và tích có hướng để có kết quả **chính xác tuyệt đối**. Chỉ dùng `double` khi bắt buộc (giao điểm, khoảng cách), và so sánh bằng epsilon.
* GCC/Clang có sẵn `__builtin_popcount`, `__builtin_ctz`, `__builtin_clz`. C++20 có `<bit>` với `std::popcount`, `std::countr_zero`, `std::has_single_bit`, `std::bit_ceil`.
