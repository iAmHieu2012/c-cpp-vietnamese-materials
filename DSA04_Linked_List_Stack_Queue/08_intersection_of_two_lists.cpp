/**
 * @file 08_intersection_of_two_lists.cpp
 * @brief Thuật toán 4.8 - Tìm nút giao nhau của hai danh sách liên kết (hình chữ Y).
 *
 * Đề bài    : Hai danh sách có thể nhập vào nhau từ một nút nào đó (dùng chung phần đuôi). Tìm nút đó.
 *             Giao nhau nghĩa là cùng ĐỊA CHỈ nút, không phải cùng giá trị.
 * Ý tưởng   : Con trỏ pa đi hết A thì chuyển sang đầu B; pb đi hết B thì chuyển sang đầu A.
 *             Cả hai đều đi đúng a + b + c bước (a, b: phần riêng; c: phần chung) nên gặp nhau tại
 *             nút giao, hoặc cùng là nullptr nếu không giao. Không cần tính độ dài.
 * Độ phức tạp: O(M + N) | O(1) bộ nhớ
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 08_intersection_of_two_lists.cpp -o intersection_of_two_lists
 */

#include <cassert>
#include <iostream>
#include <vector>

struct ListNode {
    int val;
    ListNode *next;
};

ListNode *get_intersection(ListNode *a, ListNode *b) {
    ListNode *pa = a, *pb = b;
    while (pa != pb) {
        pa = pa ? pa->next : b;
        pb = pb ? pb->next : a;
    }
    return pa;
}

int main() {
    // Bể nút: [0, la) là phần riêng của A, [la, la+lb) riêng của B, phần còn lại là đuôi chung
    for (int la = 0; la <= 5; ++la)
        for (int lb = 0; lb <= 5; ++lb)
            for (int lc = 0; lc <= 4; ++lc) {
                std::vector<ListNode> pool(la + lb + lc);
                auto link = [&](int from, int to, ListNode *after) { // nối pool[from..to) rồi trỏ tới after
                    for (int i = from; i < to; ++i) pool[i] = {i, i + 1 < to ? &pool[i + 1] : after};
                    return from < to ? &pool[from] : after;
                };
                ListNode *common = link(la + lb, la + lb + lc, nullptr);
                ListNode *a = link(0, la, common), *b = link(la, la + lb, common);
                assert(get_intersection(a, b) == common);
            }
    std::vector<ListNode> p(5);
    p[4] = {8, nullptr};
    p[0] = {4, &p[1]}; p[1] = {1, &p[4]};  // A: 4 -> 1 -> 8
    p[2] = {5, &p[3]}; p[3] = {6, &p[4]};  // B: 5 -> 6 -> 8
    std::cout << "Hai danh sach giao nhau tai nut co gia tri " << get_intersection(&p[0], &p[2])->val << '\n';
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
