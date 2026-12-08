/**
 * @file 02_reverse_linked_list.cpp
 * @brief Thuật toán 4.2 - Đảo ngược danh sách liên kết: vòng lặp, đệ quy và đảo một đoạn [left, right].
 *
 * Đề bài    : (a) Đảo ngược toàn bộ danh sách. (b) Chỉ đảo các nút từ vị trí left tới right (đánh số từ 1).
 * Ý tưởng   : Vòng lặp với 3 con trỏ prev, cur, next: lần lượt quay ngược mũi tên cur->next = prev.
 *             Đệ quy: đảo phần sau head trước, rồi cho head->next->next = head và head->next = nullptr.
 *             Đảo đoạn: dùng dummy node, đi tới nút trước left, rồi lặp "nhổ nút kế tiếp lên đầu đoạn".
 * Độ phức tạp: O(N) thời gian | vòng lặp O(1) bộ nhớ, đệ quy O(N) stack
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 02_reverse_linked_list.cpp -o reverse_linked_list
 */

#include <algorithm>
#include <cassert>
#include <iostream>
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

ListNode *reverse_iterative(ListNode *head) {
    ListNode *prev = nullptr, *cur = head;
    while (cur) {
        ListNode *next = cur->next; // Lưu lại trước khi đổi hướng mũi tên
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

ListNode *reverse_recursive(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *new_head = reverse_recursive(head->next);
    head->next->next = head; // Nút sau head (giờ là đuôi của phần đã đảo) trỏ ngược về head
    head->next = nullptr;
    return new_head;
}

ListNode *reverse_between(ListNode *head, int left, int right) {
    ListNode dummy{0, head};
    ListNode *before = &dummy;
    for (int i = 1; i < left; ++i) before = before->next;
    ListNode *start = before->next; // Nút này sẽ dần bị đẩy về cuối đoạn
    for (int i = 0; i < right - left; ++i) {
        ListNode *moved = start->next;
        start->next = moved->next;
        moved->next = before->next;
        before->next = moved;
    }
    return dummy.next;
}

int main() {
    ListNode *h = reverse_iterative(build({1, 2, 3, 4, 5}));
    std::cout << "Dao nguoc: ";
    for (int x : to_vector(h)) std::cout << x << ' ';
    std::cout << '\n';
    assert(to_vector(h) == std::vector<int>({5, 4, 3, 2, 1}));
    h = reverse_recursive(h);
    assert(to_vector(h) == std::vector<int>({1, 2, 3, 4, 5}));
    h = reverse_between(h, 2, 4);
    assert(to_vector(h) == std::vector<int>({1, 4, 3, 2, 5}));
    free_list(h);

    assert(reverse_iterative(nullptr) == nullptr);
    for (int n = 1; n <= 8; ++n)
        for (int l = 1; l <= n; ++l)
            for (int r = l; r <= n; ++r) {
                std::vector<int> v(n);
                for (int i = 0; i < n; ++i) v[i] = i;
                ListNode *x = reverse_between(build(v), l, r);
                std::reverse(v.begin() + l - 1, v.begin() + r);
                assert(to_vector(x) == v);
                free_list(x);
            }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
