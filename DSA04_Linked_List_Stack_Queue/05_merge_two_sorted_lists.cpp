/**
 * @file 05_merge_two_sorted_lists.cpp
 * @brief Thuật toán 4.5 - Trộn hai danh sách liên kết đã sắp xếp (không cấp phát nút mới).
 *
 * Đề bài    : Trộn hai danh sách tăng dần thành một danh sách tăng dần bằng cách NỐI LẠI các nút có sẵn.
 * Ý tưởng   : Dummy node làm đầu tạm, con trỏ tail luôn trỏ tới nút cuối của kết quả.
 *             Mỗi bước nối nút nhỏ hơn trong hai đầu danh sách vào tail. Hết một bên thì nối nguyên bên còn lại.
 * Độ phức tạp: O(M + N) thời gian | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 05_merge_two_sorted_lists.cpp -o merge_two_sorted_lists
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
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

ListNode *merge_two(ListNode *a, ListNode *b) {
    ListNode dummy{0, nullptr}, *tail = &dummy;
    while (a && b) {
        if (a->val <= b->val) { tail->next = a; a = a->next; } // '<=' giữ ổn định
        else { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

int main() {
    ListNode *m = merge_two(build({1, 2, 4}), build({1, 3, 4}));
    std::cout << "Sau khi tron: ";
    for (int x : to_vector(m)) std::cout << x << ' ';
    std::cout << '\n';
    assert(to_vector(m) == std::vector<int>({1, 1, 2, 3, 4, 4}));
    free_list(m);

    std::mt19937 rng(75);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> a(rng() % 15), b(rng() % 15);
        for (int &x : a) x = static_cast<int>(rng() % 30);
        for (int &x : b) x = static_cast<int>(rng() % 30);
        std::sort(a.begin(), a.end());
        std::sort(b.begin(), b.end());
        std::vector<int> expected;
        std::merge(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(expected));
        ListNode *r = merge_two(build(a), build(b));
        assert(to_vector(r) == expected);
        free_list(r);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
