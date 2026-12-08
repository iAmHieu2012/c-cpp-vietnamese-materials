# Advanced Strings

Nhóm này nối tiếp nhóm 5 với các cấu trúc chuỗi mạnh hơn: trả lời mọi câu hỏi về **chuỗi con** trong thời gian tuyến tính, liệt kê mọi palindrome **phân biệt**, tìm mẫu trên **ma trận 2 chiều**, và phân tích Lyndon.

```bash
g++ -std=c++17 -Wall -Wextra -O2 01_suffix_automaton.cpp -o sam && ./sam
```

Mọi file đều đối chiếu với cách liệt kê trực tiếp mọi chuỗi con, mọi vị trí hoặc mọi phép xoay trên hàng trăm chuỗi ngẫu nhiên.

## Danh sách bài

| # | File | Cấu trúc / Thuật toán | Trả lời được | Độ phức tạp | Độ khó |
|---|------|------------------------|--------------|-------------|--------|
| 1 | `01_suffix_automaton.cpp` | **Suffix Automaton** | Số chuỗi con phân biệt, số lần xuất hiện, chuỗi con chung dài nhất | O(N·Σ) | Rất khó |
| 2 | `02_palindromic_tree.cpp` | **Cây Palindrome** (Eertree) | Mọi palindrome phân biệt và số lần xuất hiện | O(N·Σ) | Khó |
| 3 | `03_hashing_2d.cpp` | Băm 2 chiều | Tìm ma trận mẫu trong ma trận lớn | O(NM) | Trung bình |
| 4 | `04_lyndon_duval.cpp` | **Phân tích Lyndon** (Duval) | Phân tích thành từ Lyndon, phép xoay nhỏ nhất | O(N) | Khó |

## So sánh với nhóm 5

| Câu hỏi | Nhóm 5 | Nhóm này |
|---------|--------|----------|
| Số chuỗi con phân biệt | Suffix Array + LCP, O(N log N) | Suffix Automaton, O(N) |
| Chuỗi con chung dài nhất của hai chuỗi | DP O(N·M) (nhóm 9, bài 16) | Suffix Automaton, O(N + M) |
| Palindrome | Manacher: đếm theo **vị trí** | Eertree: liệt kê palindrome **phân biệt** |
| Phép xoay nhỏ nhất | Thuật toán hai con trỏ (bài 25) | Duval trên s + s |

## Ghi nhớ

* Suffix Automaton có tối đa **2N − 1 trạng thái** (file có kiểm chứng điều này). Thao tác `clone` là phần dễ sai nhất.
* Khi thêm phần tử mới vào `std::vector` (ví dụ `st_.push_back(st_[q])`), mọi tham chiếu cũ tới phần tử có thể bị treo do vector cấp phát lại vùng nhớ. Code trong nhóm luôn truy cập lại bằng chỉ số.
* Hash có thể va chạm. Bài 3 dùng modulo 2⁶¹ − 1, và vẫn **kiểm tra lại trực tiếp** khi hash trùng.
