# Ngân hàng Thuật toán 7: Cấu trúc dữ liệu nâng cao

Khi dữ liệu **vừa thay đổi vừa bị truy vấn liên tục**, mảng cộng dồn hay vét cạn không còn đủ nhanh. Nhóm này gồm các cấu trúc chuyên trả lời truy vấn đoạn, truy vấn trên cây và truy vấn tập hợp trong O(log N) hoặc tốt hơn: DSU, Fenwick, Segment Tree, Sparse Table, Binary Lifting, Treap, Skip List... Lý thuyết nền: **Bài 4.4–4.6 (`21_DSA_Trees`, `22_DSA_Hash_Table`, `23_DSA_Graph_Algorithms`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 07_segment_tree_lazy.cpp -o seg && ./seg
```

Mọi file đều có test ngẫu nhiên đối chiếu với cách vét cạn qua hàng chục nghìn thao tác.

## Danh sách bài

| # | File | Cấu trúc / Bài toán | Độ khó | Cập nhật | Truy vấn |
|---|------|---------------------|--------|----------|----------|
| 1 | `01_disjoint_set_union.cpp` | **DSU** (nén đường + hợp theo kích thước) | Trung bình | O(α(N)) | O(α(N)) |
| 2 | `02_dsu_applications.cpp` | Số đảo, cạnh thừa, gộp tài khoản | Trung bình | — | — |
| 3 | `03_fenwick_tree.cpp` | **Fenwick**: cập nhật điểm, tổng đoạn | Trung bình | O(log N) | O(log N) |
| 4 | `04_fenwick_range_update.cpp` | Fenwick: cộng đoạn, tổng đoạn | Khó | O(log N) | O(log N) |
| 5 | `05_fenwick_2d.cpp` | Fenwick 2 chiều | Trung bình | O(log² N) | O(log² N) |
| 6 | `06_segment_tree.cpp` | **Segment Tree** tổng quát (sum/min/max/gcd) | Trung bình | O(log N) | O(log N) |
| 7 | `07_segment_tree_lazy.cpp` | Segment Tree **Lazy Propagation** | Khó | O(log N) | O(log N) |
| 8 | `08_segment_tree_max_subarray.cpp` | Segment Tree nút nhiều thông tin | Khó | O(log N) | O(log N) |
| 9 | `09_sparse_table_rmq.cpp` | **Sparse Table** (RMQ) | Trung bình | không | O(1) |
| 10 | `10_sqrt_decomposition.cpp` | Chia căn | Trung bình | O(√N) | O(√N) |
| 11 | `11_mo_algorithm.cpp` | **Thuật toán Mo** (offline) | Khó | — | O((N+Q)√N) tổng |
| 12 | `12_lca_binary_lifting.cpp` | **LCA Binary Lifting**, tổ tiên thứ K | Khó | — | O(log N) |
| 13 | `13_count_smaller_after_self.cpp` | Fenwick + nén tọa độ | Khó | — | O(N log N) tổng |
| 14 | `14_skip_list.cpp` | **Skip List** | Khó | O(log N) kỳ vọng | O(log N) kỳ vọng |
| 15 | `15_persistent_segment_tree.cpp` | **Persistent Segment Tree**: nhỏ thứ K trong đoạn | Rất khó | — | O(log N) |
| 16 | `16_fenwick_order_statistics.cpp` | Fenwick làm tập có thứ tự (rank, kth) | Khó | O(log V) | O(log V) |
| 17 | `17_treap.cpp` | **Treap** (split/merge) | Khó | O(log N) kỳ vọng | O(log N) kỳ vọng |
| 18 | `18_trie_max_xor.cpp` | Binary Trie: XOR lớn nhất | Trung bình | O(31) | O(31) |
| 19 | `19_dsu_offline_queries.cpp` | DSU + xử lý truy vấn offline | Khó | — | O((M+Q) α) |
| 20 | `20_bloom_filter.cpp` | **Bloom Filter** (xác suất) | Trung bình | O(k) | O(k) |

## Chọn cấu trúc nào?

| Nhu cầu | Lựa chọn |
|---------|----------|
| Gộp nhóm, hỏi "cùng nhóm không?" | DSU |
| Tổng đoạn + cập nhật điểm, code ngắn | Fenwick |
| Min/max/gcd đoạn + cập nhật | Segment Tree |
| Cập nhật **cả đoạn** + truy vấn đoạn | Segment Tree Lazy (hoặc Fenwick 2 cây nếu chỉ có cộng/tổng) |
| Mảng **không đổi**, min/max đoạn rất nhiều lần | Sparse Table (O(1)) |
| Truy vấn đoạn "khó ghép" (số giá trị phân biệt...), biết trước mọi truy vấn | Thuật toán Mo |
| Truy vấn trên cây: LCA, khoảng cách, tổ tiên thứ K | Binary Lifting |
| Truy vấn cây con | Euler Tour + Fenwick/Segment Tree (nhóm 6, bài 34) |
| Tập có thứ tự cần `rank`/`kth` | Treap, Fenwick (khi giá trị nhỏ), hoặc `__gnu_pbds::tree` của GCC |
| Kiểm tra thuộc tập với rất ít bộ nhớ, chấp nhận sai số | Bloom Filter |

## Ghi nhớ

* **Nén tọa độ** (sắp xếp, khử trùng, `lower_bound`) giúp đưa giá trị lớn (10⁹, số âm) về chỉ số 0..N−1 để dùng được Fenwick/Segment Tree.
* Fenwick đánh số từ **1**. Lỗi phổ biến nhất là quên `+1` khi chuyển từ chỉ số mảng (từ 0) sang chỉ số Fenwick.
* Segment Tree đệ quy cần mảng **4N** nút. Bản từ dưới lên (bài 6) chỉ cần **2N**.
* Lazy Propagation: **luôn `push` trước khi đi xuống con** và **`pull` sau khi quay lên**. Quên một trong hai là sai ngay.
* Sparse Table chỉ đúng với phép **idempotent** (`min`, `max`, `gcd`, `&`, `|`), vì hai đoạn có thể chồng nhau. Không dùng cho tổng.
* Thêm phần tử vào `std::vector` có thể làm nó cấp phát lại vùng nhớ. Khi đó mọi **tham chiếu/con trỏ** tới phần tử cũ đều bị treo, nên hãy giữ **chỉ số** thay vì tham chiếu (bài 15, nhóm 5 bài 12).
