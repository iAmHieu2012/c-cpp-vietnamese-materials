# Ngân hàng Thuật toán 8: Đồ thị (Graphs)

Đồ thị mô hình hóa mọi thứ có "quan hệ": bản đồ đường, mạng xã hội, phụ thuộc giữa các gói phần mềm, lịch học, luồng hàng hóa... Nhóm này đi từ duyệt đồ thị (BFS/DFS) tới đường đi ngắn nhất, cây khung, thành phần liên thông mạnh, cầu/khớp, luồng cực đại và ghép cặp. Lý thuyết nền: **Bài 4.6 (`23_DSA_Graph_Algorithms`)** và **MiniProject 4 (`MiniProject4_PathFinder`)**.

```bash
g++ -std=c++17 -Wall -Wextra -O2 14_dijkstra.cpp -o dijkstra && ./dijkstra
```

Hầu hết các file đều đối chiếu kết quả với một thuật toán khác trên hàng trăm đồ thị ngẫu nhiên, ví dụ Dijkstra so với Floyd-Warshall, Max Flow so với vét cạn mọi lát cắt, hay Tarjan so với bao đóng bắc cầu.

## Danh sách bài

### Duyệt đồ thị & cấu trúc cơ bản

| # | File | Bài toán | Độ khó | Độ phức tạp |
|---|------|----------|--------|-------------|
| 1 | `01_graph_representation.cpp` | Ma trận kề, danh sách kề, danh sách cạnh | Dễ | — |
| 2 | `02_bfs.cpp` | BFS, đường đi ngắn nhất không trọng số | Dễ | O(N + M) |
| 3 | `03_dfs.cpp` | DFS đệ quy và dùng stack, thời điểm vào/ra | Dễ | O(N + M) |
| 4 | `04_connected_components.cpp` | Thành phần liên thông | Dễ | O(N + M) |
| 5 | `05_cycle_detection_undirected.cpp` | Chu trình trong đồ thị vô hướng | Dễ | O(N + M) |
| 6 | `06_cycle_detection_directed.cpp` | Chu trình có hướng (3 màu), in chu trình | Trung bình | O(N + M) |
| 7 | `07_bipartite_check.cpp` | Đồ thị hai phía | Trung bình | O(N + M) |
| 8 | `08_topological_sort_kahn.cpp` | Topo sort Kahn, Course Schedule | Trung bình | O(N + M) |
| 9 | `09_topological_sort_dfs.cpp` | Topo sort DFS, đếm số thứ tự topo | Trung bình | O(N + M) |
| 10 | `10_grid_bfs_shortest_path.cpp` | Mê cung lưới, in đường đi | Dễ | O(R·C) |
| 11 | `11_flood_fill_islands.cpp` | Loang, đếm đảo, thùng sơn | Dễ | O(R·C) |
| 12 | `12_multi_source_bfs.cpp` | BFS nhiều nguồn (cam thối, 01 Matrix) | Trung bình | O(R·C) |
| 26 | `26_word_ladder.cpp` | BFS đồ thị ẩn, BFS hai chiều | Khó | O(N·L·26) |
| 27 | `27_clone_graph.cpp` | Sao chép sâu đồ thị | Trung bình | O(N + M) |
| 38 | `38_alien_dictionary.cpp` | Suy ra thứ tự chữ cái (topo) | Khó | O(tổng độ dài) |
| 42 | `42_water_jug_state_bfs.cpp` | BFS không gian trạng thái (đong nước) | Trung bình | O(A·B) |
| 44 | `44_knight_min_moves.cpp` | Số nước đi ít nhất của quân Mã | Dễ | O(N²) |

### Đường đi ngắn nhất

| # | File | Thuật toán | Trọng số | Độ phức tạp |
|---|------|------------|----------|-------------|
| 13 | `13_zero_one_bfs.cpp` | **0-1 BFS** (deque) | 0 hoặc 1 | O(N + M) |
| 14 | `14_dijkstra.cpp` | **Dijkstra** | ≥ 0 | O((N + M) log N) |
| 15 | `15_dijkstra_path_reconstruction.cpp` | Dijkstra truy vết trên lưới | ≥ 0 | O(RC log RC) |
| 16 | `16_bellman_ford.cpp` | **Bellman-Ford**, lan truyền −∞, arbitrage | có âm | O(N·M) |
| 17 | `17_floyd_warshall.cpp` | **Floyd-Warshall**, mọi cặp, truy vết | có âm | O(N³) |
| 18 | `18_shortest_path_dag.cpp` | Đường ngắn/dài nhất trên DAG, đường găng | có âm | O(N + M) |
| 28 | `28_a_star.cpp` | **A\*** với heuristic Manhattan | ≥ 0 | thường nhanh hơn Dijkstra |
| 36 | `36_find_negative_cycle.cpp` | In ra chu trình âm | có âm | O(N·M) |
| 37 | `37_count_shortest_paths.cpp` | Đếm số đường đi ngắn nhất | > 0 | O((N + M) log N) |
| 41 | `41_cheapest_flights_k_stops.cpp` | Rẻ nhất với tối đa K điểm dừng | ≥ 0 | O(K·M) |

