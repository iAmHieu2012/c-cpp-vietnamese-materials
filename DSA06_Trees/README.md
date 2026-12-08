# Ngân hàng Thuật toán 6: Cây (Trees), BST & Heap

Cây là cấu trúc mà đệ quy thể hiện rõ sức mạnh nhất: gần như mọi bài toán đều theo khuôn mẫu **"giải cho hai cây con, rồi kết hợp tại nút hiện tại"**. Nhóm này gồm duyệt cây, các bài toán trên cây nhị phân, cây nhị phân tìm kiếm (BST), cây tự cân bằng AVL và Heap. Lý thuyết nền: **Bài 4.4 (`21_DSA_Trees`)** và **Bài 2.6 (`12_Recursion_and_Backtracking`)**.

```bash
g++ -std=c++17 -Wall -Wextra -g -fsanitize=address,undefined 24_avl_tree.cpp -o avl && ./avl
```

Các file dùng chung một hàm `build()` để dựng cây từ mảng theo tầng, giống định dạng của LeetCode: `{1, 2, 3, NUL, 4}` (trong đó `NUL` là nút rỗng). Mỗi file đều tự giải phóng cây và chạy sạch với AddressSanitizer.

## Danh sách bài

### Duyệt cây & bài toán trên cây nhị phân

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 1 | `01_binary_tree_traversals.cpp` | Pre/In/Post/Level-order | Dễ | O(N) |
| 2 | `02_iterative_traversals.cpp` | Duyệt không đệ quy bằng stack | Trung bình | O(N) |
| 3 | `03_level_order_zigzag.cpp` | Theo tầng, zigzag, độ rộng lớn nhất | Trung bình | O(N) |
| 4 | `04_morris_traversal.cpp` | Morris Traversal | Khó | O(N), O(1) bộ nhớ |
| 5 | `05_height_size_leaves.cpp` | Chiều cao, số nút, số lá, độ sâu nhỏ nhất | Dễ | O(N) |
| 6 | `06_diameter.cpp` | Đường kính cây | Dễ | O(N) |
| 7 | `07_balanced_tree_check.cpp` | Kiểm tra cây cân bằng | Dễ | O(N) |
| 8 | `08_same_and_symmetric_tree.cpp` | Cây giống nhau, đối xứng, cây con | Dễ | O(N) |
| 9 | `09_invert_tree.cpp` | Lật cây (ảnh gương) | Dễ | O(N) |
| 10 | `10_path_sum.cpp` | Tổng đường đi I, II, III | Trung bình | O(N) |
| 11 | `11_max_path_sum.cpp` | Tổng đường đi lớn nhất | Khó | O(N) |
| 12 | `12_tree_views.cpp` | Nhìn từ trái/phải/trên/dưới | Trung bình | O(N log N) |
| 13 | `13_vertical_order.cpp` | Duyệt theo cột dọc | Khó | O(N log N) |
| 14 | `14_build_from_traversals.cpp` | Dựng cây từ Pre+In, Post+In | Trung bình | O(N) |
| 15 | `15_serialize_deserialize.cpp` | Tuần tự hóa / khôi phục cây | Khó | O(N) |
| 16 | `16_lca_binary_tree.cpp` | LCA trong cây nhị phân | Trung bình | O(N) |
| 29 | `29_boundary_traversal.cpp` | Duyệt biên cây | Trung bình | O(N) |
| 30 | `30_count_complete_tree_nodes.cpp` | Đếm nút cây đầy đủ | Trung bình | O(log² N) |
| 31 | `31_flatten_to_list.cpp` | Duỗi cây thành danh sách | Trung bình | O(N), O(1) bộ nhớ |
| 32 | `32_nodes_at_distance_k.cpp` | Các nút cách target K cạnh | Trung bình | O(N) |
| 33 | `33_expression_tree.cpp` | Cây biểu thức | Trung bình | O(N) |
| 34 | `34_euler_tour_subtree.cpp` | Euler Tour: tổ tiên O(1), tổng cây con | Trung bình | O(N) + O(1)/truy vấn |

### Cây nhị phân tìm kiếm (BST) & cây cân bằng

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 17 | `17_bst_operations.cpp` | Thêm, tìm, xóa (3 trường hợp) | Trung bình | O(H) |
| 18 | `18_validate_bst.cpp` | Kiểm tra BST hợp lệ | Trung bình | O(N) |
| 19 | `19_kth_smallest_bst.cpp` | Nhỏ thứ K, Order Statistic Tree | Trung bình | O(H) |
| 20 | `20_lca_bst.cpp` | LCA trong BST | Dễ | O(H) |
| 21 | `21_sorted_array_to_bst.cpp` | Dựng BST cân bằng, cân bằng lại BST | Dễ | O(N) |
| 22 | `22_bst_iterator.cpp` | BST Iterator | Trung bình | O(1) khấu hao |
| 23 | `23_floor_ceil_bst.cpp` | Floor/Ceil, đếm khóa trong khoảng | Trung bình | O(H) |
| 24 | `24_avl_tree.cpp` | **Cây AVL** (4 phép xoay) | Khó | O(log N) |
| 35 | `35_recover_bst.cpp` | Khôi phục BST bị đổi chỗ 2 nút | Khó | O(N) |

### Heap & hàng đợi ưu tiên

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 25 | `25_binary_heap.cpp` | Min-Heap trên mảng, build_heap O(N) | Trung bình | O(log N) |
| 26 | `26_kth_largest_heap.cpp` | Lớn thứ K trong luồng dữ liệu | Dễ | O(log K) |
| 27 | `27_top_k_frequent.cpp` | K phần tử xuất hiện nhiều nhất | Trung bình | O(N log K) / O(N) |
| 28 | `28_median_stream.cpp` | Trung vị luồng dữ liệu (hai heap) | Khó | O(log N) |

## Khuôn mẫu "hàm trả về A, nhưng cập nhật đáp án B"

Rất nhiều bài khó trên cây (đường kính, tổng đường đi lớn nhất, kiểm tra cân bằng) có chung một dạng:

```cpp
// Trả về thông tin của NHÁNH đi xuống (để nút cha dùng),
// đồng thời cập nhật đáp án toàn cục cho đường đi "uốn" tại nút hiện tại.
int dfs(TreeNode *n, int &best) {
    if (!n) return 0;
    int l = dfs(n->left, best), r = dfs(n->right, best);
    best = std::max(best, l + r + /* đóng góp của n */);
    return /* nhánh tốt nhất đi qua n */ 1 + std::max(l, r);
}
```

## Ghi nhớ

* BST chỉ cho O(log N) khi cây **cân bằng**. Chèn dãy đã sắp xếp vào BST thường sẽ tạo ra danh sách liên kết O(N). Trong thực tế hãy dùng `std::set`/`std::map` (cây đỏ đen).
* Kiểm tra BST phải xét **toàn bộ cây con**, không chỉ con trực tiếp (bài 18).
* Cây lệch sâu 10⁵ tầng có thể **tràn call stack** khi duyệt đệ quy. Khi đó dùng bản lặp (bài 2) hoặc Morris (bài 4).
* Tìm phần tử **lớn** thứ K dùng **Min**-Heap cỡ K, tìm phần tử **nhỏ** thứ K dùng **Max**-Heap cỡ K.
* `std::priority_queue` mặc định là **Max**-Heap. Muốn Min-Heap thì dùng `std::priority_queue<T, std::vector<T>, std::greater<T>>`.
