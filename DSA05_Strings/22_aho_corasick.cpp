/**
 * @file 22_aho_corasick.cpp
 * @brief Thuật toán 5.22 - Aho-Corasick: tìm ĐỒNG THỜI nhiều mẫu trong một lượt duyệt văn bản.
 *
 * Đề bài    : Cho K mẫu (tổng độ dài M) và văn bản T (độ dài N). Đếm số lần xuất hiện của từng mẫu.
 *             Chạy KMP K lần tốn O(K * N); Aho-Corasick chỉ cần O(N + M + số lần khớp).
 * Ý tưởng   : = Trie của các mẫu + "liên kết thất bại" (failure link) như mảng pi của KMP nhưng trên cây.
 *             link[v] = nút ứng với hậu tố thực sự dài nhất của chuỗi tại v mà cũng là một tiền tố trong Trie.
 *             Xây link bằng BFS theo độ sâu; đồng thời điền sẵn chuyển trạng thái go[v][c] cho mọi ký tự
 *             (tự động hữu hạn) để khi duyệt T không phải lùi vòng lặp.
 *             Đếm: tăng bộ đếm ở trạng thái đến được, cuối cùng cộng dồn ngược theo link (thứ tự BFS đảo).
 * Độ phức tạp: Xây dựng O(M * Σ) | duyệt O(N)
 * Ứng dụng  : Lọc từ cấm, quét virus theo chữ ký (ClamAV), grep -F nhiều mẫu.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 22_aho_corasick.cpp -o aho_corasick
 */

#include <array>
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <string>
#include <vector>

class AhoCorasick {
public:
    explicit AhoCorasick(const std::vector<std::string> &patterns) : go_(1), link_(1, 0) {
        go_[0].fill(-1);
        for (const auto &p : patterns) {
            int v = 0;
            for (char ch : p) {
                int c = ch - 'a';
                if (go_[v][c] == -1) {
                    go_[v][c] = static_cast<int>(go_.size());
                    go_.emplace_back();
                    go_.back().fill(-1);
                    link_.push_back(0);
                }
                v = go_[v][c];
            }
            terminal_.push_back(v);
        }
        // BFS: điền link và hoàn thiện bảng chuyển go
        std::queue<int> q;
        for (int c = 0; c < 26; ++c) {
            if (go_[0][c] == -1) go_[0][c] = 0;
            else { link_[go_[0][c]] = 0; q.push(go_[0][c]); }
        }
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            order_.push_back(v);
            for (int c = 0; c < 26; ++c) {
                int u = go_[v][c];
                if (u == -1) {
                    go_[v][c] = go_[link_[v]][c]; // Thiếu cạnh -> đi theo link
                } else {
                    link_[u] = go_[link_[v]][c];
                    q.push(u);
                }
            }
        }
    }

    // Số lần xuất hiện (kể cả chồng lấn) của từng mẫu trong text
    std::vector<long long> count(const std::string &text) const {
        std::vector<long long> hits(go_.size(), 0);
        int v = 0;
        for (char ch : text) {
            v = go_[v][ch - 'a'];
            ++hits[v];
        }
        for (auto it = order_.rbegin(); it != order_.rend(); ++it) hits[link_[*it]] += hits[*it]; // Sâu -> nông
        std::vector<long long> res;
        for (int t : terminal_) res.push_back(hits[t]);
        return res;
    }

private:
    std::vector<std::array<int, 26>> go_;
    std::vector<int> link_, terminal_, order_;
};

int main() {
    std::vector<std::string> pats = {"he", "she", "his", "hers"};
    AhoCorasick ac(pats);
    auto c = ac.count("ahishers");
    std::cout << "Trong \"ahishers\": ";
    for (size_t i = 0; i < pats.size(); ++i) std::cout << pats[i] << "=" << c[i] << ' ';
    std::cout << '\n';
    assert(c == std::vector<long long>({1, 1, 1, 1}));

    std::mt19937 rng(122);
    for (int t = 0; t < 200; ++t) {
        std::vector<std::string> ps(1 + rng() % 5);
        for (auto &p : ps) {
            p.resize(1 + rng() % 3);
            for (char &ch : p) ch = static_cast<char>('a' + rng() % 2);
        }
        std::string text(rng() % 60, 'a');
        for (char &ch : text) ch = static_cast<char>('a' + rng() % 2);
        auto got = AhoCorasick(ps).count(text);
        for (size_t k = 0; k < ps.size(); ++k) {
            long long naive = 0;
            for (size_t i = 0; i + ps[k].size() <= text.size(); ++i) naive += text.compare(i, ps[k].size(), ps[k]) == 0;
            assert(got[k] == naive);
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
