# Randomized Algorithms

Thuật toán ngẫu nhiên dùng số ngẫu nhiên để có lời giải **đơn giản hơn, nhanh hơn**, hoặc để giải bài toán mà cách tất định khó làm (chọn mẫu từ luồng dữ liệu, ước lượng diện tích, lát cắt nhỏ nhất). Các phần đã có ở nhóm khác: Quick Sort và Quickselect với pivot ngẫu nhiên (nhóm 1, 2), Treap và Skip List (nhóm 7), Bloom Filter (nhóm 7), Miller-Rabin và Pollard's Rho (nhóm 12).

```bash
g++ -std=c++17 -Wall -Wextra -O2 01_fisher_yates_shuffle.cpp -o shuffle && ./shuffle
```

Các file dùng seed cố định nên kết quả lặp lại được. Phần kiểm thử so **tần suất thực nghiệm** với xác suất lý thuyết, có biên sai số khoảng 5–6 độ lệch chuẩn để test ổn định.

## Danh sách bài

| # | File | Thuật toán | Bài toán | Độ phức tạp | Độ khó |
|---|------|------------|----------|-------------|--------|
| 1 | `01_fisher_yates_shuffle.cpp` | **Fisher-Yates** | Xáo trộn đều, và một cách xáo trộn sai phổ biến | O(N) | Dễ |
| 2 | `02_reservoir_sampling.cpp` | **Reservoir Sampling** | Chọn K phần tử đều từ luồng không biết độ dài | O(N), O(K) bộ nhớ | Trung bình |
| 3 | `03_monte_carlo_estimation.cpp` | **Monte Carlo** | Ước lượng π, diện tích giao các hình tròn | O(N), sai số O(1/√N) | Dễ |
| 4 | `04_karger_min_cut.cpp` | **Karger** | Lát cắt nhỏ nhất toàn cục | O(N² log N · M) | Khó |
| 5 | `05_alias_method.cpp` | **Alias (Vose)** | Chọn ngẫu nhiên có trọng số O(1) | Dựng O(N), lấy mẫu O(1) | Trung bình |

## Monte Carlo hay Las Vegas?

| Loại | Kết quả | Thời gian | Ví dụ |
|------|---------|-----------|-------|
| **Las Vegas** | **Luôn đúng** | Ngẫu nhiên (thường nhanh) | Quick Sort, Quickselect, Treap |
| **Monte Carlo** | **Có thể sai** với xác suất nhỏ | Cố định | Karger, Miller-Rabin, Bloom Filter, ước lượng π |

## Ghi nhớ

* **Không dùng `rand() % k`.** `rand()` có chất lượng kém và phép `%` gây lệch phân phối (modulo bias). Dùng `std::mt19937` kết hợp `std::uniform_int_distribution` / `std::uniform_real_distribution`.
* Muốn xáo trộn thì dùng **`std::shuffle`**: nó cài đặt đúng Fisher-Yates. Tự viết thì rất dễ sai (bài 1).
* Sai số Monte Carlo giảm theo **1/√N**: muốn chính xác thêm một chữ số phải tăng số mẫu **100 lần**.
* Thuật toán Monte Carlo: **lặp lại nhiều lần độc lập** để giảm xác suất sai theo cấp số mũ (Karger lặp N² log N lần).
* Viết test cho code ngẫu nhiên: cố định seed để lặp lại được, và đặt biên sai số theo độ lệch chuẩn thay vì so bằng tuyệt đối.
