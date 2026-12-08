/**
 * @file 11_boats_to_save_people.cpp
 * @brief Thuật toán 10.11 - Thuyền cứu hộ (Boats to Save People): tham lam ghép người nặng nhất với người nhẹ nhất.
 *
 * Đề bài    : Mỗi thuyền chở tối đa 2 người và tải tối đa limit. Cần ít nhất bao nhiêu thuyền?
 * Ý tưởng   : Sắp xếp. Người NẶNG NHẤT chắc chắn phải đi một thuyền; ghép thêm người NHẸ NHẤT nếu vừa tải.
 *             Nếu người nhẹ nhất cũng không ghép được với người nặng nhất thì không ai ghép được -> đi một mình.
 *             Two Pointers từ hai đầu.
 * Độ phức tạp: O(N log N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 11_boats_to_save_people.cpp -o boats
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

int num_boats(std::vector<int> w, int limit) {
    std::sort(w.begin(), w.end());
    int boats = 0, i = 0, j = static_cast<int>(w.size()) - 1;
    while (i <= j) {
        if (w[i] + w[j] <= limit) ++i; // Người nhẹ nhất đi cùng
        --j;
        ++boats;
    }
    return boats;
}

// Vét cạn: ghép cặp tối đa bằng đệ quy trên tập người còn lại
static int brute(std::vector<int> w, int limit) {
    if (w.empty()) return 0;
    int first = w.back();
    w.pop_back();
    int best = 1 + brute(w, limit);
    for (size_t k = 0; k < w.size(); ++k)
        if (first + w[k] <= limit) {
            auto rest = w;
            rest.erase(rest.begin() + k);
            best = std::min(best, 1 + brute(rest, limit));
        }
    return best;
}

int main() {
    std::cout << "[3,2,2,1], limit 3: " << num_boats({3, 2, 2, 1}, 3) << " thuyen\n";
    assert(num_boats({3, 2, 2, 1}, 3) == 3 && num_boats({3, 5, 3, 4}, 5) == 4 && num_boats({1, 2}, 3) == 1);
    std::mt19937 rng(411);
    for (int t = 0; t < 300; ++t) {
        int limit = 5 + static_cast<int>(rng() % 6);
        std::vector<int> w(rng() % 8);
        for (int &x : w) x = 1 + static_cast<int>(rng() % limit);
        assert(num_boats(w, limit) == brute(w, limit));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
