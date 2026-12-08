/**
 * @file 43_distinct_subsequences.cpp
 * @brief Thuật toán 9.43 - Đếm số lần t xuất hiện như DÃY CON của s, và đếm số dãy con khác nhau của s.
 *
 * Đề bài    : (a) "rabbbit" chứa "rabbit" như dãy con theo 3 cách (bỏ một trong ba chữ 'b').
 *             (b) "aba" có bao nhiêu dãy con khác rỗng khác nhau? (a, b, ab, aa, ba, aba -> 6)
 * Ý tưởng   : (a) dp[j] = số cách tạo t[0..j) từ phần đã duyệt của s. Với mỗi ký tự s[i], duyệt j GIẢM dần:
 *                 nếu s[i] == t[j-1] thì dp[j] += dp[j-1] (dùng s[i] làm ký tự thứ j).
 *             (b) end[c] = số dãy con khác nhau KẾT THÚC bằng ký tự c. Gặp c: end[c] = 1 + Σ end[mọi ký tự]
 *                 (nối c vào mọi dãy con đã có, cộng chính "c"). Ghi ĐÈ (không cộng dồn) để khử trùng.
 * Độ phức tạp: (a) O(N * M) | (b) O(N * 26)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 43_distinct_subsequences.cpp -o distinct_subsequences
 */

#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <string>
#include <vector>

long long num_distinct(const std::string &s, const std::string &t) {
    std::vector<long long> dp(t.size() + 1, 0);
    dp[0] = 1;
    for (char c : s)
        for (size_t j = t.size(); j >= 1; --j)
            if (c == t[j - 1]) dp[j] += dp[j - 1];
    return dp[t.size()];
}

long long count_distinct_subseq(const std::string &s) {
    std::array<long long, 26> end{};
    for (char c : s) {
        long long total = 1;
        for (long long e : end) total += e;
        end[c - 'a'] = total;
    }
    long long r = 0;
    for (long long e : end) r += e;
    return r;
}

int main() {
    std::cout << "\"rabbit\" trong \"rabbbit\": " << num_distinct("rabbbit", "rabbit") << " cach; \"aba\" co "
              << count_distinct_subseq("aba") << " day con khac nhau\n";
    assert(num_distinct("rabbbit", "rabbit") == 3 && num_distinct("babgbag", "bag") == 5);
    assert(count_distinct_subseq("aba") == 6 && count_distinct_subseq("aaa") == 3 && count_distinct_subseq("abc") == 7);

    std::mt19937 rng(343);
    for (int k = 0; k < 300; ++k) {
        std::string s(rng() % 12, 'a'), t(1 + rng() % 3, 'a');
        for (char &c : s) c = static_cast<char>('a' + rng() % 2);
        for (char &c : t) c = static_cast<char>('a' + rng() % 2);
        long long cnt = 0;
        std::set<std::string> all;
        for (int mask = 1; mask < (1 << s.size()); ++mask) {
            std::string sub;
            for (size_t i = 0; i < s.size(); ++i) if (mask >> i & 1) sub += s[i];
            cnt += sub == t;
            all.insert(sub);
        }
        assert(num_distinct(s, t) == cnt && count_distinct_subseq(s) == static_cast<long long>(all.size()));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
