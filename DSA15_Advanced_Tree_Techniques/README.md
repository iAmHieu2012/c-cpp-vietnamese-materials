# Advanced Tree Techniques

Các kỹ thuật trong nhóm này biến bài toán trên **đường đi** hoặc **tập đỉnh bất kỳ** của cây thành những thao tác O(log N), thay vì phải duyệt cả cây mỗi lần. Kiến thức nền: Cây (nhóm 6), LCA bằng Binary Lifting và Segment Tree (nhóm 7), Euler Tour (nhóm 6, bài 34).

```bash
g++ -std=c++17 -Wall -Wextra -O2 01_heavy_light_decomposition.cpp -o hld && ./hld
```

Mọi file đều đối chiếu với cách vét cạn (đi theo con trỏ cha, BFS từng truy vấn, liệt kê mọi cây khung...) trên nhiều cây ngẫu nhiên, kể cả cây dạng đường thẳng rất sâu.

## Danh sách bài

| # | File | Kỹ thuật | Bài toán ví dụ | Độ phức tạp | Độ khó |
|---|------|----------|----------------|-------------|--------|
| 1 | `01_heavy_light_decomposition.cpp` | **Heavy-Light Decomposition** | Tổng/max trên đường đi, đổi giá trị đỉnh | O(log² N)/truy vấn | Rất khó |
| 2 | `02_centroid_decomposition.cpp` | **Centroid Decomposition** | Khoảng cách tới đỉnh đỏ gần nhất | O(log N)/thao tác | Rất khó |
| 3 | `03_dsu_on_tree.cpp` | **DSU on Tree** (gộp nhỏ vào lớn) | Số màu khác nhau trong mọi cây con | O(N log² N) | Khó |
| 4 | `04_virtual_tree.cpp` | **Cây ảo** (Virtual Tree) | Cây Steiner nối K đỉnh | O(K log N)/truy vấn | Rất khó |
| 5 | `05_path_max_binary_lifting.cpp` | Binary Lifting mang thông tin | Cạnh nặng nhất trên đường đi, MST nhỏ thứ hai | O(log N)/truy vấn | Khó |
| 6 | `06_tree_isomorphism.cpp` | **AHU** (mã chuẩn hóa) | Hai cây có cùng hình dạng không | O(N log N) | Khó |

## Chọn kỹ thuật nào?

| Truy vấn | Kỹ thuật |
|----------|----------|
| Trên **cây con** | Euler Tour + Fenwick/Segment Tree (nhóm 6, bài 34) |
| Trên **đường đi**, không cập nhật, phép kết hợp được (max, min, tổng) | Binary Lifting mang thông tin (bài 5) |
| Trên **đường đi**, **có cập nhật** | Heavy-Light Decomposition (bài 1) |
| Liên quan **khoảng cách** giữa các cặp đỉnh, đếm cặp đỉnh | Centroid Decomposition (bài 2) |
| Thống kê "trong mọi cây con" (đếm phân biệt, tần suất) | DSU on Tree (bài 3) |
| Nhiều truy vấn, mỗi truy vấn chỉ liên quan **ít đỉnh** | Cây ảo (bài 4) |

## Ghi nhớ

* Mọi đường đi từ một đỉnh lên gốc chỉ qua **O(log N) cạnh nhẹ**. Đó là lý do HLD và DSU on Tree nhanh: phần tử chỉ bị "chuyển nhà" khi kích thước ít nhất gấp đôi.
* Cây centroid chỉ cao O(log N), **dù cây gốc là đường thẳng** dài N.
* Mọi file đều duyệt bằng BFS/stack chứ không đệ quy, vì cây dạng đường thẳng 10⁵ đỉnh có thể làm tràn call stack.
* Kiểm tra đẳng cấu hai cây **không gốc**: phải chọn gốc chuẩn là **tâm** của cây. Mã của gốc tùy ý không so sánh được với nhau.
