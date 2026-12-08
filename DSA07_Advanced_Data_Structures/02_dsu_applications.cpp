/**
 * @file 02_dsu_applications.cpp
 * @brief Thuật toán 7.2 - Ứng dụng DSU: số đảo, cạnh thừa tạo chu trình, gộp tài khoản theo email.
 *
 * Đề bài    : (a) Number of Islands: đếm vùng '1' liên thông 4 hướng trên lưới.
 *             (b) Redundant Connection: cây N đỉnh được thêm 1 cạnh -> tìm cạnh (xuất hiện sau cùng) tạo chu trình.
 *             (c) Accounts Merge: các tài khoản có chung ít nhất một email là của cùng một người -> gộp lại.
 * Ý tưởng   : (a) Mỗi ô '1' là một phần tử; hợp với ô '1' bên phải và bên dưới; đáp án = số tập chứa ô '1'.
 *             (b) Duyệt cạnh; nếu hai đầu ĐÃ cùng tập thì cạnh này đóng chu trình.
 *             (c) Gán id cho mỗi email, hợp các email trong cùng tài khoản, gom email theo đại diện.
 * Độ phức tạp: Gần tuyến tính O((N + M) α(N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_dsu_applications.cpp -o dsu_applications
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct DSU {
    std::vector<int> p, sz;
    explicit DSU(int n) : p(n), sz(n, 1) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int num_islands(const std::vector<std::string> &grid) {
    int R = static_cast<int>(grid.size()), C = R ? static_cast<int>(grid[0].size()) : 0;
    DSU d(R * C);
    int land = 0, merges = 0;
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] != '1') continue;
            ++land;
            if (c + 1 < C && grid[r][c + 1] == '1') merges += d.unite(r * C + c, r * C + c + 1);
            if (r + 1 < R && grid[r + 1][c] == '1') merges += d.unite(r * C + c, (r + 1) * C + c);
        }
    return land - merges; // Mỗi lần hợp thành công giảm 1 thành phần
}

std::pair<int, int> redundant_connection(const std::vector<std::pair<int, int>> &edges, int n) {
    DSU d(n + 1);
    for (auto [u, v] : edges)
        if (!d.unite(u, v)) return {u, v};
    return {-1, -1};
}

using Account = std::vector<std::string>; // [tên, email1, email2, ...]
std::vector<Account> accounts_merge(const std::vector<Account> &accounts) {
    std::unordered_map<std::string, int> id;
    std::unordered_map<std::string, std::string> owner;
    for (auto &acc : accounts)
        for (size_t i = 1; i < acc.size(); ++i)
            if (!id.count(acc[i])) { int k = static_cast<int>(id.size()); id[acc[i]] = k; owner[acc[i]] = acc[0]; }
    DSU d(static_cast<int>(id.size()));
    for (auto &acc : accounts)
        for (size_t i = 2; i < acc.size(); ++i) d.unite(id[acc[1]], id[acc[i]]);
    std::map<int, std::vector<std::string>> groups;
    for (auto &[email, k] : id) groups[d.find(k)].push_back(email);
    std::vector<Account> res;
    for (auto &[root, emails] : groups) {
        std::sort(emails.begin(), emails.end());
        Account a = {owner[emails[0]]};
        a.insert(a.end(), emails.begin(), emails.end());
        res.push_back(a);
    }
    std::sort(res.begin(), res.end());
    return res;
}

int main() {
    std::vector<std::string> grid = {"11000", "11000", "00100", "00011"};
    std::cout << "So dao = " << num_islands(grid) << '\n';
    assert(num_islands(grid) == 3);
    assert(num_islands({"111", "010", "111"}) == 1);

    auto e = redundant_connection({{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}}, 5);
    std::cout << "Canh thua: " << e.first << "-" << e.second << '\n';
    assert(e == std::make_pair(1, 4));

    auto merged = accounts_merge({{"John", "a@x", "b@x"}, {"John", "c@x"}, {"John", "b@x", "d@x"}, {"Mary", "m@x"}});
    assert(merged.size() == 3);
    assert(merged[0] == Account({"John", "a@x", "b@x", "d@x"}));
    assert(merged[1] == Account({"John", "c@x"}) && merged[2] == Account({"Mary", "m@x"}));
    std::cout << "Gop tai khoan: 4 -> " << merged.size() << " nguoi\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
