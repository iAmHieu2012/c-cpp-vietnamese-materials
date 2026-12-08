/**
 * @file 01_suffix_automaton.cpp
 * @brief Thuật toán 16.1 - Suffix Automaton (SAM): đếm chuỗi con phân biệt, số lần xuất hiện, chuỗi con chung dài nhất.
 *
 * Đề bài    : Với chuỗi s (độ dài N): (a) số chuỗi con phân biệt; (b) mẫu p xuất hiện bao nhiêu lần;
 *             (c) chuỗi con chung dài nhất của s và t - tất cả trong thời gian tuyến tính.
 * Ý tưởng   : SAM là ôtômat hữu hạn NHỎ NHẤT nhận đúng mọi chuỗi con của s; có tối đa 2N - 1 trạng thái.
 *             Mỗi trạng thái = một lớp chuỗi con có cùng tập vị trí kết thúc (endpos). Lưu len (chuỗi dài nhất trong lớp)
 *             và link (trạng thái của hậu tố dài nhất thuộc lớp khác). Thêm từng ký tự với thao tác "clone" khi cần.
 *             (a) Σ (len[v] - len[link[v]]) trên mọi trạng thái.
 *             (b) cnt[v] = |endpos|: trạng thái tạo mới (không phải clone) có cnt = 1, cộng dồn theo link từ len lớn xuống.
 *             (c) Chạy t trên SAM của s, khi không đi tiếp được thì lùi theo link (giống KMP).
 * Độ phức tạp: Xây dựng O(N * Σ) với mảng chuyển 26 ô | truy vấn O(|p|)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra -O2 01_suffix_automaton.cpp -o suffix_automaton
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <string>
#include <vector>

class SuffixAutomaton {
    struct State {
        int len = 0, link = -1;
        long long cnt = 0;
        std::array<int, 26> next;
        State() { next.fill(-1); }
    };

public:
    explicit SuffixAutomaton(const std::string &s) {
        st_.emplace_back();
        for (char ch : s) extend(ch - 'a');
        // Đếm |endpos|: cộng cnt theo link, xử lý trạng thái có len giảm dần
        std::vector<int> order(st_.size());
        for (size_t i = 0; i < order.size(); ++i) order[i] = static_cast<int>(i);
        std::sort(order.begin(), order.end(), [&](int a, int b) { return st_[a].len > st_[b].len; });
        for (int v : order) if (st_[v].link >= 0) st_[st_[v].link].cnt += st_[v].cnt;
    }
    long long distinct_substrings() const {
        long long total = 0;
        for (size_t v = 1; v < st_.size(); ++v) total += st_[v].len - st_[st_[v].link].len;
        return total;
    }
    long long occurrences(const std::string &p) const {
        int v = 0;
        for (char ch : p) { v = st_[v].next[ch - 'a']; if (v < 0) return 0; }
        return st_[v].cnt;
    }
    int longest_common_substring(const std::string &t) const {
        int v = 0, len = 0, best = 0;
        for (char ch : t) {
            int c = ch - 'a';
            while (v != 0 && st_[v].next[c] < 0) { v = st_[v].link; len = st_[v].len; }
            if (st_[v].next[c] >= 0) { v = st_[v].next[c]; ++len; }
            best = std::max(best, len);
        }
        return best;
    }
    size_t states() const { return st_.size(); }

private:
    void extend(int c) {
        int cur = static_cast<int>(st_.size());
        st_.emplace_back();
        st_[cur].len = st_[last_].len + 1;
        st_[cur].cnt = 1;
        int p = last_;
        while (p != -1 && st_[p].next[c] < 0) { st_[p].next[c] = cur; p = st_[p].link; }
        if (p == -1) st_[cur].link = 0;
        else {
            int q = st_[p].next[c];
            if (st_[p].len + 1 == st_[q].len) st_[cur].link = q;
            else {
                int clone = static_cast<int>(st_.size());
                st_.push_back(st_[q]); // Chép next và link của q (sau dòng này không giữ tham chiếu cũ)
                st_[clone].len = st_[p].len + 1;
                st_[clone].cnt = 0;
                while (p != -1 && st_[p].next[c] == q) { st_[p].next[c] = clone; p = st_[p].link; }
                st_[q].link = st_[cur].link = clone;
            }
        }
        last_ = cur;
    }
    std::vector<State> st_;
    int last_ = 0;
};

int main() {
    SuffixAutomaton sam("abcbc");
    std::cout << "\"abcbc\": " << sam.distinct_substrings() << " chuoi con phan biet, \"bc\" xuat hien " << sam.occurrences("bc")
              << " lan, LCS voi \"xbcbz\" dai " << sam.longest_common_substring("xbcbz") << '\n';
    assert(sam.distinct_substrings() == 12 && sam.occurrences("bc") == 2 && sam.longest_common_substring("xbcbz") == 3);

    std::mt19937 rng(1601);
    for (int t = 0; t < 300; ++t) {
        std::string s(1 + rng() % 25, 'a'), u(rng() % 15, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 3);
        for (char &c : u) c = static_cast<char>('a' + rng() % 3);
        SuffixAutomaton a(s);
        std::set<std::string> all;
        for (size_t i = 0; i < s.size(); ++i) for (size_t l = 1; i + l <= s.size(); ++l) all.insert(s.substr(i, l));
        assert(a.distinct_substrings() == static_cast<long long>(all.size()) && a.states() <= 2 * s.size());
        std::string p(1 + rng() % 3, 'a');
        for (char &c : p) c = static_cast<char>('a' + rng() % 3);
        long long occ = 0;
        for (size_t i = 0; i + p.size() <= s.size(); ++i) occ += s.compare(i, p.size(), p) == 0;
        assert(a.occurrences(p) == occ);
        int lcs = 0;
        for (size_t i = 0; i < u.size(); ++i)
            for (size_t l = 1; i + l <= u.size(); ++l) if (s.find(u.substr(i, l)) != std::string::npos) lcs = std::max(lcs, static_cast<int>(l));
        assert(a.longest_common_substring(u) == lcs);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
