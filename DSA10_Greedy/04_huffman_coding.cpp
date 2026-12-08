/**
 * @file 04_huffman_coding.cpp
 * @brief Thuật toán 10.4 - Mã Huffman: nén văn bản bằng mã tiền tố tối ưu, có mã hóa và giải mã.
 *
 * Đề bài    : Gán cho mỗi ký tự một chuỗi bit sao cho không mã nào là tiền tố của mã khác (giải mã không nhập nhằng)
 *             và tổng số bit của văn bản là NHỎ NHẤT.
 * Ý tưởng   : Ký tự xuất hiện nhiều -> mã ngắn. Tham lam: đưa mọi ký tự (tần suất) vào Min-Heap; lặp lấy HAI nút
 *             có tần suất nhỏ nhất, gộp thành nút cha có tần suất bằng tổng, đẩy lại vào heap. Nút cuối cùng là gốc.
 *             Mã của ký tự = đường đi từ gốc tới lá (trái = 0, phải = 1).
 *             Tổng số bit = tổng tần suất của mọi nút được tạo ra khi gộp.
 * Độ phức tạp: O(K log K) dựng cây (K ký tự khác nhau) | mã hóa/giải mã O(độ dài)
 * Ứng dụng  : Một bước trong DEFLATE (zip, gzip, PNG) và JPEG.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_huffman_coding.cpp -o huffman_coding
 */

#include <cassert>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <queue>
#include <string>
#include <vector>

struct Node {
    long long freq;
    char ch;
    std::unique_ptr<Node> left, right;
};

class Huffman {
public:
    explicit Huffman(const std::string &text) {
        std::map<char, long long> freq;
        for (char c : text) ++freq[c];
        auto cmp = [](const Node *a, const Node *b) { return a->freq > b->freq; };
        std::priority_queue<Node *, std::vector<Node *>, decltype(cmp)> pq(cmp);
        for (auto [c, f] : freq) pq.push(new Node{f, c, nullptr, nullptr});
        while (pq.size() > 1) {
            Node *a = pq.top(); pq.pop();
            Node *b = pq.top(); pq.pop();
            pq.push(new Node{a->freq + b->freq, 0, std::unique_ptr<Node>(a), std::unique_ptr<Node>(b)});
        }
        if (!pq.empty()) root_.reset(pq.top());
        if (root_ && !root_->left) codes_[root_->ch] = "0"; // Chỉ có một loại ký tự
        else build_codes(root_.get(), "");
    }
    const std::map<char, std::string> &codes() const { return codes_; }
    std::string encode(const std::string &text) const {
        std::string bits;
        for (char c : text) bits += codes_.at(c);
        return bits;
    }
    std::string decode(const std::string &bits) const {
        std::string out;
        if (!root_->left) return std::string(bits.size(), root_->ch);
        const Node *n = root_.get();
        for (char b : bits) {
            n = (b == '0') ? n->left.get() : n->right.get();
            if (!n->left) { out += n->ch; n = root_.get(); }
        }
        return out;
    }

private:
    void build_codes(const Node *n, const std::string &prefix) {
        if (!n) return;
        if (!n->left) { codes_[n->ch] = prefix; return; }
        build_codes(n->left.get(), prefix + "0");
        build_codes(n->right.get(), prefix + "1");
    }
    std::unique_ptr<Node> root_;
    std::map<char, std::string> codes_;
};

int main() {
    std::string text = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabbbbbbbbbbbbbcccccccccccc"
                       "ddddddddddddddddeeeeeeeeefffff"; // a:45 b:13 c:12 d:16 e:9 f:5 (ví dụ CLRS)
    Huffman h(text);
    std::cout << "Bang ma Huffman:\n";
    for (auto &[c, code] : h.codes()) std::cout << "  " << c << " -> " << code << '\n';
    std::string bits = h.encode(text);
    std::cout << "Do dai: " << text.size() * 8 << " bit (ASCII) -> " << bits.size() << " bit\n";
    assert(bits.size() == 224 && h.decode(bits) == text); // CLRS: 224 bit, so với 300 bit mã độ dài cố định 3
    Huffman one("zzzz");
    assert(one.decode(one.encode("zzzz")) == "zzzz");
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
