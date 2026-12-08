/**
 * @file 15_queue_reconstruction.cpp
 * @brief Thuật toán 10.15 - Dựng lại hàng người theo chiều cao (Queue Reconstruction by Height).
 *
 * Đề bài    : Mỗi người là (h, k): cao h, và có đúng k người đứng TRƯỚC có chiều cao >= h. Hàng bị xáo trộn,
 *             hãy xếp lại đúng thứ tự.
 * Ý tưởng   : Xếp người CAO trước: người thấp hơn chèn vào sau không ảnh hưởng tới giá trị k của người cao.
 *             Sắp theo h giảm dần, cùng h thì k tăng dần; lần lượt CHÈN mỗi người vào vị trí k của hàng kết quả
 *             (lúc chèn, mọi người đã đứng trong hàng đều cao >= h nên vị trí k thỏa đúng điều kiện).
 * Độ phức tạp: O(N^2) do chèn vào vector (O(N log N) với Fenwick/order statistic)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 15_queue_reconstruction.cpp -o queue_reconstruction
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

using Person = std::pair<int, int>; // (h, k)

std::vector<Person> reconstruct_queue(std::vector<Person> people) {
    std::sort(people.begin(), people.end(), [](const Person &a, const Person &b) {
        return a.first > b.first || (a.first == b.first && a.second < b.second);
    });
    std::vector<Person> q;
    for (const Person &p : people) q.insert(q.begin() + p.second, p);
    return q;
}

static bool valid(const std::vector<Person> &q) {
    for (size_t i = 0; i < q.size(); ++i) {
        int cnt = 0;
        for (size_t j = 0; j < i; ++j) cnt += q[j].first >= q[i].first;
        if (cnt != q[i].second) return false;
    }
    return true;
}

int main() {
    auto q = reconstruct_queue({{7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}});
    std::cout << "Hang dung:";
    for (auto [h, k] : q) std::cout << " (" << h << "," << k << ")";
    std::cout << '\n';
    assert(q == std::vector<Person>({{5, 0}, {7, 0}, {5, 2}, {6, 1}, {4, 4}, {7, 1}}));

    std::mt19937 rng(415);
    for (int t = 0; t < 500; ++t) {
        std::vector<Person> line(rng() % 10); // Sinh một hàng thật rồi tính k, xáo trộn, dựng lại
        for (auto &p : line) p.first = static_cast<int>(rng() % 6);
        for (size_t i = 0; i < line.size(); ++i) {
            line[i].second = 0;
            for (size_t j = 0; j < i; ++j) line[i].second += line[j].first >= line[i].first;
        }
        auto shuffled = line;
        std::shuffle(shuffled.begin(), shuffled.end(), rng);
        assert(valid(reconstruct_queue(shuffled)));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
