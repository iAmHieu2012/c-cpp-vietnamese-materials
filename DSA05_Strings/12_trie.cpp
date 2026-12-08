/**
 * @file 12_trie.cpp
 * @brief Thuật toán 5.12 - Cây tiền tố (Trie): thêm, tìm, xóa, đếm theo tiền tố và gợi ý tự động hoàn thành.
 *
 * Đề bài    : Lưu một từ điển, hỗ trợ: insert(word), search(word), starts_with(prefix) (đếm số từ có tiền tố),
 *             erase(word) và autocomplete(prefix) liệt kê các từ theo thứ tự từ điển.
 * Ý tưởng   : Mỗi nút là một tiền tố; cạnh mang một ký tự. Nút lưu pass (số từ đi qua) và end (số từ kết thúc).
 *             Các nút được lưu trong một vector (chỉ số thay cho con trỏ) -> không rò rỉ, cache tốt.
 * Độ phức tạp: Mỗi thao tác O(L) với L là độ dài từ, KHÔNG phụ thuộc số từ trong từ điển
 *             Bộ nhớ O(tổng độ dài * 26) trong trường hợp xấu.
 * Ứng dụng  : Gợi ý tìm kiếm, kiểm tra chính tả, định tuyến IP (longest prefix match), bài XOR lớn nhất.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_trie.cpp -o trie
 */

#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

class Trie {
    struct Node {
        std::array<int, 26> next;
        int pass = 0, end = 0;
        Node() { next.fill(-1); }
    };

public:
    Trie() : nodes_(1) {}

    void insert(const std::string &w) {
        int cur = 0;
        ++nodes_[cur].pass;
        for (char ch : w) {
            int c = ch - 'a';
            if (nodes_[cur].next[c] == -1) {
                nodes_[cur].next[c] = static_cast<int>(nodes_.size());
                nodes_.emplace_back(); // Có thể làm vector cấp phát lại -> KHÔNG giữ tham chiếu Node& qua dòng này
            }
            cur = nodes_[cur].next[c];
            ++nodes_[cur].pass;
        }
        ++nodes_[cur].end;
    }
    int count_word(const std::string &w) const { int n = walk(w); return n < 0 ? 0 : nodes_[n].end; }
    bool search(const std::string &w) const { return count_word(w) > 0; }
    int starts_with(const std::string &p) const { int n = walk(p); return n < 0 ? 0 : nodes_[n].pass; }

    bool erase(const std::string &w) {
        if (!search(w)) return false;
        int cur = 0;
        --nodes_[cur].pass;
        for (char ch : w) {
            cur = nodes_[cur].next[ch - 'a'];
            --nodes_[cur].pass; // Nút có pass == 0 coi như đã bị xóa
        }
        --nodes_[cur].end;
        return true;
    }

    std::vector<std::string> autocomplete(const std::string &prefix) const {
        std::vector<std::string> out;
        int n = walk(prefix);
        std::string cur = prefix;
        if (n >= 0) collect(n, cur, out);
        return out;
    }

private:
    int walk(const std::string &s) const {
        int cur = 0;
        for (char ch : s) {
            cur = nodes_[cur].next[ch - 'a'];
            if (cur == -1 || nodes_[cur].pass == 0) return -1;
        }
        return cur;
    }
    void collect(int n, std::string &cur, std::vector<std::string> &out) const {
        for (int k = 0; k < nodes_[n].end; ++k) out.push_back(cur);
        for (int c = 0; c < 26; ++c) {
            int child = nodes_[n].next[c];
            if (child == -1 || nodes_[child].pass == 0) continue;
            cur.push_back(static_cast<char>('a' + c));
            collect(child, cur, out);
            cur.pop_back();
        }
    }
    std::vector<Node> nodes_;
};

int main() {
    Trie t;
    for (const char *w : {"apple", "app", "application", "apply", "banana", "band"}) t.insert(w);
    std::cout << "Goi y cho \"appl\": ";
    for (auto &w : t.autocomplete("appl")) std::cout << w << ' ';
    std::cout << '\n';
    assert(t.autocomplete("appl") == std::vector<std::string>({"apple", "application", "apply"}));
    assert(t.search("app") && !t.search("ap") && t.starts_with("ap") == 4 && t.starts_with("ban") == 2);
    assert(t.erase("app") && !t.search("app") && t.search("apple") && t.starts_with("app") == 3);
    assert(!t.erase("app"));

    // Đối chiếu với std::map đếm từ
    Trie tr;
    std::map<std::string, int> ref;
    std::mt19937 rng(112);
    for (int op = 0; op < 3000; ++op) {
        std::string w(1 + rng() % 4, 'a');
        for (char &c : w) c = static_cast<char>('a' + rng() % 3);
        if (rng() % 3) { tr.insert(w); ++ref[w]; }
        else {
            bool had = ref.count(w) && ref[w] > 0;
            assert(tr.erase(w) == had);
            if (had && --ref[w] == 0) ref.erase(w);
        }
        std::string p = w.substr(0, 1 + rng() % w.size());
        int cnt = 0;
        for (auto &[word, c] : ref) if (word.compare(0, p.size(), p) == 0) cnt += c;
        assert(tr.starts_with(p) == cnt && tr.count_word(w) == (ref.count(w) ? ref[w] : 0));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
