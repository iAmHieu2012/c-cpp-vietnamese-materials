/**
 * @file 10_reverse_k_group.cpp
 * @brief Thuật toán 4.10 - Đảo ngược từng nhóm K nút (Reverse Nodes in k-Group).
 *
 * Đề bài    : Đảo ngược từng khối K nút liên tiếp. Khối cuối nếu chưa đủ K nút thì giữ nguyên.
 *             Ví dụ K = 3: 1->2->3->4->5->6->7->8  =>  3->2->1->6->5->4->7->8
 * Ý tưởng   : group_prev là nút đứng trước khối hiện tại. Kiểm tra còn đủ K nút không; nếu đủ thì đảo
 *             khối đó (giống đảo toàn bộ nhưng dừng sau K nút), nối khối đã đảo vào group_prev và phần sau.
 *             Nút ĐẦU cũ của khối trở thành nút CUỐI -> là group_prev cho khối kế tiếp.
 * Độ phức tạp: O(N) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_reverse_k_group.cpp -o reverse_k_group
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

ListNode *reverse_k_group(ListNode *head, int k) {
    ListNode dummy{0, head};
    ListNode *group_prev = &dummy;
    while (true) {
        ListNode *kth = group_prev;
        for (int i = 0; i < k && kth; ++i) kth = kth->next;
        if (!kth) break; // Không đủ K nút
        ListNode *group_next = kth->next;
        ListNode *prev = group_next, *cur = group_prev->next; // Nút đầu khối sẽ trỏ tới group_next
        while (cur != group_next) {
            ListNode *next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        ListNode *old_first = group_prev->next;
        group_prev->next = kth; // kth giờ là đầu khối
        group_prev = old_first;
    }
    return dummy.next;
}

int main() {
    ListNode *h = reverse_k_group(build({1, 2, 3, 4, 5, 6, 7, 8}), 3);
    std::cout << "K = 3: ";
    for (int x : to_vector(h)) std::cout << x << ' ';
    std::cout << '\n';
    assert(to_vector(h) == std::vector<int>({3, 2, 1, 6, 5, 4, 7, 8}));
    free_list(h);

    for (int n = 0; n <= 10; ++n)
        for (int k = 1; k <= 11; ++k) {
            std::vector<int> v(n);
            for (int i = 0; i < n; ++i) v[i] = i;
            ListNode *r = reverse_k_group(build(v), k);
            for (int s = 0; s + k <= n; s += k) std::reverse(v.begin() + s, v.begin() + s + k);
            assert(to_vector(r) == v);
            free_list(r);
        }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
