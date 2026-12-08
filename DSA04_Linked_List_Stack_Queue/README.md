# Ngân hàng Thuật toán 4: Danh sách liên kết, Stack & Queue

Nhóm này luyện thao tác con trỏ trên danh sách liên kết (thứ dễ gây crash nhất khi phỏng vấn), cùng với hai cấu trúc tuyến tính Stack (LIFO) và Queue (FIFO). Lý thuyết nền: **Bài 4.3 (`20_DSA_Linear_Data_Structures`)** và **Bài 2.2–2.3 (con trỏ, cấp phát động)**.

```bash
g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined 10_reverse_k_group.cpp -o rkg && ./rkg
```

Khi luyện danh sách liên kết, **luôn biên dịch kèm `-fsanitize=address`**: AddressSanitizer bắt ngay lỗi dùng nút đã `delete`, rò rỉ bộ nhớ hay truy cập `nullptr` (xem Bài 7.6). Mọi file trong nhóm đều chạy sạch với Sanitizer.

## Danh sách bài

| # | File | Bài toán | Kỹ thuật | Độ khó | Độ phức tạp |
|---|------|----------|----------|--------|-------------|
| 1 | `01_singly_linked_list.cpp` | Lớp danh sách liên kết đơn RAII | Dummy node | Dễ | O(1) đầu/cuối |
| 2 | `02_reverse_linked_list.cpp` | Đảo ngược toàn bộ, đảo đoạn [l, r] | 3 con trỏ, đệ quy | Dễ | O(N) |
| 3 | `03_detect_cycle_floyd.cpp` | Phát hiện chu trình, điểm vào, độ dài | Floyd (Rùa & Thỏ) | Trung bình | O(N), O(1) bộ nhớ |
| 4 | `04_middle_of_list.cpp` | Nút giữa (thứ nhất/thứ hai) | Fast & Slow | Dễ | O(N) |
| 5 | `05_merge_two_sorted_lists.cpp` | Trộn hai danh sách đã sắp xếp | Dummy node | Dễ | O(M + N) |
| 6 | `06_remove_nth_from_end.cpp` | Xóa nút thứ N từ cuối | Hai con trỏ cách N | Trung bình | O(L) |
| 7 | `07_palindrome_linked_list.cpp` | Danh sách đối xứng, O(1) bộ nhớ | Middle + Reverse | Trung bình | O(N) |
| 8 | `08_intersection_of_two_lists.cpp` | Nút giao của hai danh sách | Đổi đường đi | Dễ | O(M + N) |
| 9 | `09_add_two_numbers.cpp` | Cộng hai số lớn dạng danh sách | Mô phỏng + carry | Trung bình | O(max(M, N)) |
| 10 | `10_reverse_k_group.cpp` | Đảo từng nhóm K nút | Đảo đoạn | Khó | O(N) |
| 11 | `11_doubly_linked_list.cpp` | Danh sách liên kết đôi | Sentinel vòng | Trung bình | O(1) chèn/xóa |
| 12 | `12_lru_cache.cpp` | LRU Cache | Hash Map + List đôi | Trung bình | O(1) |
| 13 | `13_sort_linked_list.cpp` | Sắp xếp danh sách liên kết | Merge Sort (2 kiểu) | Trung bình | O(N log N) |
| 14 | `14_copy_list_random_pointer.cpp` | Sao chép sâu có con trỏ random | Hash Map, đan xen | Trung bình | O(N) |
| 15 | `15_stack_implementations.cpp` | Stack bằng mảng động và danh sách | Gấp đôi sức chứa | Dễ | O(1) khấu hao |
| 16 | `16_balanced_parentheses.cpp` | Ngoặc hợp lệ, đoạn hợp lệ dài nhất | Stack | Dễ / Khó | O(N) |
| 17 | `17_infix_to_postfix.cpp` | Trung tố → hậu tố | Shunting-yard | Trung bình | O(N) |
| 18 | `18_evaluate_expression.cpp` | Tính biểu thức hậu tố và trung tố | Hai stack | Trung bình | O(N) |
| 19 | `19_min_stack.cpp` | Stack có `get_min()` O(1) | Lưu kèm min | Dễ | O(1) |
| 20 | `20_queue_using_two_stacks.cpp` | Queue bằng hai stack | Khấu hao | Dễ | O(1) khấu hao |
| 21 | `21_circular_queue.cpp` | Hàng đợi vòng (Ring Buffer) | Chỉ số modulo | Dễ | O(1) |
| 22 | `22_stack_using_queue.cpp` | Stack bằng một queue | Xoay queue | Dễ | push O(N) |
| 23 | `23_decode_string.cpp` | Giải mã `3[a2[c]]` | Hai stack | Trung bình | O(kết quả) |
| 24 | `24_stock_span.cpp` | Stock Span (online) | Monotonic Stack | Trung bình | O(1) khấu hao |
| 25 | `25_josephus_problem.cpp` | Bài toán Josephus | Queue, truy hồi | Trung bình | O(N) |

## Bộ công cụ cho danh sách liên kết

| Kỹ thuật | Dùng khi | Bài |
|----------|----------|-----|
| **Dummy node** (nút giả trước head) | Có thể phải xóa/thay đổi chính head | 1, 5, 6, 10 |
| **Fast & Slow** | Tìm giữa, phát hiện chu trình, chia đôi | 3, 4, 7, 13 |
| **Hai con trỏ cách nhau K** | Phần tử thứ K từ cuối | 6 |
| **Đảo ngược tại chỗ** (prev, cur, next) | Đảo toàn bộ hoặc từng đoạn | 2, 7, 10 |
| **Hash Map nút → thông tin** | Cần tra cứu theo địa chỉ nút | 12, 14 |

## Ghi nhớ

* Luôn **lưu `cur->next` trước khi sửa nó**. Mất tham chiếu tới phần còn lại của danh sách là lỗi số 1.
* Trước khi đọc `p->next->next`, phải kiểm tra cả `p` và `p->next` khác `nullptr`.
* Nút cấp phát bằng `new` phải được `delete` đúng một lần. Danh sách có chu trình không thể giải phóng bằng vòng lặp `while (h)` thông thường.
* Phân tích **khấu hao (amortized)**: một thao tác riêng lẻ có thể tốn O(N), nhưng nếu tổng chi phí của N thao tác là O(N) thì trung bình mỗi thao tác vẫn là O(1) (bài 15, 20, 24).
* Trong thực tế hãy dùng `std::list`, `std::forward_list`, `std::stack`, `std::queue`, `std::deque`. Tự cài đặt chỉ để hiểu cơ chế và để phỏng vấn.
