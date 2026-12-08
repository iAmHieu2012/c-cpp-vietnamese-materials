/**
 * @file 06_remove_nth_from_end.cpp
 * @brief Thuật toán 4.6 - Xóa nút thứ N tính từ cuối danh sách trong MỘT lượt.
 *
 * Đề bài    : Xóa nút thứ n đếm từ cuối (n = 1 là nút cuối cùng), trả về head mới.
 * Ý tưởng   : Hai con trỏ cách nhau n bước: cho fast đi trước n bước, rồi cả hai cùng đi tới khi fast
 *             chạm nút cuối -> slow đứng NGAY TRƯỚC nút cần xóa.
 *             Dummy node giải quyết trường hợp xóa chính head (n = độ dài danh sách).
 * Độ phức tạp: O(L) một lượt | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 06_remove_nth_from_end.cpp -o remove_nth_from_end
 */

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

ListNode *remove_nth_from_end(ListNode *head, int n) {
    ListNode dummy{0, head};
    ListNode *fast = &dummy, *slow = &dummy;
    for (int i = 0; i < n; ++i) fast = fast->next;
    while (fast->next) { fast = fast->next; slow = slow->next; }
    ListNode *victim = slow->next;
    slow->next = victim->next;
    delete victim;
    return dummy.next;
}

int main() {
    ListNode *h = remove_nth_from_end(build({1, 2, 3, 4, 5}), 2);
    std::cout << "Xoa nut thu 2 tu cuoi: ";
    for (int x : to_vector(h)) std::cout << x << ' ';
    std::cout << '\n';
    assert(to_vector(h) == std::vector<int>({1, 2, 3, 5}));
    free_list(h);

    for (int len = 1; len <= 8; ++len)
        for (int n = 1; n <= len; ++n) {
            std::vector<int> v(len);
            for (int i = 0; i < len; ++i) v[i] = i;
            ListNode *r = remove_nth_from_end(build(v), n);
            v.erase(v.begin() + (len - n));
            assert(to_vector(r) == v);
            free_list(r);
        }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
