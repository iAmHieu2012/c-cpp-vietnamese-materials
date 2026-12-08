/**
 * @file 28_a_star.cpp
 * @brief Thuật toán 8.28 - A* (A-star): tìm đường trên lưới nhanh hơn Dijkstra nhờ hàm ước lượng (heuristic).
 *
 * Đề bài    : Tìm đường ngắn nhất trên lưới có tường từ S tới E (đi 4 hướng, mỗi bước 1), như AI trong game.
 * Ý tưởng   : Dijkstra mở rộng theo g(n) = chi phí đã đi -> lan đều mọi hướng như vết dầu loang.
 *             A* mở rộng theo f(n) = g(n) + h(n), với h(n) ước lượng chi phí CÒN LẠI tới đích
 *             -> ưu tiên các ô "hướng về đích", thăm ít ô hơn nhiều.
 *             h phải ADMISSIBLE (không bao giờ ước lượng QUÁ chi phí thật) để kết quả tối ưu.
 *             Lưới 4 hướng: khoảng cách Manhattan |dr| + |dc| là admissible (và consistent).
 *             h = 0 thì A* chính là Dijkstra.
 * Độ phức tạp: Xấu nhất như Dijkstra O(N log N), thực tế thăm ít đỉnh hơn rất nhiều
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 28_a_star.cpp -o a_star
 */

#include <cassert>
#include <climits>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <queue>
#include <random>
#include <string>
#include <tuple>
#include <vector>

// Trả về độ dài đường ngắn nhất (-1 nếu không có), đếm số ô đã mở rộng
int a_star(const std::vector<std::string> &g, int sr, int sc, int er, int ec, bool use_heuristic, int &expanded) {
    const int R = static_cast<int>(g.size()), C = static_cast<int>(g[0].size());
    auto h = [&](int r, int c) { return use_heuristic ? std::abs(r - er) + std::abs(c - ec) : 0; };
    std::vector<int> best(R * C, INT_MAX);
    using Item = std::tuple<int, int, int>; // f, g, ô
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
    best[sr * C + sc] = 0;
    pq.push({h(sr, sc), 0, sr * C + sc});
    expanded = 0;
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!pq.empty()) {
        auto [f, gcost, cur] = pq.top();
        pq.pop();
        if (gcost > best[cur]) continue;
        ++expanded;
        int r = cur / C, c = cur % C;
        if (r == er && c == ec) return gcost;
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C || g[nr][nc] == '#') continue;
            int nxt = nr * C + nc;
            if (gcost + 1 < best[nxt]) {
                best[nxt] = gcost + 1;
                pq.push({gcost + 1 + h(nr, nc), gcost + 1, nxt});
            }
        }
    }
    return -1;
}

int main() {
    std::vector<std::string> open(60, std::string(60, '.'));
    for (int r = 10; r < 50; ++r) open[r][30] = '#'; // Một bức tường dọc
    int e1 = 0, e2 = 0;
    int d1 = a_star(open, 30, 5, 30, 55, true, e1), d2 = a_star(open, 30, 5, 30, 55, false, e2);
    std::cout << "Do dai duong di: A* = " << d1 << ", Dijkstra = " << d2 << '\n';
    std::cout << "So o mo rong: A* = " << e1 << ", Dijkstra = " << e2 << '\n';
    assert(d1 == d2 && e1 < e2);

    std::mt19937 rng(228);
    for (int t = 0; t < 200; ++t) {
        int R = 2 + static_cast<int>(rng() % 15), C = 2 + static_cast<int>(rng() % 15);
        std::vector<std::string> g(R, std::string(C, '.'));
        for (auto &row : g) for (char &ch : row) if (rng() % 4 == 0) ch = '#';
        g[0][0] = g[R - 1][C - 1] = '.';
        int x, y;
        assert(a_star(g, 0, 0, R - 1, C - 1, true, x) == a_star(g, 0, 0, R - 1, C - 1, false, y));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
