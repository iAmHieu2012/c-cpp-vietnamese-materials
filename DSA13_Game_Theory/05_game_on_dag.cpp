/**
 * @file 05_game_on_dag.cpp
 * @brief Thuật toán 13.5 - Trò chơi trên đồ thị CÓ CHU TRÌNH: phân loại thắng / thua / hòa bằng suy ngược (retrograde BFS).
 *
 * Đề bài    : Một quân cờ trên đồ thị có hướng. Mỗi lượt di chuyển quân theo một cạnh. Ai không đi được thì THUA.
 *             Đồ thị có thể có chu trình -> trò chơi có thể kéo dài vô hạn = HÒA.
 *             Với mỗi đỉnh xuất phát, người đi trước thắng, thua hay hòa?
 * Ý tưởng   : Đệ quy có nhớ không dùng được vì chu trình. Làm NGƯỢC từ các trạng thái đã biết:
 *             - Đỉnh không có cạnh ra: THUA. Đưa vào hàng đợi.
 *             - Lấy đỉnh v đã biết; với mỗi đỉnh u có cạnh u -> v:
 *               v THUA  => u THẮNG (đi tới v).
 *               v THẮNG => giảm bộ đếm "cạnh ra chưa biết là thắng" của u; về 0 thì mọi nước của u đều dẫn tới thắng
 *                          của đối thủ => u THUA.
 *             - Đỉnh không bao giờ được xác định là HÒA.
 *             Kỹ thuật này dùng để giải trọn các tàn cuộc cờ vua (endgame tablebase).
 * Độ phức tạp: O(N + M)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_game_on_dag.cpp -o game_on_graph
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

enum Result { DRAW = 0, WIN = 1, LOSE = 2 };

std::vector<Result> solve_game(const std::vector<std::vector<int>> &adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<std::vector<int>> radj(n);
    std::vector<int> remaining(n);
    for (int u = 0; u < n; ++u) {
        remaining[u] = static_cast<int>(adj[u].size());
        for (int v : adj[u]) radj[v].push_back(u);
    }
    std::vector<Result> res(n, DRAW);
    std::queue<int> q;
    for (int u = 0; u < n; ++u) if (remaining[u] == 0) { res[u] = LOSE; q.push(u); }
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int u : radj[v]) {
            if (res[u] != DRAW) continue;
            if (res[v] == LOSE) { res[u] = WIN; q.push(u); }
            else if (--remaining[u] == 0) { res[u] = LOSE; q.push(u); }
        }
    }
    return res;
}

// Đối chiếu: lặp giá trị tới điểm bất động (định nghĩa trực tiếp)
static std::vector<Result> fixed_point(const std::vector<std::vector<int>> &adj) {
    const int n = static_cast<int>(adj.size());
    std::vector<Result> r(n, DRAW);
    for (bool changed = true; changed;) {
        changed = false;
        for (int u = 0; u < n; ++u) {
            if (r[u] != DRAW) continue;
            bool any_lose = false, all_win = true;
            for (int v : adj[u]) { any_lose |= r[v] == LOSE; all_win &= r[v] == WIN; }
            if (any_lose) { r[u] = WIN; changed = true; }
            else if (all_win) { r[u] = LOSE; changed = true; } // Gồm cả trường hợp không có cạnh ra
        }
    }
    return r;
}

int main() {
    // 0 -> 1 -> 2 (cụt); 3 <-> 4 (chu trình); 5 -> 3, 5 -> 2
    std::vector<std::vector<int>> g = {{1}, {2}, {}, {4}, {3}, {3, 2}};
    auto r = solve_game(g);
    const char *name[] = {"HOA", "THANG", "THUA"};
    for (int u = 0; u < 6; ++u) std::cout << "Dinh " << u << ": " << name[r[u]] << '\n';
    assert(r[2] == LOSE && r[1] == WIN && r[0] == LOSE && r[3] == DRAW && r[4] == DRAW && r[5] == WIN);

    std::mt19937 rng(1305);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + static_cast<int>(rng() % 12);
        std::vector<std::vector<int>> a(n);
        for (int e = static_cast<int>(rng() % 25); e > 0; --e) a[rng() % n].push_back(static_cast<int>(rng() % n));
        assert(solve_game(a) == fixed_point(a));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
