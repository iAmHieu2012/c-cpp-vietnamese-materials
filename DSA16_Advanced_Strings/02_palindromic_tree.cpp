/**
 * @file 02_palindromic_tree.cpp
 * @brief Thuật toán 16.2 - Cây Palindrome (Eertree): mọi palindrome PHÂN BIỆT của chuỗi và số lần xuất hiện, O(N).
 *
 * Đề bài    : (a) Chuỗi có bao nhiêu chuỗi con palindrome phân biệt? (b) Mỗi palindrome xuất hiện bao nhiêu lần?
 *             (c) Số palindrome kết thúc tại mỗi vị trí.
 *             Manacher (nhóm 5 bài 11) đếm theo VỊ TRÍ, không tách được các palindrome trùng nhau.
 * Ý tưởng   : Mỗi nút = một palindrome phân biệt; cạnh có nhãn c: từ X sang cXc. Hai gốc giả: độ dài -1 và 0.
 *             suffix link của nút = palindrome hậu tố thực sự dài nhất của nó.
 *             Thêm ký tự s[i]: từ palindrome hậu tố dài nhất hiện tại, đi theo suffix link tới khi s[i - len - 1] == s[i],
 *             tạo nút mới nếu chưa có. Mỗi bước thêm tối đa 1 nút mới -> tối đa N palindrome phân biệt.
 *             Số lần xuất hiện: cộng dồn theo suffix link từ nút dài xuống ngắn.
 * Độ phức tạp: O(N) khấu hao (với mảng chuyển 26 ô)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_palindromic_tree.cpp -o palindromic_tree
 */

#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

class Eertree {
    struct Node {
        int len, link;
        long long occ = 0;
        int depth = 0; // số palindrome hậu tố (kể cả chính nó) = số palindrome kết thúc tại vị trí thêm nút
        std::array<int, 26> next;
        Node(int l, int lk) : len(l), link(lk) { next.fill(-1); }
    };

public:
    explicit Eertree(const std::string &s) : s_(s) {
        t_.emplace_back(-1, 0); // nút 0: gốc độ dài -1
        t_.emplace_back(0, 0);  // nút 1: gốc độ dài 0
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            add(i);
            ends_at_.push_back(t_[last_].depth);
        }
        for (int v = static_cast<int>(t_.size()) - 1; v >= 2; --v) t_[t_[v].link].occ += t_[v].occ; // Link luôn trỏ tới nút tạo TRƯỚC nên duyệt ngược là đủ
    }
    int distinct() const { return static_cast<int>(t_.size()) - 2; }
    std::map<std::string, long long> all_with_counts() const {
        std::map<std::string, long long> m;
        for (size_t v = 2; v < t_.size(); ++v) m[s_.substr(end_pos_[v] - t_[v].len + 1, t_[v].len)] = t_[v].occ;
        return m;
    }
    const std::vector<int> &ends_at() const { return ends_at_; }

private:
    int get_link(int v, int i) const {
        while (true) {
            int j = i - t_[v].len - 1;
            if (j >= 0 && s_[j] == s_[i]) return v;
            v = t_[v].link;
        }
    }
    void add(int i) {
        int c = s_[i] - 'a';
        int cur = get_link(last_, i);
        if (t_[cur].next[c] == -1) {
            int len = t_[cur].len + 2;
            int link = (len == 1) ? 1 : t_[get_link(t_[cur].link, i)].next[c];
            t_.emplace_back(len, link);
            end_pos_.resize(t_.size(), 0);
            end_pos_.back() = i;
            t_.back().depth = t_[link].depth + 1;
            t_[cur].next[c] = static_cast<int>(t_.size()) - 1;
        }
        last_ = t_[cur].next[c];
        ++t_[last_].occ;
    }
    std::string s_;
    std::vector<Node> t_;
    std::vector<int> end_pos_ = {0, 0}, ends_at_;
    int last_ = 1;
};

int main() {
    Eertree et("abaaba");
    std::cout << "\"abaaba\" co " << et.distinct() << " palindrome phan biet:";
    for (auto &[p, c] : et.all_with_counts()) std::cout << ' ' << p << "(x" << c << ')';
    std::cout << '\n';
    assert(et.distinct() == 6); // a, b, aa, aba, baab, abaaba

    std::mt19937 rng(1602);
    for (int t = 0; t < 500; ++t) {
        std::string s(1 + rng() % 25, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        std::map<std::string, long long> expected;
        std::vector<int> ends(s.size(), 0);
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t j = i; j < s.size(); ++j) {
                std::string u = s.substr(i, j - i + 1);
                if (std::string(u.rbegin(), u.rend()) == u) { ++expected[u]; ++ends[j]; }
            }
        Eertree e(s);
        assert(e.all_with_counts() == expected && e.ends_at() == ends);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
