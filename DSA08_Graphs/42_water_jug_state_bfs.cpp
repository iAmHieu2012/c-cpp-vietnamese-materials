/**
 * @file 42_water_jug_state_bfs.cpp
 * @brief Thuật toán 8.42 - BFS trên KHÔNG GIAN TRẠNG THÁI: bài toán đong nước bằng hai bình.
 *
 * Đề bài    : Hai bình dung tích A và B lít, không có vạch chia. Thao tác: đổ đầy một bình, đổ hết một bình,
 *             rót từ bình này sang bình kia tới khi bình kia đầy hoặc bình này cạn.
 *             Ít nhất bao nhiêu thao tác để một bình chứa đúng T lít? In các bước.
 * Ý tưởng   : Đỉnh = trạng thái (a, b). Mỗi thao tác là một cạnh. BFS cho số thao tác ít nhất.
 *             Không gian có (A + 1)(B + 1) trạng thái. Lưu cha để in lời giải.
 *             Toán học: có lời giải <=> T <= max(A, B) và T chia hết cho gcd(A, B) (định lý Bézout).
 *             Khuôn mẫu "BFS trạng thái" áp dụng cho: giải khối Rubik nhỏ, 8-puzzle, sói - dê - bắp cải.
 * Độ phức tạp: O(A * B)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 42_water_jug_state_bfs.cpp -o water_jug
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>

using State = std::pair<int, int>;

std::vector<State> solve_jugs(int A, int B, int T) {
    std::map<State, State> parent;
    std::queue<State> q;
    q.push({0, 0});
    parent[{0, 0}] = {-1, -1};
    while (!q.empty()) {
        auto [a, b] = q.front();
        q.pop();
        if (a == T || b == T) {
            std::vector<State> path;
            for (State s = {a, b}; s.first != -1; s = parent[s]) path.push_back(s);
            std::reverse(path.begin(), path.end());
            return path;
        }
        int pour_ab = std::min(a, B - b), pour_ba = std::min(b, A - a);
        State next[] = {{A, b}, {a, B}, {0, b}, {a, 0}, {a - pour_ab, b + pour_ab}, {a + pour_ba, b - pour_ba}};
        for (State s : next)
            if (!parent.count(s)) { parent[s] = {a, b}; q.push(s); }
    }
    return {};
}

int main() {
    auto path = solve_jugs(3, 5, 4); // Câu đố kinh điển trong phim "Die Hard 3"
    std::cout << "Binh 3L va 5L, dong 4L: " << path.size() - 1 << " thao tac\n  ";
    for (auto [a, b] : path) std::cout << '(' << a << ',' << b << ") ";
    std::cout << '\n';
    assert(path.size() - 1 == 6);
    for (int A = 1; A <= 12; ++A)
        for (int B = 1; B <= 12; ++B)
            for (int T = 0; T <= 13; ++T) {
                bool possible = T <= std::max(A, B) && T % std::gcd(A, B) == 0;
                assert(solve_jugs(A, B, T).empty() == !possible);
            }
    std::cout << "Dinh ly Bezout duoc kiem chung voi moi A, B <= 12\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
