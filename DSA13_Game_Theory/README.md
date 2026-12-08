# Game Theory

Lý thuyết trò chơi tổ hợp nghiên cứu các trò chơi **hai người, luân phiên, thông tin đầy đủ, không may rủi**: bốc sỏi, cờ ca-rô, di chuyển quân trên đồ thị... Câu hỏi luôn là: **với lối chơi tối ưu của cả hai, người đi trước thắng, thua hay hòa?**

```bash
g++ -std=c++17 -Wall -Wextra -O2 04_sprague_grundy.cpp -o sg && ./sg
```

Mọi công thức đều được đối chiếu với cách **vét cạn toàn bộ cây trò chơi** (đệ quy có nhớ) trên hàng trăm trạng thái.

## Danh sách bài

| # | File | Bài toán | Kết quả then chốt | Độ khó |
|---|------|----------|-------------------|--------|
| 1 | `01_nim_game.cpp` | Nim, nước đi thắng | Thắng ⇔ XOR các đống ≠ 0 | Dễ |
| 2 | `02_bash_game.cpp` | Bốc 1..K viên, bốc theo tập S | Thua ⇔ N chia hết K + 1; bảng thắng/thua tuần hoàn | Dễ |
| 3 | `03_wythoff_game.cpp` | Wythoff (bốc một đống hoặc bằng nhau hai đống) | Thế thua (⌊kφ⌋, ⌊kφ⌋ + k) | Trung bình |
| 4 | `04_sprague_grundy.cpp` | **Sprague-Grundy**, Grundy's game | g = mex của các trạng thái kế, tổng trò chơi = XOR | Khó |
| 5 | `05_game_on_dag.cpp` | Trò chơi trên đồ thị có chu trình (thắng/thua/hòa) | Suy ngược từ trạng thái cuối (retrograde BFS) | Khó |
| 6 | `06_stone_game_interval.cpp` | Lấy đống ở hai đầu dãy | DP khoảng trên chênh lệch điểm (negamax) | Trung bình |
| 7 | `07_minimax_alpha_beta.cpp` | AI cờ ca-rô 3×3 | Minimax + cắt tỉa Alpha-Beta | Trung bình |
| 8 | `08_staircase_nim.cpp` | Nim cầu thang | Chỉ XOR các bậc lẻ | Trung bình |

## Hai khái niệm nền tảng

* **Trạng thái thua (P-position)**: mọi nước đi đều dẫn tới trạng thái thắng của đối thủ. Trạng thái không còn nước đi là trạng thái thua.
* **Trạng thái thắng (N-position)**: có **ít nhất một** nước đi tới trạng thái thua của đối thủ.

Từ hai định nghĩa này, mọi bài toán đều giải được bằng vét cạn hoặc DP. Các "công thức đẹp" (XOR, tỉ lệ vàng, chia hết K + 1) chỉ là quy luật rút ra từ bảng thắng/thua đó.

## Ghi nhớ

* **Sprague-Grundy** chỉ áp dụng cho trò chơi **công bằng** (impartial): hai người có cùng tập nước đi. Cờ vua, cờ ca-rô không thuộc loại này, phải dùng minimax.
* Khi một trò chơi gồm **nhiều trò chơi con độc lập**, hãy tính Grundy từng phần rồi XOR lại. Đừng vét cạn trạng thái tổng.
* Đồ thị trò chơi có **chu trình** thì đệ quy có nhớ sẽ lặp vô hạn. Khi đó dùng suy ngược từ trạng thái cuối (bài 5).
* Trò chơi hai người có điểm số: dùng **chênh lệch điểm** làm giá trị DP để chỉ cần một hàm `max` (bài 6).
