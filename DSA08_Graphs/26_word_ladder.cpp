/**
 * @file 26_word_ladder.cpp
 * @brief Thuật toán 8.26 - Word Ladder: BFS trên đồ thị ẨN (đỉnh = từ, cạnh = đổi đúng một chữ cái).
 *
 * Đề bài    : Biến "hit" thành "cog", mỗi bước đổi 1 chữ cái và từ trung gian phải có trong từ điển.
 *             Cần ít nhất bao nhiêu từ trong chuỗi biến đổi (tính cả từ đầu và từ cuối)?
 * Ý tưởng   : Không dựng trước danh sách kề (so mọi cặp từ tốn O(N^2 * L)). Thay vào đó, từ mỗi từ sinh ra
 *             L * 25 biến thể và tra unordered_set -> O(N * L * 26) phép tra.
 *             Xóa từ khỏi tập ngay khi đưa vào hàng đợi để không thăm lại.
 *             Tối ưu thêm: BFS hai chiều (từ cả hai đầu, luôn mở rộng phía nhỏ hơn) giảm mạnh số đỉnh phải thăm.
 * Độ phức tạp: O(N * L * 26)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 26_word_ladder.cpp -o word_ladder
 */

#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

int ladder_length(const std::string &begin, const std::string &end, const std::vector<std::string> &words) {
    std::unordered_set<std::string> dict(words.begin(), words.end());
    if (!dict.count(end)) return 0;
    std::queue<std::pair<std::string, int>> q;
    q.push({begin, 1});
    dict.erase(begin);
    while (!q.empty()) {
        auto [w, d] = q.front();
        q.pop();
        if (w == end) return d;
        for (size_t i = 0; i < w.size(); ++i) {
            char orig = w[i];
            for (char c = 'a'; c <= 'z'; ++c) {
                if (c == orig) continue;
                w[i] = c;
                if (dict.erase(w)) q.push({w, d + 1}); // erase trả về 1 nếu từ có trong tập
            }
            w[i] = orig;
        }
    }
    return 0;
}

int bidirectional(const std::string &begin, const std::string &end, const std::vector<std::string> &words) {
    std::unordered_set<std::string> dict(words.begin(), words.end());
    if (!dict.count(end)) return 0;
    std::unordered_set<std::string> front = {begin}, back = {end};
    dict.erase(begin);
    dict.erase(end);
    for (int steps = 2; !front.empty() && !back.empty(); ++steps) {
        if (front.size() > back.size()) std::swap(front, back); // Luôn mở rộng phía nhỏ hơn
        std::unordered_set<std::string> next;
        for (std::string w : front)
            for (size_t i = 0; i < w.size(); ++i) {
                char orig = w[i];
                for (char c = 'a'; c <= 'z'; ++c) {
                    w[i] = c;
                    if (back.count(w)) return steps;
                    if (dict.erase(w)) next.insert(w);
                }
                w[i] = orig;
            }
        front = std::move(next);
    }
    return 0;
}

int main() {
    std::vector<std::string> words = {"hot", "dot", "dog", "lot", "log", "cog"};
    int len = ladder_length("hit", "cog", words);
    std::cout << "hit -> cog can " << len << " tu (hit, hot, dot, dog, cog)\n";
    assert(len == 5 && bidirectional("hit", "cog", words) == 5);
    std::vector<std::string> no_cog = {"hot", "dot", "dog", "lot", "log"};
    assert(ladder_length("hit", "cog", no_cog) == 0 && bidirectional("hit", "cog", no_cog) == 0);
    assert(ladder_length("a", "c", {"a", "b", "c"}) == 2 && bidirectional("a", "c", {"a", "b", "c"}) == 2);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
