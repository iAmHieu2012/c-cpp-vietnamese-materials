/**
 * @file 14_skip_list.cpp
 * @brief Thuật toán 7.14 - Skip List: "danh sách liên kết nhiều tầng" với tìm/thêm/xóa O(log N) kỳ vọng.
 *
 * Đề bài    : Cấu trúc tập hợp có thứ tự, thay thế cây cân bằng nhưng code đơn giản hơn nhiều.
 * Ý tưởng   : Tầng 0 là danh sách liên kết đã sắp xếp chứa mọi phần tử. Mỗi phần tử được "thăng" lên tầng
 *             tiếp theo với xác suất 1/2 (tung đồng xu). Tầng càng cao càng thưa -> giống các làn cao tốc.
 *             Tìm x: từ tầng cao nhất, đi sang phải khi phần tử kế tiếp < x, không được thì xuống một tầng.
 *             Thêm/xóa: ghi lại nút cuối cùng trước x ở mỗi tầng (update[]) rồi nối/tháo con trỏ.
 *             Không cần xoay cây; tính cân bằng đến từ xác suất.
 * Độ phức tạp: Kỳ vọng O(log N) mỗi thao tác | bộ nhớ kỳ vọng O(N) (trung bình 2 con trỏ mỗi phần tử)
 * Ứng dụng  : Redis Sorted Set (ZSET), MemTable của LevelDB/RocksDB.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 14_skip_list.cpp -o skip_list
 */

#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>
#include <vector>

class SkipList {
    static constexpr int MAX_LEVEL = 20; // Đủ cho ~10^6 phần tử
    struct Node {
        int key;
        std::vector<Node *> next;
        Node(int k, int level) : key(k), next(level, nullptr) {}
    };

public:
    SkipList() : head_(new Node(INT_MIN, MAX_LEVEL)) {}
    ~SkipList() {
        Node *n = head_;
        while (n) { Node *nx = n->next[0]; delete n; n = nx; }
    }
    SkipList(const SkipList &) = delete;
    SkipList &operator=(const SkipList &) = delete;

    bool contains(int key) const {
        Node *n = head_;
        for (int lv = level_ - 1; lv >= 0; --lv)
            while (n->next[lv] && n->next[lv]->key < key) n = n->next[lv];
        n = n->next[0];
        return n && n->key == key;
    }
    bool insert(int key) {
        std::vector<Node *> update(MAX_LEVEL, head_);
        Node *n = head_;
        for (int lv = level_ - 1; lv >= 0; --lv) {
            while (n->next[lv] && n->next[lv]->key < key) n = n->next[lv];
            update[lv] = n;
        }
        if (n->next[0] && n->next[0]->key == key) return false;
        int lvl = random_level();
        if (lvl > level_) level_ = lvl; // update[] các tầng mới đã là head_
        Node *node = new Node(key, lvl);
        for (int i = 0; i < lvl; ++i) {
            node->next[i] = update[i]->next[i];
            update[i]->next[i] = node;
        }
        return true;
    }
    bool erase(int key) {
        std::vector<Node *> update(MAX_LEVEL, head_);
        Node *n = head_;
        for (int lv = level_ - 1; lv >= 0; --lv) {
            while (n->next[lv] && n->next[lv]->key < key) n = n->next[lv];
            update[lv] = n;
        }
        n = n->next[0];
        if (!n || n->key != key) return false;
        for (int i = 0; i < static_cast<int>(n->next.size()); ++i) update[i]->next[i] = n->next[i];
        delete n;
        while (level_ > 1 && !head_->next[level_ - 1]) --level_;
        return true;
    }
    std::vector<int> keys() const {
        std::vector<int> v;
        for (Node *n = head_->next[0]; n; n = n->next[0]) v.push_back(n->key);
        return v;
    }
    int levels() const { return level_; }

private:
    int random_level() {
        int lvl = 1;
        while (lvl < MAX_LEVEL && (rng_() & 1)) ++lvl;
        return lvl;
    }
    Node *head_;
    int level_ = 1;
    std::mt19937 rng_{2024};
};

int main() {
    SkipList s;
    for (int k : {30, 10, 50, 20, 40}) s.insert(k);
    std::cout << "Skip List: ";
    for (int k : s.keys()) std::cout << k << ' ';
    std::cout << "| co 20? " << s.contains(20) << '\n';
    assert(s.keys() == std::vector<int>({10, 20, 30, 40, 50}) && s.erase(20) && !s.contains(20));

    SkipList big;
    std::set<int> ref;
    std::mt19937 rng(184);
    for (int op = 0; op < 50000; ++op) {
        int k = static_cast<int>(rng() % 5000);
        switch (rng() % 3) {
            case 0: assert(big.insert(k) == ref.insert(k).second); break;
            case 1: assert(big.erase(k) == (ref.erase(k) == 1)); break;
            default: assert(big.contains(k) == (ref.count(k) == 1));
        }
    }
    assert(big.keys() == std::vector<int>(ref.begin(), ref.end()));
    std::cout << ref.size() << " phan tu, so tang = " << big.levels() << " (~log2 N)\n";
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
