/**
 * @file 09_add_two_numbers.cpp
 * @brief Thuật toán 4.9 - Cộng hai số lớn biểu diễn bằng danh sách liên kết (chữ số lưu NGƯỢC).
 *
 * Đề bài    : Mỗi danh sách biểu diễn một số không âm, chữ số hàng đơn vị ở đầu: 2->4->3 là 342.
 *             Trả về danh sách biểu diễn tổng. Số có thể dài hàng nghìn chữ số (vượt long long).
 * Ý tưởng   : Cộng như cộng tay từ hàng đơn vị, mang theo biến nhớ carry. Lặp khi còn chữ số
 *             ở một trong hai số HOẶC còn carry (ví dụ 5 + 5 = 10 phải sinh thêm nút 1).
 * Độ phức tạp: O(max(M, N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 09_add_two_numbers.cpp -o add_two_numbers
 */

#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct ListNode {
    int val;
    ListNode *next;
};

ListNode *build(const std::vector<int> &v) {
    ListNode dummy{0, nullptr}, *tail = &dummy;
    for (int x : v) tail = tail->next = new ListNode{x, nullptr};
    return dummy.next;
}
std::vector<int> to_vector(const ListNode *h) {
    std::vector<int> out;
    for (; h; h = h->next) out.push_back(h->val);
    return out;
}
void free_list(ListNode *h) {
    while (h) { ListNode *n = h->next; delete h; h = n; }
}

ListNode *add_two_numbers(const ListNode *a, const ListNode *b) {
    ListNode dummy{0, nullptr}, *tail = &dummy;
    int carry = 0;
    while (a || b || carry) {
        int sum = carry + (a ? a->val : 0) + (b ? b->val : 0);
        carry = sum / 10;
        tail = tail->next = new ListNode{sum % 10, nullptr};
        if (a) a = a->next;
        if (b) b = b->next;
    }
    return dummy.next;
}

int main() {
    ListNode *a = build({2, 4, 3}), *b = build({5, 6, 4});
    ListNode *s = add_two_numbers(a, b);
    std::cout << "342 + 465 = ";
    auto digits = to_vector(s);
    for (auto it = digits.rbegin(); it != digits.rend(); ++it) std::cout << *it;
    std::cout << '\n';
    assert(digits == std::vector<int>({7, 0, 8}));
    free_list(a); free_list(b); free_list(s);

    ListNode *x = build({9, 9, 9, 9}), *y = build({1});
    ListNode *z = add_two_numbers(x, y); // 9999 + 1 = 10000
    assert(to_vector(z) == std::vector<int>({0, 0, 0, 0, 1}));
    free_list(x); free_list(y); free_list(z);

    std::mt19937 rng(79);
    for (int t = 0; t < 500; ++t) {
        unsigned long long p = rng() % 1000000000ULL, q = rng() % 1000000000ULL;
        auto to_digits = [](unsigned long long v) {
            std::vector<int> d;
            do { d.push_back(static_cast<int>(v % 10)); v /= 10; } while (v);
            return d;
        };
        ListNode *lp = build(to_digits(p)), *lq = build(to_digits(q));
        ListNode *r = add_two_numbers(lp, lq);
        assert(to_vector(r) == to_digits(p + q));
        free_list(lp); free_list(lq); free_list(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
