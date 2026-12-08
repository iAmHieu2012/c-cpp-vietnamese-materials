/**
 * @file 27_top_k_frequent.cpp
 * @brief Thuật toán 6.27 - K phần tử xuất hiện nhiều nhất: Min-Heap O(N log K) và Bucket Sort O(N).
 *
 * Đề bài    : Cho mảng, trả về K giá trị có tần suất cao nhất (giả sử đáp án duy nhất).
 * Ý tưởng   : Đếm tần suất bằng hash map, rồi:
 *             - Heap: Min-Heap theo tần suất, giữ tối đa K phần tử (như bài 26). O(N log K).
 *             - Bucket: bucket[f] = các giá trị có tần suất f (f <= N). Duyệt f từ N về 1, lấy đủ K. O(N).
 * Độ phức tạp: O(N log K) hoặc O(N)
 * Ứng dụng  : Từ khóa tìm kiếm phổ biến, sản phẩm bán chạy, địa chỉ IP truy cập nhiều nhất.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 27_top_k_frequent.cpp -o top_k_frequent
 */

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<int> top_k_heap(const std::vector<int> &a, size_t k) {
    std::unordered_map<int, int> freq;
    for (int x : a) ++freq[x];
    using P = std::pair<int, int>; // (tần suất, giá trị)
    std::priority_queue<P, std::vector<P>, std::greater<P>> heap;
    for (auto &[val, f] : freq) {
        heap.emplace(f, val);
        if (heap.size() > k) heap.pop();
    }
    std::vector<int> res;
    while (!heap.empty()) { res.push_back(heap.top().second); heap.pop(); }
    std::reverse(res.begin(), res.end()); // Nhiều nhất đứng đầu
    return res;
}

std::vector<int> top_k_bucket(const std::vector<int> &a, size_t k) {
    std::unordered_map<int, int> freq;
    for (int x : a) ++freq[x];
    std::vector<std::vector<int>> bucket(a.size() + 1);
    for (auto &[val, f] : freq) bucket[f].push_back(val);
    std::vector<int> res;
    for (size_t f = a.size(); f >= 1 && res.size() < k; --f)
        for (int v : bucket[f]) if (res.size() < k) res.push_back(v);
    return res;
}

int main() {
    std::vector<int> a = {1, 1, 1, 2, 2, 3, 4, 4, 4, 4};
    auto r = top_k_heap(a, 2);
    std::cout << "2 gia tri xuat hien nhieu nhat: " << r[0] << ' ' << r[1] << '\n';
    assert(r == std::vector<int>({4, 1}));
    assert(top_k_bucket(a, 2) == std::vector<int>({4, 1}));
    assert(top_k_heap({7}, 1) == std::vector<int>({7}));
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
