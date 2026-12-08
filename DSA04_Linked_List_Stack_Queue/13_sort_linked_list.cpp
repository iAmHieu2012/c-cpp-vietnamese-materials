/**
 * @file 13_sort_linked_list.cpp
 * @brief Thuật toán 4.13 - Sắp xếp danh sách liên kết bằng Merge Sort (Top-down và Bottom-up O(1) bộ nhớ).
 *
 * Đề bài    : Sắp xếp danh sách liên kết đơn tăng dần trong O(N log N).
 * Ý tưởng   : Merge Sort là lựa chọn tự nhiên cho danh sách liên kết: chia đôi bằng Fast & Slow,
 *             trộn chỉ cần nối lại con trỏ (không cần mảng phụ như với mảng).
 *             Quick Sort/Heap Sort kém phù hợp vì cần truy cập ngẫu nhiên.
 *             Bottom-up: trộn các khối dài 1, 2, 4, ... bằng cách cắt (split) danh sách -> không đệ quy,
 *             bộ nhớ phụ O(1) thật sự. std::list::sort dùng Merge Sort.
 * Độ phức tạp: O(N log N) | Top-down O(log N) stack, Bottom-up O(1)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 13_sort_linked_list.cpp -o sort_linked_list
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

static ListNode *merge(ListNode *a, ListNode *b) {
    ListNode dummy{0, nullptr}, *t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}

ListNode *sort_top_down(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *slow = head, *fast = head->next; // slow dừng ở cuối nửa đầu
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    ListNode *second = slow->next;
    slow->next = nullptr; // Cắt đôi
    return merge(sort_top_down(head), sort_top_down(second));
}

// Cắt n nút đầu tiên khỏi head, trả về phần còn lại
static ListNode *split(ListNode *head, int n) {
    for (int i = 1; head && i < n; ++i) head = head->next;
    if (!head) return nullptr;
    ListNode *rest = head->next;
    head->next = nullptr;
    return rest;
}

ListNode *sort_bottom_up(ListNode *head) {
    int len = 0;
    for (ListNode *p = head; p; p = p->next) ++len;
    ListNode dummy{0, head};
    for (int width = 1; width < len; width *= 2) {
        ListNode *tail = &dummy, *cur = dummy.next;
        while (cur) {
            ListNode *left = cur;
            ListNode *right = split(left, width);
            cur = split(right, width);
            tail->next = merge(left, right);
            while (tail->next) tail = tail->next;
        }
    }
    return dummy.next;
}

int main() {
    ListNode *h = sort_top_down(build({4, 2, 1, 3}));
    std::cout << "Sau khi sap xep: ";
    for (int x : to_vector(h)) std::cout << x << ' ';
    std::cout << '\n';
    assert(to_vector(h) == std::vector<int>({1, 2, 3, 4}));
    free_list(h);

    std::mt19937 rng(83);
    for (int t = 0; t < 300; ++t) {
        std::vector<int> v(rng() % 60);
        for (int &x : v) x = static_cast<int>(rng() % 30) - 10;
        std::vector<int> expected = v;
        std::sort(expected.begin(), expected.end());
        ListNode *a = sort_top_down(build(v)), *b = sort_bottom_up(build(v));
        assert(to_vector(a) == expected && to_vector(b) == expected);
        free_list(a);
        free_list(b);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
