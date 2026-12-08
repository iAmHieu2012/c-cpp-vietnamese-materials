/**
 * @file 14_palindrome_partitioning_all.cpp
 * @brief Thuật toán 11.14 - Liệt kê MỌI cách chia chuỗi thành các đoạn đều là palindrome (quay lui + bảng DP).
 *
 * Đề bài    : "aab" -> [a, a, b], [aa, b].
 * Ý tưởng   : Quay lui chọn đoạn ĐẦU TIÊN s[start..end] là palindrome, rồi đệ quy phần còn lại.
 *             Kiểm tra palindrome O(1) nhờ bảng pal[i][j] tính trước (nhóm 9, bài 50) thay vì O(N) mỗi lần.
 *             (Chỉ cần SỐ lát cắt ít nhất thì dùng DP, nhóm 9 bài 28; cần LIỆT KÊ thì phải quay lui.)
 *             Số cách có thể tới 2^(N-1) ("aaaa...a").
 * Độ phức tạp: O(N * 2^N) trường hợp xấu
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_palindrome_partitioning_all.cpp -o palindrome_partitioning
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

class PalindromePartition {
public:
    explicit PalindromePartition(const std::string &s) : s_(s), pal_(s.size(), std::vector<bool>(s.size(), false)) {
        int n = static_cast<int>(s.size());
        for (int i = n - 1; i >= 0; --i)
            for (int j = i; j < n; ++j) pal_[i][j] = s[i] == s[j] && (j - i < 2 || pal_[i + 1][j - 1]);
    }
    std::vector<std::vector<std::string>> all() {
        std::vector<std::vector<std::string>> out;
        std::vector<std::string> cur;
        go(0, cur, out);
        return out;
    }

private:
    void go(size_t start, std::vector<std::string> &cur, std::vector<std::vector<std::string>> &out) {
        if (start == s_.size()) { out.push_back(cur); return; }
        for (size_t end = start; end < s_.size(); ++end) {
            if (!pal_[start][end]) continue;
            cur.push_back(s_.substr(start, end - start + 1));
            go(end + 1, cur, out);
            cur.pop_back();
        }
    }
    std::string s_;
    std::vector<std::vector<bool>> pal_;
};

int main() {
    auto r = PalindromePartition("aab").all();
    std::cout << "\"aab\":";
    for (auto &p : r) {
        std::cout << " [";
        for (size_t i = 0; i < p.size(); ++i) std::cout << (i ? "," : "") << p[i];
        std::cout << ']';
    }
    std::cout << '\n';
    assert(r == std::vector<std::vector<std::string>>({{"a", "a", "b"}, {"aa", "b"}}));
    for (int n = 1; n <= 12; ++n) // "aaa...a": mọi cách cắt đều hợp lệ -> 2^(n-1)
        assert(PalindromePartition(std::string(n, 'a')).all().size() == (1u << (n - 1)));
    assert(PalindromePartition("abc").all().size() == 1);
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
