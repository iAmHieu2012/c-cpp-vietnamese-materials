/**
 * @file 02_separate_chaining_hash_table.cpp
 * @brief Bài 4.5: Cài đặt bảng băm theo phương pháp dây chuyền (Separate Chaining) với Dynamic Rehashing khi hệ số tải vượt 0.75.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 02_separate_chaining_hash_table.cpp -o 02_separate_chaining_hash_table
 */

#include <iostream>
#include <string>

unsigned long long hashFnv1a(const std::string &str) {
    unsigned long long h = 14695981039346656037ULL;
    for (unsigned char c : str) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return h;
}

class ChainingHashTable {
    struct Node {
        std::string key;
        int value;
        Node *next;
        Node(std::string k, int v, Node *n = nullptr)
            : key(std::move(k)), value(v), next(n) {}
    };

    Node **buckets_;
    int bucketCount_;
    int size_ = 0;

    int getBucketIndex(const std::string &key, int mod) const {
        return static_cast<int>(hashFnv1a(key) % static_cast<unsigned long long>(mod));
    }

    void rehash(int newBucketCount) {
        std::cout << "  [Rehash] Load Factor vuot 0.75 -> Mo rong "
                  << bucketCount_ << " -> " << newBucketCount << " buckets!\n";
        Node **newBuckets = new Node *[newBucketCount]();
        for (int i = 0; i < bucketCount_; ++i) {
            Node *curr = buckets_[i];
            while (curr != nullptr) {
                Node *nextNode = curr->next;
                int newIdx = getBucketIndex(curr->key, newBucketCount);
                curr->next = newBuckets[newIdx];
                newBuckets[newIdx] = curr;
                curr = nextNode;
            }
        }
        delete[] buckets_;
        buckets_ = newBuckets;
        bucketCount_ = newBucketCount;
    }

public:
    explicit ChainingHashTable(int initBuckets = 4)
        : buckets_(new Node *[initBuckets]()), bucketCount_(initBuckets) {}

    ~ChainingHashTable() {
        for (int i = 0; i < bucketCount_; ++i) {
            Node *curr = buckets_[i];
            while (curr != nullptr) {
                Node *tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
        delete[] buckets_;
    }

    ChainingHashTable(const ChainingHashTable &) = delete;
    ChainingHashTable &operator=(const ChainingHashTable &) = delete;

    void put(const std::string &key, int value) {
        if (static_cast<double>(size_ + 1) / bucketCount_ > 0.75) {
            rehash(bucketCount_ * 2);
        }
        int idx = getBucketIndex(key, bucketCount_);
        for (Node *curr = buckets_[idx]; curr != nullptr; curr = curr->next) {
            if (curr->key == key) {
                curr->value = value;
                return;
            }
        }
        buckets_[idx] = new Node(key, value, buckets_[idx]);
        ++size_;
    }

    bool get(const std::string &key, int &outVal) const {
        int idx = getBucketIndex(key, bucketCount_);
        for (Node *curr = buckets_[idx]; curr != nullptr; curr = curr->next) {
            if (curr->key == key) {
                outVal = curr->value;
                return true;
            }
        }
        return false;
    }

    bool remove(const std::string &key) {
        int idx = getBucketIndex(key, bucketCount_);
        Node *prev = nullptr;
        Node *curr = buckets_[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) buckets_[idx] = curr->next;
                else prev->next = curr->next;
                delete curr;
                --size_;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void printDebug() const {
        std::cout << "  [ChainingHashTable: size=" << size_
                  << ", buckets=" << bucketCount_
                  << ", load_factor=" << (static_cast<double>(size_) / bucketCount_)
                  << "]\n";
        for (int i = 0; i < bucketCount_; ++i) {
            std::cout << "    Bucket[" << i << "]: ";
            for (Node *c = buckets_[i]; c != nullptr; c = c->next) {
                std::cout << "{" << c->key << ": " << c->value << "} -> ";
            }
            std::cout << "nullptr\n";
        }
    }
};

int main() {
    std::cout << "=== SEPARATE CHAINING HASH TABLE + DYNAMIC REHASHING ===\n\n";

    ChainingHashTable ht(4);
    ht.put("An", 85);
    ht.put("Binh", 92);
    ht.put("Chau", 78);
    std::cout << "--- Truoc khi Rehash (3/4 = 0.75) ---\n";
    ht.printDebug();

    std::cout << "\n--- Them 'Dung' & 'Hieu' -> Kich hoat Dynamic Rehash ---\n";
    ht.put("Dung", 95);
    ht.put("Hieu", 99);
    ht.printDebug();

    int score = 0;
    if (ht.get("Binh", score)) {
        std::cout << "\n  Tra cuu 'Binh' -> " << score << "\n";
    }
    ht.remove("Chau");
    std::cout << "  Sau khi xoa 'Chau', tra cuu 'Chau': "
              << (ht.get("Chau", score) ? "Tim thay" : "Khong ton tai") << "\n";

    return 0;
}
