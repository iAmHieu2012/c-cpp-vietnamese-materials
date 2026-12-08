/**
 * @file 07_palindrome_linked_list.cpp
 * @brief Thuật toán 4.7 - Kiểm tra danh sách liên kết đối xứng (Palindrome) với O(1) bộ nhớ.
 *
 * Đề bài    : Danh sách có đọc xuôi và đọc ngược giống nhau không? Yêu cầu O(N) thời gian, O(1) bộ nhớ.
 * Ý tưởng   : 1) Tìm nút giữa bằng Fast & Slow. 2) Đảo ngược nửa sau. 3) So sánh hai nửa.
 *             4) Đảo ngược lại nửa sau để TRẢ DANH SÁCH VỀ NGUYÊN TRẠNG (hàm kiểm tra không nên phá dữ liệu).
 *             Kết hợp 3 kỹ thuật cơ bản: middle (bài 4), reverse (bài 2), duyệt song song.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ (cách chép ra vector cần O(N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 07_palindrome_linked_list.cpp -o palindrome_linked_list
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

static ListNode *reverse(ListNode *h) {
    ListNode *prev = nullptr;
    while (h) { ListNode *n = h->next; h->next = prev; prev = h; h = n; }
    return prev;
}

bool is_palindrome(ListNode *head) {
    if (!head || !head->next) return true;
    ListNode *slow = head, *fast = head; // slow dừng ở cuối nửa đầu
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    ListNode *second = reverse(slow->next);
    bool ok = true;
    for (ListNode *p = head, *q = second; q; p = p->next, q = q->next) {
        if (p->val != q->val) { ok = false; break; }
    }
    slow->next = reverse(second); // Khôi phục danh sách
    return ok;
}

int main() {
    ListNode *a = build({1, 2, 2, 1}), *b = build({1, 2, 3});
    std::cout << "1->2->2->1: " << (is_palindrome(a) ? "doi xung" : "khong") << '\n';
    assert(is_palindrome(a) && !is_palindrome(b));
    assert(to_vector(a) == std::vector<int>({1, 2, 2, 1})); // Đã được khôi phục
    free_list(a);
    free_list(b);

    std::mt19937 rng(77);
    for (int t = 0; t < 500; ++t) {
        std::vector<int> v(rng() % 10);
        for (int &x : v) x = static_cast<int>(rng() % 2);
        if (rng() % 2) for (size_t i = 0; i < v.size() / 2; ++i) v[v.size() - 1 - i] = v[i];
        std::vector<int> rev(v.rbegin(), v.rend());
        ListNode *h = build(v);
        assert(is_palindrome(h) == (v == rev) && to_vector(h) == v);
        free_list(h);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
