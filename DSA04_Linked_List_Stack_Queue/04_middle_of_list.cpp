/**
 * @file 04_middle_of_list.cpp
 * @brief Thuật toán 4.4 - Tìm nút giữa danh sách liên kết trong MỘT lượt (Fast & Slow Pointers).
 *
 * Đề bài    : Trả về nút giữa. Nếu có hai nút giữa (N chẵn): bản A trả về nút giữa THỨ HAI,
 *             bản B trả về nút giữa THỨ NHẤT (cần cho Merge Sort danh sách để chia đôi cân bằng).
 * Ý tưởng   : fast đi gấp đôi slow; khi fast tới cuối thì slow ở giữa.
 *             Điều kiện dừng khác nhau một chút quyết định lấy nút giữa thứ nhất hay thứ hai.
 * Độ phức tạp: O(N) một lượt | O(1) bộ nhớ (cách đếm độ dài rồi đi lại cần hai lượt)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 04_middle_of_list.cpp -o middle_of_list
 */

#include <cassert>
#include <iostream>
#include <vector>

struct ListNode {
    int val;
    ListNode *next;
};

ListNode *middle_second(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

ListNode *middle_first(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

int main() {
    for (int n = 1; n <= 12; ++n) {
        std::vector<ListNode> nodes(n);
        for (int i = 0; i < n; ++i) nodes[i] = {i + 1, i + 1 < n ? &nodes[i + 1] : nullptr};
        assert(middle_second(&nodes[0])->val == n / 2 + 1);
        assert(middle_first(&nodes[0])->val == (n + 1) / 2);
    }
    std::vector<ListNode> demo(6);
    for (int i = 0; i < 6; ++i) demo[i] = {i + 1, i + 1 < 6 ? &demo[i + 1] : nullptr};
    std::cout << "1->2->3->4->5->6: giua thu nhat = " << middle_first(&demo[0])->val
              << ", giua thu hai = " << middle_second(&demo[0])->val << '\n';
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