### Cây khung, liên thông mạnh, cầu & khớp

| # | File | Thuật toán | Độ khó | Độ phức tạp |
|---|------|------------|--------|-------------|
| 19 | `19_prim_mst.cpp` | **Prim** | Trung bình | O(M log N) |
| 20 | `20_kruskal_mst.cpp` | **Kruskal**, phân cụm K nhóm | Trung bình | O(M log M) |
| 45 | `45_boruvka_mst.cpp` | **Borůvka** | Trung bình | O(M log N) |
| 21 | `21_tarjan_scc.cpp` | SCC **Tarjan** | Khó | O(N + M) |
| 22 | `22_kosaraju_scc.cpp` | SCC **Kosaraju**, đồ thị nén | Khó | O(N + M) |
| 23 | `23_bridges.cpp` | **Cầu** (Critical Connections) | Khó | O(N + M) |
| 24 | `24_articulation_points.cpp` | **Đỉnh khớp** | Khó | O(N + M) |
| 25 | `25_euler_path_hierholzer.cpp` | Đường Euler **Hierholzer**, Reconstruct Itinerary | Khó | O(N + M) |
| 34 | `34_two_sat.cpp` | **2-SAT** bằng SCC | Khó | O(N + M) |
| 35 | `35_tree_diameter_center.cpp` | Đường kính và tâm của cây có trọng số | Trung bình | O(N) |
| 39 | `39_graph_coloring_greedy.cpp` | Tô màu tham lam Welsh-Powell | Trung bình | O(N log N + M) |
| 40 | `40_transitive_closure.cpp` | Bao đóng bắc cầu với `bitset` | Trung bình | O(N³/64) |

### Luồng & ghép cặp

| # | File | Thuật toán | Độ khó | Độ phức tạp |
|---|------|------------|--------|-------------|
| 29 | `29_edmonds_karp.cpp` | Max Flow **Edmonds-Karp** | Khó | O(N·M²) |
| 30 | `30_dinic.cpp` | Max Flow **Dinic** | Rất khó | O(N²·M) |
| 31 | `31_min_cut.cpp` | **Min Cut**, liệt kê cạnh bị cắt | Khó | như Max Flow |
| 32 | `32_bipartite_matching_kuhn.cpp` | Ghép cặp hai phía **Kuhn** | Khó | O(N·M) |
| 33 | `33_hopcroft_karp.cpp` | Ghép cặp **Hopcroft-Karp** | Rất khó | O(M√N) |
| 43 | `43_min_cost_max_flow.cpp` | **Min Cost Max Flow**, bài toán phân công | Rất khó | O(F·N·M) |

## Chọn thuật toán đường đi ngắn nhất

| Đồ thị | Lựa chọn |
|--------|----------|
| Không trọng số | BFS |
| Trọng số chỉ 0/1 | 0-1 BFS |
| Trọng số ≥ 0, một nguồn | Dijkstra |
| Có trọng số âm, một nguồn | Bellman-Ford (SPFA) |
| DAG (kể cả trọng số âm) | Duyệt theo thứ tự topo |
| Mọi cặp đỉnh, N ≤ ~400 | Floyd-Warshall |
| Có heuristic tốt tới đích (bản đồ, game) | A\* |
| Giới hạn số cạnh được dùng | Bellman-Ford K lượt |

## Ghi nhớ

* **BFS đánh dấu đỉnh khi đưa vào hàng đợi**, không phải khi lấy ra. Nếu không, một đỉnh có thể vào hàng đợi nhiều lần.
* **Dijkstra sai với trọng số âm.** Mẹo "lazy deletion" (`if (d > dist[u]) continue;`) giúp khỏi phải cài decrease-key.
* `INF` nên là `1LL << 60` chứ không phải `LLONG_MAX`, vì `LLONG_MAX + w` sẽ tràn số.
* DFS đệ quy trên đồ thị 10⁵–10⁶ đỉnh có thể **tràn call stack**. Khi đó dùng stack tự quản lý (bài 3, 11, 22).
* Đồ thị vô hướng có thể có **cạnh song song**. Khi tìm cầu hoặc chu trình, hãy bỏ qua đúng **cạnh** về cha (theo chỉ số), không phải mọi cạnh tới **đỉnh** cha.
* Floyd-Warshall: vòng lặp `k` (đỉnh trung gian) **phải nằm ngoài cùng**.
* Luồng cực đại cần **cạnh ngược** trong đồ thị thặng dư để "hoàn tác" lựa chọn sai. Thiếu cạnh ngược là sai.
