/**
 * @file 25_euler_path_hierholzer.cpp
 * @brief Thuật toán 8.25 - Đường đi/Chu trình Euler bằng Hierholzer (đi qua MỖI CẠNH đúng một lần).
 *
 * Đề bài    : Đồ thị CÓ HƯỚNG: tìm đường đi dùng mọi cạnh đúng một lần (Reconstruct Itinerary, lắp ghép đoạn DNA).
 * Điều kiện : Có đường Euler <=> (bỏ qua đỉnh cô lập) đồ thị liên thông yếu và:
 *             - mọi đỉnh có bậc vào == bậc ra (khi đó là CHU TRÌNH), hoặc
 *             - đúng một đỉnh ra = vào + 1 (điểm đầu) và đúng một đỉnh vào = ra + 1 (điểm cuối).
 * Ý tưởng   : Hierholzer: đi theo cạnh chưa dùng tới khi bị kẹt; khi kẹt thì ghi đỉnh đó vào kết quả và lùi lại.
 *             Các chu trình con được "ghép" tự động. Kết quả cuối cùng cần ĐẢO NGƯỢC.
 *             Muốn đường đi nhỏ nhất theo từ điển: sắp danh sách kề tăng dần và luôn lấy cạnh nhỏ nhất trước.
 * Độ phức tạp: O(N + M) (thêm O(M log M) nếu sắp xếp)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 25_euler_path_hierholzer.cpp -o euler_path
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

// Trả về đường Euler (danh sách đỉnh, dài M + 1) hoặc rỗng nếu không tồn tại
std::vector<int> euler_path(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<int>> adj(n);
    std::vector<int> in(n, 0), out(n, 0);
    for (auto [u, v] : edges) { adj[u].push_back(v); ++out[u]; ++in[v]; }
    for (auto &l : adj) std::sort(l.rbegin(), l.rend()); // pop_back lấy đỉnh nhỏ nhất
    int start = -1, plus = 0, minus = 0;
    for (int u = 0; u < n; ++u) {
        if (out[u] - in[u] == 1) { ++plus; start = u; }
        else if (in[u] - out[u] == 1) ++minus;
        else if (in[u] != out[u]) return {};
    }
    if (!(plus == 0 && minus == 0) && !(plus == 1 && minus == 1)) return {};
    if (start == -1) for (int u = 0; u < n; ++u) if (out[u] > 0) { start = u; break; }
    if (start == -1) return {0};

    std::vector<int> path, st = {start};
    while (!st.empty()) {
        int u = st.back();
        if (!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();
            st.push_back(v);
        } else {
            path.push_back(u);
            st.pop_back();
        }
    }
    if (path.size() != edges.size() + 1) return {}; // Đồ thị không liên thông
    std::reverse(path.begin(), path.end());
    return path;
}

// Reconstruct Itinerary: dùng hết vé máy bay, xuất phát từ "JFK", thứ tự từ điển nhỏ nhất
std::vector<std::string> itinerary(const std::vector<std::pair<std::string, std::string>> &tickets) {
    std::map<std::string, int> id;
    for (auto &[a, b] : tickets) { id.emplace(a, 0); id.emplace(b, 0); }
    std::vector<std::string> name;
    for (auto &[s, i] : id) { i = static_cast<int>(name.size()); name.push_back(s); } // map đã sắp xếp -> id tăng theo từ điển
    std::vector<std::pair<int, int>> e;
    for (auto &[a, b] : tickets) e.push_back({id[a], id[b]});
    auto p = euler_path(static_cast<int>(name.size()), e);
    std::vector<std::string> res;
    for (int v : p) res.push_back(name[v]);
    return res;
}

int main() {
    auto r = itinerary({{"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}});
    std::cout << "Lich trinh: ";
    for (auto &s : r) std::cout << s << ' ';
    std::cout << '\n';
    assert(r == std::vector<std::string>({"JFK", "MUC", "LHR", "SFO", "SJC"}));
    auto r2 = itinerary({{"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"}});
    assert(r2 == std::vector<std::string>({"JFK", "ATL", "JFK", "SFO", "ATL", "SFO"}));

    auto cyc = euler_path(3, {{0, 1}, {1, 2}, {2, 0}});
    assert(cyc == std::vector<int>({0, 1, 2, 0}));
    assert(euler_path(3, {{0, 1}, {0, 2}}).empty());          // Hai đỉnh có bậc ra > bậc vào
    assert(euler_path(4, {{0, 1}, {1, 0}, {2, 3}, {3, 2}}).empty()); // Hai thành phần rời nhau
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
