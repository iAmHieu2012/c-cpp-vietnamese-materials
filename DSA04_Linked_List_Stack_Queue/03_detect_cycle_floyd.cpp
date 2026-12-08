/**
 * @file 03_detect_cycle_floyd.cpp
 * @brief Thuật toán 4.3 - Phát hiện chu trình trong danh sách liên kết (Floyd: Rùa và Thỏ), tìm nút bắt đầu chu trình.
 *
 * Đề bài    : (a) Danh sách có chu trình không? (b) Nếu có, chu trình bắt đầu ở nút nào và dài bao nhiêu?
 * Ý tưởng   : slow đi 1 bước, fast đi 2 bước. Có chu trình thì fast sẽ đuổi kịp slow bên trong chu trình
 *             (khoảng cách giảm 1 mỗi bước). Không có thì fast chạm nullptr.
 *             Tìm điểm vào: đưa một con trỏ về head, cả hai cùng đi 1 bước -> gặp nhau tại điểm vào.
 *             Chứng minh: gọi a = quãng từ head tới điểm vào, b = từ điểm vào tới điểm gặp, L = độ dài chu trình.
 *             Lúc gặp: 2(a + b) = a + b + kL  =>  a = kL - b, tức là đi a bước từ điểm gặp sẽ về điểm vào.
 * Độ phức tạp: O(N) thời gian | O(1) bộ nhớ (cách dùng hash set tốn O(N))
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_detect_cycle_floyd.cpp -o detect_cycle
 */

#include <cassert>
#include <iostream>
#include <vector>

struct ListNode {
    int val;
    ListNode *next;
};

ListNode *detect_cycle_start(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            while (slow != fast) { slow = slow->next; fast = fast->next; }
            return slow;
        }
    }
    return nullptr;
}

int cycle_length(ListNode *start) {
    int len = 1;
    for (ListNode *p = start->next; p != start; p = p->next) ++len;
    return len;
}

int main() {
    // Dùng vector làm "bể nút" để tự giải phóng, tránh phải phá chu trình khi delete
    for (int n = 1; n <= 10; ++n) {
        for (int pos = -1; pos < n; ++pos) { // pos = -1: không có chu trình
            std::vector<ListNode> nodes(n);
            for (int i = 0; i < n; ++i) nodes[i] = {i, i + 1 < n ? &nodes[i + 1] : nullptr};
            if (pos >= 0) nodes[n - 1].next = &nodes[pos];
            ListNode *start = detect_cycle_start(&nodes[0]);
            if (pos < 0) {
                assert(start == nullptr);
            } else {
                assert(start == &nodes[pos] && cycle_length(start) == n - pos);
            }
        }
    }
    std::vector<ListNode> demo(6);
    for (int i = 0; i < 6; ++i) demo[i] = {i, i + 1 < 6 ? &demo[i + 1] : nullptr};
    demo[5].next = &demo[2];
    ListNode *s = detect_cycle_start(&demo[0]);
    std::cout << "Chu trinh bat dau tai nut " << s->val << ", do dai " << cycle_length(s) << '\n';
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
