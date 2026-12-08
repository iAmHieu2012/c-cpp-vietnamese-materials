/**
 * @file 12_lru_cache.cpp
 * @brief Thuật toán 4.12 - LRU Cache (Least Recently Used) với get/put O(1): Hash Map + Danh sách liên kết đôi.
 *
 * Đề bài    : Bộ nhớ đệm sức chứa C. get(key) trả về giá trị (hoặc -1); put(key, value) thêm/cập nhật.
 *             Khi đầy, loại bỏ phần tử LÂU NHẤT CHƯA ĐƯỢC DÙNG. Cả hai thao tác phải O(1).
 * Ý tưởng   : - Danh sách liên kết đôi giữ thứ tự sử dụng: đầu = mới dùng nhất, cuối = cũ nhất.
 *               Di chuyển một nút lên đầu hay xóa nút cuối đều O(1).
 *             - Hash map key -> iterator tới nút trong danh sách để tìm nút O(1).
 *             std::list::splice chuyển nút lên đầu mà không cấp phát lại và iterator vẫn hợp lệ.
 * Độ phức tạp: get/put O(1) trung bình | O(C) bộ nhớ
 * Ứng dụng  : Cache trang trong hệ điều hành, cache truy vấn database, cache của trình duyệt.
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 12_lru_cache.cpp -o lru_cache
 */

#include <cassert>
#include <iostream>
#include <list>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

class LRUCache {
public:
    explicit LRUCache(size_t capacity) : capacity_(capacity) {}

    int get(int key) {
        auto it = map_.find(key);
        if (it == map_.end()) return -1;
        order_.splice(order_.begin(), order_, it->second); // Đánh dấu vừa dùng
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second->second = value;
            order_.splice(order_.begin(), order_, it->second);
            return;
        }
        if (order_.size() == capacity_) { // Loại phần tử cũ nhất ở cuối
            map_.erase(order_.back().first);
            order_.pop_back();
        }
        order_.emplace_front(key, value);
        map_[key] = order_.begin();
    }

private:
    size_t capacity_;
    std::list<std::pair<int, int>> order_; // (key, value), đầu = mới nhất
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> map_;
};

// Cài đặt ngây thơ O(C) để đối chiếu
class NaiveLRU {
public:
    explicit NaiveLRU(size_t c) : cap_(c) {}
    int get(int key) {
        for (size_t i = 0; i < v_.size(); ++i)
            if (v_[i].first == key) { auto p = v_[i]; v_.erase(v_.begin() + i); v_.push_back(p); return p.second; }
        return -1;
    }
    void put(int key, int value) {
        if (get(key) != -1) { v_.back().second = value; return; }
        if (v_.size() == cap_) v_.erase(v_.begin());
        v_.emplace_back(key, value);
    }

private:
    size_t cap_;
    std::vector<std::pair<int, int>> v_; // cuối = mới nhất
};

int main() {
    LRUCache cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    assert(cache.get(1) == 1); // Thứ tự dùng: 1 mới hơn 2
    cache.put(3, 3);           // Loại 2
    assert(cache.get(2) == -1);
    cache.put(4, 4);           // Loại 1
    assert(cache.get(1) == -1 && cache.get(3) == 3 && cache.get(4) == 4);
    std::cout << "Kich ban mau LeetCode 146: dung\n";

    std::mt19937 rng(82);
    for (int t = 0; t < 50; ++t) {
        size_t cap = 1 + rng() % 5;
        LRUCache a(cap);
        NaiveLRU b(cap);
        for (int op = 0; op < 500; ++op) {
            int key = static_cast<int>(rng() % 8), val = static_cast<int>(rng() % 100);
            if (rng() % 2) { a.put(key, val); b.put(key, val); }
            else assert(a.get(key) == b.get(key));
        }
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
