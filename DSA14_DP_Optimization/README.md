# DP Optimization

Nhiều bài Quy hoạch động có công thức đúng nhưng **quá chậm**: O(N²) hoặc O(N³) với N tới 10⁵. Các kỹ thuật trong nhóm này giữ nguyên công thức DP, nhưng khai thác **cấu trúc đặc biệt** của hàm chi phí để bỏ bớt phép thử. Nhờ vậy độ phức tạp giảm xuống O(N), O(N log N) hoặc O(N²). Kiến thức nền: **Quy hoạch động** (nhóm 9), Monotonic Deque (nhóm 3, bài 12), Segment Tree (nhóm 7).

```bash
g++ -std=c++17 -Wall -Wextra -O2 02_convex_hull_trick.cpp -o cht && ./cht
```

Mọi file đều đối chiếu bản tối ưu với bản DP thông thường trên hàng trăm bộ dữ liệu ngẫu nhiên.

## Danh sách bài

| # | File | Kỹ thuật | Dạng công thức | Trước → Sau | Độ khó |
|---|------|----------|----------------|-------------|--------|
| 1 | `01_monotonic_queue_dp.cpp` | Hàng đợi đơn điệu | `dp[i] = a[i] + max(dp[j])`, j trong cửa sổ trượt | O(NK) → O(N) | Trung bình |
| 2 | `02_convex_hull_trick.cpp` | **Convex Hull Trick** | `dp[i] = min(dp[j] + b[j]·x[i])`, hệ số góc và x đơn điệu | O(N²) → O(N) | Khó |
| 3 | `03_li_chao_tree.cpp` | **Li Chao Tree** | Như bài 2 nhưng không cần đơn điệu | O(N²) → O(N log X) | Khó |
| 4 | `04_divide_conquer_dp.cpp` | **Chia để trị** | `dp[g][i] = min(dp[g-1][j] + C(j, i))`, điểm chia tối ưu tăng dần | O(KN²) → O(KN log N) | Khó |
| 5 | `05_knuth_optimization.cpp` | **Knuth** | DP khoảng, `opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j]` | O(N³) → O(N²) | Khó |
| 6 | `06_aliens_trick.cpp` | **Aliens / WQS / Lagrange** | Ràng buộc "đúng K lần", f(K) lõm | O(NK) → O(N log V) | Rất khó |

## Nhận diện kỹ thuật

| Dấu hiệu | Kỹ thuật |
|----------|----------|
| `j` chạy trong một **cửa sổ trượt** theo `i` | Hàng đợi đơn điệu |
| Khai triển ra được dạng `dp[j] + m(j)·x(i) + ...` (tích của một hàm theo j và một hàm theo i) | Convex Hull Trick / Li Chao |
| Chia mảng thành K nhóm, chi phí nhóm "lồi" (ví dụ bình phương tổng) | Chia để trị |
| DP khoảng chọn điểm chia k, chi phí là tổng đoạn | Knuth |
| Trạng thái có thêm chiều "đã dùng bao nhiêu lần", và đáp án lõm/lồi theo số lần | Aliens Trick |

## Ghi nhớ

* Các kỹ thuật này đều cần **chứng minh điều kiện** (đơn điệu của điểm chia, tính lồi, bất đẳng thức tứ giác). Không chắc thì viết bản DP thường rồi đối chiếu trên dữ liệu ngẫu nhiên, đúng như các file trong nhóm làm.
* Convex Hull Trick so sánh giao điểm bằng **phép nhân chéo**, không chia số thực, để tránh sai số. Tích có thể vượt `long long`, nên dùng `__int128` (bài 2).
* Aliens Trick: khi có nhiều lựa chọn cùng giá trị, phải **phá hòa nhất quán** (ở đây là chọn ít giao dịch hơn), nếu không Binary Search có thể hỏng.
