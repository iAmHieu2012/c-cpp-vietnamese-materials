# Advanced Graphs

Nhóm này nối tiếp nhóm 8 với các thuật toán đồ thị ít gặp hơn nhưng rất mạnh: phân công tối ưu O(N³), đường đi ngắn nhất mọi cặp trên đồ thị thưa có cạnh âm, một cách tiếp cận khác cho luồng cực đại, chu trình trung bình nhỏ nhất, cây chi phối và lát cắt nhỏ nhất toàn cục tất định.

```bash
g++ -std=c++17 -Wall -Wextra -O2 01_hungarian_algorithm.cpp -o hungarian && ./hungarian
```

Mọi file đều đối chiếu với một cách giải khác: vét cạn hoán vị, Floyd-Warshall, Edmonds-Karp, liệt kê chu trình, xóa từng đỉnh để kiểm tra, thử mọi lát cắt.

## Danh sách bài

| # | File | Thuật toán | Bài toán | Độ phức tạp | Độ khó |
|---|------|------------|----------|-------------|--------|
| 1 | `01_hungarian_algorithm.cpp` | **Hungary** (Kuhn-Munkres) | Phân công N người M việc chi phí nhỏ nhất | O(N²M) | Rất khó |
| 2 | `02_johnson_all_pairs.cpp` | **Johnson** | Đường ngắn nhất mọi cặp, cạnh âm, đồ thị thưa | O(NM log N) | Khó |
| 3 | `03_push_relabel_max_flow.cpp` | **Push-Relabel** | Luồng cực đại không dùng đường tăng | O(V² √E) | Rất khó |
| 4 | `04_min_mean_cycle.cpp` | **Karp** | Chu trình có trung bình trọng số nhỏ nhất | O(NM) | Khó |
| 5 | `05_dominator_tree.cpp` | **Cây chi phối** (Cooper-Harvey-Kennedy) | Đỉnh bắt buộc phải đi qua | O(NM) | Rất khó |
| 6 | `06_stoer_wagner_min_cut.cpp` | **Stoer-Wagner** | Lát cắt nhỏ nhất toàn cục có trọng số | O(N³) | Khó |

## Liên hệ với nhóm 8

| Bài toán | Nhóm 8 | Nhóm này |
|----------|--------|----------|
| Phân công | Min Cost Max Flow (bài 43) | Hungary, nhanh và gọn hơn cho đồ thị hai phía đầy đủ |
| Đường ngắn nhất mọi cặp | Floyd-Warshall O(N³) (bài 17) | Johnson O(NM log N), tốt khi đồ thị thưa |
| Luồng cực đại | Edmonds-Karp, Dinic (bài 29, 30) | Push-Relabel |
| Lát cắt nhỏ nhất | s-t qua Max Flow (bài 31); Karger ngẫu nhiên (nhóm 18) | Stoer-Wagner toàn cục, tất định |

## Ghi nhớ

* **Thế vị (potential)** là ý tưởng chung của thuật toán Hungary, Johnson và Min Cost Flow. Cộng h[u] − h[v] vào trọng số cạnh (u, v) làm mọi đường đi s → t thay đổi cùng một hằng số, nên không đổi đường ngắn nhất. Nhờ vậy có thể khử cạnh âm.
* Kết quả là **phân số** (trung bình chu trình) thì nên lưu tử/mẫu số nguyên và so sánh bằng nhân chéo, đừng dùng `double`.
* Thuật toán Hungary trong bài 1 cho phép số người N ≤ số việc M. Nếu N > M thì đổi vai trò hai bên.
