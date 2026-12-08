/**
 * @file 03_li_chao_tree.cpp
 * @brief Thuật toán 14.3 - Li Chao Tree: thêm đường thẳng bất kỳ và hỏi min tại điểm x bất kỳ, O(log X) mỗi thao tác.
 *
 * Đề bài    : Hai loại thao tác xen kẽ: thêm đường y = m x + b; hỏi min các đường đã thêm tại x (x nguyên trong [0, X)).
 *             Không có thứ tự gì về hệ số góc hay x -> Convex Hull Trick dạng deque (bài 14.2) không dùng được.
 * Ý tưởng   : Segment Tree trên miền x; mỗi nút giữ MỘT đường "thắng" tại điểm giữa của đoạn.
 *             Thêm đường mới: so tại điểm giữa, đường tốt hơn ở giữa ở lại nút; đường còn lại chỉ có thể tốt hơn ở MỘT
 *             nửa (hai đường cắt nhau tối đa một lần) -> đệ quy xuống đúng một con. Truy vấn: đi từ gốc tới lá chứa x,
 *             lấy min các đường gặp trên đường đi.
 *             Mở rộng: thêm đoạn thẳng (chỉ trên [l, r]) với O(log^2 X).
 * Độ phức tạp: O(log X) mỗi thao tác | O(X) hoặc O(số đường * log X) bộ nhớ (bản động)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_li_chao_tree.cpp -o li_chao_tree
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

class LiChao {
    struct Line {
        long long m, b;
        long long at(long long x) const { return m * x + b; }
    };

public:
    explicit LiChao(int X) : X_(X), t_(4 * X, Line{0, LLONG_MAX}) {}
    void add(long long m, long long b) { insert(1, 0, X_ - 1, Line{m, b}); }
    long long query(int x) const {
        long long best = LLONG_MAX;
        for (int node = 1, lo = 0, hi = X_ - 1;;) {
            if (t_[node].b != LLONG_MAX) best = std::min(best, t_[node].at(x));
            if (lo == hi) break;
            int mid = (lo + hi) / 2;
            if (x <= mid) { node = 2 * node; hi = mid; }
            else { node = 2 * node + 1; lo = mid + 1; }
        }
        return best;
    }

private:
    void insert(int node, int lo, int hi, Line nl) {
        Line &cur = t_[node];
        if (cur.b == LLONG_MAX) { cur = nl; return; } // Nút trống
        int mid = (lo + hi) / 2;
        bool left_better = nl.at(lo) < cur.at(lo), mid_better = nl.at(mid) < cur.at(mid);
        if (mid_better) std::swap(cur, nl); // cur giữ đường tốt hơn tại mid
        if (lo == hi) return;
        if (left_better != mid_better) insert(2 * node, lo, mid, nl); // Hai đường cắt nhau ở nửa trái
        else insert(2 * node + 1, mid + 1, hi, nl);
    }
    int X_;
    std::vector<Line> t_;
};

int main() {
    LiChao lc(100);
    lc.add(2, 3);   // y = 2x + 3
    lc.add(-1, 50); // y = -x + 50
    std::cout << "min tai x = 0: " << lc.query(0) << ", tai x = 40: " << lc.query(40) << '\n';
    assert(lc.query(0) == 3 && lc.query(40) == 10);

    std::mt19937 rng(1403);
    const int X = 1000;
    for (int t = 0; t < 30; ++t) {
        LiChao tree(X);
        std::vector<std::pair<long long, long long>> lines;
        for (int op = 0; op < 400; ++op) {
            if (lines.empty() || rng() % 2) {
                long long m = static_cast<long long>(rng() % 2001) - 1000, b = static_cast<long long>(rng() % 2000001) - 1000000;
                tree.add(m, b);
                lines.push_back({m, b});
            } else {
                int x = static_cast<int>(rng() % X);
                long long best = LLONG_MAX;
                for (auto [m, b] : lines) best = std::min(best, m * x + b);
                assert(tree.query(x) == best);
            }
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
