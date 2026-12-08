/**
 * @file 11_flood_fill_islands.cpp
 * @brief Thuật toán 8.11 - Loang (Flood Fill): đếm đảo, diện tích đảo lớn nhất, tô màu vùng (công cụ "thùng sơn").
 *
 * Đề bài    : (a) Lưới '1' (đất) / '0' (nước): đếm số đảo và diện tích đảo lớn nhất (4 hướng).
 *             (b) Flood Fill: đổi màu vùng liên thông cùng màu chứa ô (sr, sc) sang màu mới.
 * Ý tưởng   : Duyệt từng ô; gặp đất chưa thăm thì loang (DFS/BFS) đánh dấu cả đảo -> đếm 1 đảo.
 *             Đánh dấu bằng cách GHI ĐÈ lên lưới (đổi '1' thành '0') để khỏi tốn mảng visited.
 *             Dùng stack tự quản lý thay cho đệ quy: lưới 1000 x 1000 toàn đất sẽ đệ quy sâu 10^6 tầng.
 *             Bẫy của (b): nếu màu mới == màu cũ thì phải dừng ngay, nếu không sẽ loang vô hạn.
 * Độ phức tạp: O(R * C)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_flood_fill_islands.cpp -o flood_fill_islands
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

static int fill(std::vector<std::string> &g, int r0, int c0, char from, char to) {
    const int R = static_cast<int>(g.size()), C = static_cast<int>(g[0].size());
    std::vector<std::pair<int, int>> st = {{r0, c0}};
    g[r0][c0] = to;
    int area = 0;
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!st.empty()) {
        auto [r, c] = st.back();
        st.pop_back();
        ++area;
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc] == from) {
                g[nr][nc] = to; // Đánh dấu ngay khi push
                st.push_back({nr, nc});
            }
        }
    }
    return area;
}

std::pair<int, int> islands(std::vector<std::string> g) { // (số đảo, diện tích lớn nhất)
    int count = 0, best = 0;
    for (size_t r = 0; r < g.size(); ++r)
        for (size_t c = 0; c < g[r].size(); ++c)
            if (g[r][c] == '1') {
                ++count;
                best = std::max(best, fill(g, static_cast<int>(r), static_cast<int>(c), '1', '0'));
            }
    return {count, best};
}

void flood_fill(std::vector<std::string> &image, int sr, int sc, char new_color) {
    char old = image[sr][sc];
    if (old == new_color) return;
    fill(image, sr, sc, old, new_color);
}

int main() {
    std::vector<std::string> map = {
        "11000",
        "11011",
        "00011",
        "10001",
    };
    auto [cnt, best] = islands(map);
    std::cout << "So dao = " << cnt << ", dao lon nhat = " << best << " o\n";
    assert(cnt == 3 && best == 5);

    std::vector<std::string> img = {"aab", "abb", "bba"};
    flood_fill(img, 0, 0, 'x');
    assert(img == std::vector<std::string>({"xxb", "xbb", "bba"}));
    flood_fill(img, 0, 0, 'x'); // Cùng màu: không đổi gì, không lặp vô hạn
    std::vector<std::string> big(1000, std::string(1000, '1'));
    assert(islands(big) == std::make_pair(1, 1000000)); // Không tràn stack
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
