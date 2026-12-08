# Ngân hàng Thuật toán 2: Tìm kiếm (Searching)

Nhóm này tập trung vào **Binary Search** và các biến thể. Binary Search là kỹ thuật được dùng nhiều nhất trong phỏng vấn và lập trình thi đấu, nhưng cũng dễ viết sai nhất (vòng lặp vô hạn, lệch 1 đơn vị, tràn số). Lý thuyết nền: **Bài 4.2 (`19_DSA_Sorting_and_Searching`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 03_lower_upper_bound.cpp -o lub && ./lub
```

## Danh sách bài

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 1 | `01_linear_search.cpp` | Linear Search và Sentinel Search | Dễ | O(N) |
| 2 | `02_binary_search.cpp` | Binary Search: vòng lặp và đệ quy | Dễ | O(log N) |
| 3 | `03_lower_upper_bound.cpp` | Tự cài `lower_bound`/`upper_bound`, đếm số lần xuất hiện | Dễ | O(log N) |
| 4 | `04_search_rotated_array.cpp` | Tìm trong mảng sắp xếp bị xoay, tìm điểm xoay | Trung bình | O(log N) |
| 5 | `05_find_peak_element.cpp` | Tìm phần tử đỉnh trong mảng không sắp xếp | Trung bình | O(log N) |
| 6 | `06_integer_sqrt.cpp` | Căn bậc hai nguyên tới 10^18, căn bậc ba số thực | Dễ | O(log N) |
| 7 | `07_ternary_search.cpp` | Ternary Search cực trị hàm đơn đỉnh, đỉnh mảng Bitonic | Trung bình | O(log N) |
| 8 | `08_exponential_search.cpp` | Exponential Search trên dãy không biết độ dài | Trung bình | O(log p) |
| 9 | `09_interpolation_search.cpp` | Interpolation Search | Trung bình | TB O(log log N) |
| 10 | `10_bs_answer_aggressive_cows.cpp` | Binary Search on Answer: Aggressive Cows | Trung bình | O(N log X) |
| 11 | `11_bs_answer_split_array.cpp` | Binary Search on Answer: chia sách / Split Array | Trung bình | O(N log S) |
| 12 | `12_median_two_sorted_arrays.cpp` | Trung vị của hai mảng đã sắp xếp | Khó | O(log min(M, N)) |
| 13 | `13_kth_smallest_sorted_matrix.cpp` | Phần tử nhỏ thứ K trong ma trận hàng/cột tăng dần | Khó | O(N log X) |
| 14 | `14_quickselect.cpp` | Quickselect (phần tử nhỏ thứ K, `std::nth_element`) | Trung bình | TB O(N) |
| 15 | `15_search_insert_and_closest.cpp` | Vị trí chèn, phần tử gần nhất, K phần tử gần nhất | Trung bình | O(log N + K) |

## Khuôn mẫu Binary Search không bao giờ sai

Hầu hết bài toán đều quy về: **tìm vị trí đầu tiên mà vị từ `ok(x)` chuyển từ `false` sang `true`**, với `ok` đơn điệu (`false false ... false true true ... true`).

```cpp
// Tìm x nhỏ nhất trong [lo, hi] có ok(x) == true (giả sử ok(hi) == true)
while (lo < hi) {
    long long mid = lo + (hi - lo) / 2; // làm tròn XUỐNG
    if (ok(mid)) hi = mid;              // mid có thể là đáp án -> giữ lại
    else lo = mid + 1;                  // mid chắc chắn không phải đáp án
}
// lo == hi là đáp án

// Tìm x LỚN NHẤT có ok(x) == true (ok dạng true ... true false ... false)
while (lo < hi) {
    long long mid = lo + (hi - lo + 1) / 2; // làm tròn LÊN, nếu không sẽ lặp vô hạn khi hi = lo + 1
    if (ok(mid)) lo = mid;
    else hi = mid - 1;
}
```

## Nhận diện "Binary Search on Answer"

Đề bài có dạng **"tìm giá trị nhỏ nhất/lớn nhất sao cho ... thỏa mãn"**, và:

1. Nếu biết trước đáp án `X`, ta kiểm tra được "có làm được với `X` không?" một cách dễ dàng (thường bằng tham lam O(N)).
2. Tính đơn điệu: làm được với `X` thì cũng làm được với mọi `X` lớn hơn (hoặc nhỏ hơn).

Ví dụ: bài 10, bài 11, chọn tốc độ ăn chuối nhỏ nhất (Koko Eating Bananas), sức chứa tàu nhỏ nhất để giao hàng trong D ngày.

## Ghi nhớ

* `mid = (lo + hi) / 2` tràn số khi `lo + hi > INT_MAX`. Luôn viết `lo + (hi - lo) / 2`.
* Quyết định rõ đoạn tìm kiếm là **đóng `[lo, hi]`** (lặp khi `lo <= hi`) hay **nửa mở `[lo, hi)`** (lặp khi `lo < hi`), rồi giữ nhất quán.
* `(long long)sqrt((double)n)` có thể sai một đơn vị với `n` lớn. Dùng Binary Search số nguyên (bài 6).
* Tìm kiếm trên số thực: lặp một **số lần cố định** (60–100 lần) thay vì `while (hi - lo > eps)`, để tránh lặp vô hạn do sai số làm tròn.
* STL có sẵn: `std::binary_search`, `std::lower_bound`, `std::upper_bound`, `std::equal_range`, `std::partition_point`, `std::nth_element`.
