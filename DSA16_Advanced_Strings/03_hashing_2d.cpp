/**
 * @file 03_hashing_2d.cpp
 * @brief Thuật toán 16.3 - Băm 2 chiều: tìm mọi vị trí xuất hiện của ma trận mẫu P (a x b) trong ma trận T (N x M).
 *
 * Đề bài    : Tìm mọi góc trên trái (r, c) sao cho T[r..r+a-1][c..c+b-1] == P. Ví dụ: tìm một biểu tượng trong ảnh nhị phân.
 *             So sánh trực tiếp O(N M a b).
 * Ý tưởng   : Hash 2D tiền tố H[i][j] = hash của hình chữ nhật [0, i) x [0, j), với cơ số B1 theo hàng và B2 theo cột:
 *             hash(khối) = Σ T[x][y] * B1^(i-1-x) * B2^(j-1-y).
 *             Hash một khối bất kỳ tính O(1) bằng bao hàm - loại trừ như Prefix Sum 2D, nhân với lũy thừa thích hợp.
 *             So hash với hash của P; trùng thì kiểm tra lại trực tiếp (tránh va chạm). Dùng modulo 2^61 - 1 cho an toàn.
 * Độ phức tạp: O(N M + a b) trung bình
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 03_hashing_2d.cpp -o hashing_2d
 */

#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

using u64 = std::uint64_t;
static const u64 MOD = (1ULL << 61) - 1;
static u64 mulmod(u64 a, u64 b) {
    unsigned __int128 r = static_cast<unsigned __int128>(a) * b;
    u64 lo = static_cast<u64>(r & MOD), hi = static_cast<u64>(r >> 61);
    u64 s = lo + hi;
    return s >= MOD ? s - MOD : s;
}
static u64 addmod(u64 a, u64 b) { u64 s = a + b; return s >= MOD ? s - MOD : s; }
static u64 submod(u64 a, u64 b) { return a >= b ? a - b : a + MOD - b; }

using Grid = std::vector<std::string>;

std::vector<std::pair<int, int>> find_2d(const Grid &T, const Grid &P) {
    const int N = static_cast<int>(T.size()), M = static_cast<int>(T[0].size());
    const int a = static_cast<int>(P.size()), b = static_cast<int>(P[0].size());
    std::vector<std::pair<int, int>> res;
    if (a > N || b > M) return res;
    const u64 B1 = 1000003, B2 = 998244353;
    std::vector<u64> p1(N + 1, 1), p2(M + 1, 1);
    for (int i = 1; i <= N; ++i) p1[i] = mulmod(p1[i - 1], B1);
    for (int j = 1; j <= M; ++j) p2[j] = mulmod(p2[j - 1], B2);
    std::vector<std::vector<u64>> H(N + 1, std::vector<u64>(M + 1, 0));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j) {
            // H[i][j] = H[i-1][j]*B1 + H[i][j-1]*B2 - H[i-1][j-1]*B1*B2 + T
            u64 v = addmod(mulmod(H[i - 1][j], B1), mulmod(H[i][j - 1], B2));
            v = submod(v, mulmod(mulmod(H[i - 1][j - 1], B1), B2));
            H[i][j] = addmod(v, static_cast<unsigned char>(T[i - 1][j - 1]));
        }
    u64 hp = 0; // hash của P theo cùng công thức
    for (int x = 0; x < a; ++x)
        for (int y = 0; y < b; ++y) hp = addmod(hp, mulmod(mulmod(static_cast<unsigned char>(P[x][y]), p1[a - 1 - x]), p2[b - 1 - y]));
    for (int r = 0; r + a <= N; ++r)
        for (int c = 0; c + b <= M; ++c) {
            int i = r + a, j = c + b;
            u64 h = submod(H[i][j], mulmod(H[r][j], p1[a]));
            h = submod(h, mulmod(H[i][c], p2[b]));
            h = addmod(h, mulmod(mulmod(H[r][c], p1[a]), p2[b]));
            if (h != hp) continue;
            bool same = true; // Xác nhận để loại va chạm
            for (int x = 0; x < a && same; ++x) same = T[r + x].compare(c, b, P[x]) == 0;
            if (same) res.push_back({r, c});
        }
    return res;
}

int main() {
    Grid T = {"abcab", "bcabc", "abcab", "bcabc"}, P = {"ab", "bc"};
    auto r = find_2d(T, P);
    std::cout << "Mau 2x2 xuat hien tai:";
    for (auto [x, y] : r) std::cout << " (" << x << "," << y << ")";
    std::cout << '\n';
    assert(r == (std::vector<std::pair<int, int>>{{0, 0}, {0, 3}, {2, 0}, {2, 3}}));

    std::mt19937 rng(1603);
    for (int t = 0; t < 300; ++t) {
        int N = 1 + static_cast<int>(rng() % 12), M = 1 + static_cast<int>(rng() % 12);
        int a = 1 + static_cast<int>(rng() % 3), b = 1 + static_cast<int>(rng() % 3);
        Grid g(N, std::string(M, 'a')), p(a, std::string(b, 'a'));
        for (auto &row : g) for (char &c : row) c = static_cast<char>('a' + rng() % 2);
        for (auto &row : p) for (char &c : row) c = static_cast<char>('a' + rng() % 2);
        std::vector<std::pair<int, int>> expected;
        for (int x = 0; x + a <= N; ++x)
            for (int y = 0; y + b <= M; ++y) {
                bool ok = true;
                for (int i = 0; i < a && ok; ++i) ok = g[x + i].compare(y, b, p[i]) == 0;
                if (ok) expected.push_back({x, y});
            }
        assert(find_2d(g, p) == expected);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
