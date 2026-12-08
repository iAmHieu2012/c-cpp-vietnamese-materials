# Ngân hàng Thuật toán 10: Tham lam (Greedy)

Thuật toán tham lam đưa ra quyết định **tốt nhất tại thời điểm hiện tại** và không bao giờ quay lại sửa. Code thường rất ngắn và nhanh, nhưng **chỉ đúng khi chứng minh được**. Một chiến lược tham lam "nghe có vẻ hợp lý" rất hay sai. Lý thuyết nền: **Bài 4.7 (`24_DSA_Algorithm_Design_Paradigms`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 04_huffman_coding.cpp -o huffman && ./huffman
```

Mọi file trong nhóm đều **kiểm chứng chiến lược tham lam bằng vét cạn** trên hàng trăm bộ dữ liệu ngẫu nhiên. Bài 1, 2 và 6 còn có phản ví dụ cho các chiến lược tham lam SAI.

## Danh sách bài

| # | File | Bài toán | Chiến lược tham lam | Độ khó | Độ phức tạp |
|---|------|----------|---------------------|--------|-------------|
| 1 | `01_activity_selection.cpp` | Chọn nhiều cuộc họp nhất | Kết thúc **sớm nhất** trước | Dễ | O(N log N) |
| 2 | `02_fractional_knapsack.cpp` | Túi phân số | Mật độ giá trị/khối lượng cao nhất | Dễ | O(N log N) |
| 3 | `03_job_sequencing_deadlines.cpp` | Xếp việc có hạn chót | Lợi nhuận cao trước, khe **muộn nhất** còn trống (DSU) | Trung bình | O(N log N) |
| 4 | `04_huffman_coding.cpp` | **Mã Huffman** (nén + giải nén) | Gộp hai nút tần suất nhỏ nhất | Trung bình | O(K log K) |
| 5 | `05_minimum_platforms.cpp` | Số sân ga / phòng họp tối thiểu | Quét sự kiện, Min-Heap | Trung bình | O(N log N) |
| 6 | `06_coin_greedy_vs_dp.cpp` | Đổi tiền: khi nào tham lam đúng | Mệnh giá lớn nhất + kiểm tra hệ chuẩn | Trung bình | O(K·c_max) |
| 7 | `07_gas_station.cpp` | Trạm xăng trên đường vòng | Hết xăng thì xuất phát lại từ trạm kế | Trung bình | O(N) |
| 8 | `08_non_overlapping_intervals.cpp` | Xóa ít khoảng nhất, ít mũi tên nhất | Activity Selection đội lốt | Trung bình | O(N log N) |
| 9 | `09_candy_distribution.cpp` | Chia kẹo | Hai lượt trái→phải, phải→trái | Khó | O(N) |
| 10 | `10_task_scheduler.cpp` | Lập lịch CPU có thời gian hồi | Loại nhiều nhất quyết định khung | Trung bình | O(N) |
| 11 | `11_boats_to_save_people.cpp` | Thuyền cứu hộ | Nặng nhất ghép nhẹ nhất | Trung bình | O(N log N) |
| 12 | `12_largest_number_concat.cpp` | Ghép thành số lớn nhất | Comparator `a+b > b+a` | Trung bình | O(N log N) |
| 13 | `13_min_cost_connect_ropes.cpp` | Nối dây chi phí nhỏ nhất | Nối hai sợi ngắn nhất | Dễ | O(N log N) |
| 14 | `14_interval_covering.cpp` | Phủ đoạn bằng ít khoảng nhất | Chọn đoạn vươn **xa nhất** | Trung bình | O(N + T) |
| 15 | `15_queue_reconstruction.cpp` | Dựng lại hàng theo chiều cao | Xếp người cao trước, chèn vào vị trí k | Trung bình | O(N²) |

## Làm sao biết tham lam đúng?

1. **Lập luận trao đổi (Exchange Argument)**: lấy một lời giải tối ưu bất kỳ khác lựa chọn tham lam, rồi chứng minh có thể "đổi" sang lựa chọn tham lam mà không làm kết quả tệ đi (bài 1, 4, 13).
2. **Tham lam luôn đi trước (Greedy Stays Ahead)**: sau mỗi bước, lời giải tham lam luôn tốt ít nhất bằng mọi lời giải khác (bài 14).
3. **Kiểm chứng bằng máy**: viết một bản vét cạn nhỏ và so sánh trên dữ liệu ngẫu nhiên, như mọi file trong nhóm này. Đây là cách nhanh nhất để phát hiện tham lam sai trước khi nộp bài.

## Tham lam hay Quy hoạch động?

| Bài toán | Tham lam | Phải dùng DP |
|----------|----------|--------------|
| Cái túi | Được cắt vật (bài 2) | Không được cắt (nhóm 9, bài 6) |
| Đổi tiền | Hệ tiền chuẩn: VND, USD (bài 6) | Hệ bất kỳ như {1, 3, 4} (nhóm 9, bài 4) |
| Chọn khoảng thời gian | Mọi việc giá trị như nhau (bài 1) | Việc có lợi nhuận khác nhau (nhóm 9, bài 48) |
| Nhảy xa | Số bước ít nhất (nhóm 9, bài 32) | — |

## Ghi nhớ

* Gần như mọi bài tham lam đều bắt đầu bằng **sắp xếp**. Câu hỏi quan trọng nhất là **sắp theo tiêu chí nào**.
* Các bài về khoảng thời gian thường sắp theo **điểm kết thúc**, không phải điểm bắt đầu.
* Cẩn thận khoảng **đóng** `[s, e]` hay **nửa mở** `[s, e)`. Hai khoảng chạm nhau tại một điểm có tính là chồng nhau không? (bài 8)
* `std::priority_queue` là công cụ chính của tham lam "luôn lấy phần tử tốt nhất hiện có" (bài 4, 5, 13).
