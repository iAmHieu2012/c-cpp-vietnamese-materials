/**
 * @file 11_word_search.cpp
 * @brief Thuật toán 11.11 - Tìm từ trong lưới chữ (Word Search I) và tìm nhiều từ cùng lúc bằng Trie (Word Search II).
 *
 * Đề bài    : (I) Từ có được tạo từ các ô kề nhau (4 hướng), mỗi ô dùng tối đa một lần trên một từ không?
 *             (II) Cho danh sách từ, tìm mọi từ xuất hiện trong lưới.
 * Ý tưởng   : (I) DFS quay lui từ mỗi ô: khớp ký tự thì đánh dấu ô ('#'), thử 4 hướng, rồi trả lại ký tự.
 *             (II) Chạy (I) cho từng từ rất chậm. Dựng TRIE từ danh sách từ, rồi DFS trên lưới đồng thời đi trên Trie:
 *                  nhánh nào không còn tiền tố trong Trie thì cắt ngay. Một lần duyệt tìm được mọi từ.
 * Độ phức tạp: (I) O(R * C * 3^L) | (II) O(R * C * 3^Lmax) nhưng cắt nhánh mạnh nhờ Trie
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_word_search.cpp -o word_search
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using Board = std::vector<std::string>;

static bool dfs(Board &b, int r, int c, const std::string &w, size_t k) {
    if (k == w.size()) return true;
    if (r < 0 || r >= static_cast<int>(b.size()) || c < 0 || c >= static_cast<int>(b[0].size()) || b[r][c] != w[k]) return false;
    char saved = b[r][c];
    b[r][c] = '#'; // Đánh dấu đã dùng
    bool found = dfs(b, r + 1, c, w, k + 1) || dfs(b, r - 1, c, w, k + 1) || dfs(b, r, c + 1, w, k + 1) || dfs(b, r, c - 1, w, k + 1);
    b[r][c] = saved; // Quay lui
    return found;
}

bool exist(Board b, const std::string &w) {
    for (int r = 0; r < static_cast<int>(b.size()); ++r)
        for (int c = 0; c < static_cast<int>(b[0].size()); ++c)
            if (dfs(b, r, c, w, 0)) return true;
    return false;
}

class WordSearchII {
    struct Node {
        std::array<int, 26> next;
        int word = -1; // chỉ số từ kết thúc tại đây
        Node() { next.fill(-1); }
    };

public:
    std::vector<std::string> find_words(Board b, const std::vector<std::string> &words) {
        trie_.assign(1, Node());
        for (int i = 0; i < static_cast<int>(words.size()); ++i) {
            int v = 0;
            for (char ch : words[i]) {
                if (trie_[v].next[ch - 'a'] == -1) { trie_[v].next[ch - 'a'] = static_cast<int>(trie_.size()); trie_.emplace_back(); }
                v = trie_[v].next[ch - 'a'];
            }
            trie_[v].word = i;
        }
        std::vector<std::string> out;
        for (int r = 0; r < static_cast<int>(b.size()); ++r)
            for (int c = 0; c < static_cast<int>(b[0].size()); ++c) go(b, r, c, 0, words, out);
        std::sort(out.begin(), out.end());
        return out;
    }

private:
    void go(Board &b, int r, int c, int v, const std::vector<std::string> &words, std::vector<std::string> &out) {
        if (r < 0 || r >= static_cast<int>(b.size()) || c < 0 || c >= static_cast<int>(b[0].size()) || b[r][c] == '#') return;
        int nx = trie_[v].next[b[r][c] - 'a'];
        if (nx == -1) return; // Không từ nào có tiền tố này -> cắt nhánh
        if (trie_[nx].word >= 0) { out.push_back(words[trie_[nx].word]); trie_[nx].word = -1; } // Không báo trùng
        char saved = b[r][c];
        b[r][c] = '#';
        go(b, r + 1, c, nx, words, out);
        go(b, r - 1, c, nx, words, out);
        go(b, r, c + 1, nx, words, out);
        go(b, r, c - 1, nx, words, out);
        b[r][c] = saved;
    }
    std::vector<Node> trie_;
};

int main() {
    Board b = {"abce", "sfcs", "adee"};
    std::cout << "ABCCED: " << exist(b, "abcced") << ", SEE: " << exist(b, "see") << ", ABCB: " << exist(b, "abcb") << '\n';
    assert(exist(b, "abcced") && exist(b, "see") && !exist(b, "abcb"));

    Board g = {"oaan", "etae", "ihkr", "iflv"};
    auto found = WordSearchII().find_words(g, {"oath", "pea", "eat", "rain", "hike"});
    std::cout << "Tim thay:";
    for (auto &w : found) std::cout << ' ' << w;
    std::cout << '\n';
    assert(found == std::vector<std::string>({"eat", "oath"})); // "hike": chữ i và k không kề nhau
    for (const char *w : {"oath", "pea", "eat", "rain", "hike", "oaa", "ihk", "tae"}) // Hai cách phải khớp nhau
        assert(exist(g, w) == (WordSearchII().find_words(g, {w}).size() == 1));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
