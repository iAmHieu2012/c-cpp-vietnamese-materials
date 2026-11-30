/**
 * @file 01_hash_functions.cpp
 * @brief Bài 4.5: So sánh các hàm băm kinh điển (Simple Sum, djb2, FNV-1a 64-bit, Polynomial Rolling Hash) và đo tỷ lệ đụng độ.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 01_hash_functions.cpp -o 01_hash_functions
 */

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// 1. Hàm băm ngây thơ (cộng mã ASCII) -> XẤU: Mọi đảo chữ (anagram) đều đụng độ 100%!
unsigned long long hashSimpleSum(const std::string &str) {
    unsigned long long h = 0;
    for (unsigned char c : str) h += c;
    return h;
}

// 2. djb2 (Dan Bernstein): h = h * 33 + c (Nhanh, phân bố tốt cho chuỗi ASCII)
unsigned long long hashDjb2(const std::string &str) {
    unsigned long long h = 5381;
    for (unsigned char c : str) {
        h = ((h << 5) + h) + c;
    }
    return h;
}

// 3. FNV-1a 64-bit: Chuẩn công nghiệp với hiệu ứng tuyết lở (Avalanche Effect) mạnh
unsigned long long hashFnv1a(const std::string &str) {
    unsigned long long h = 14695981039346656037ULL;
    for (unsigned char c : str) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return h;
}

// 4. Polynomial Rolling Hash: Dùng cho so khớp chuỗi Rabin-Karp (Hash chuỗi con trong O(1))
unsigned long long hashPolynomial(const std::string &str,
                                  unsigned long long base = 31,
                                  unsigned long long mod = 1000000007ULL) {
    unsigned long long h = 0;
    for (unsigned char c : str) {
        h = (h * base + (c - 'a' + 1)) % mod;
    }
    return h;
}

void measureCollisions(const std::string &name,
                       unsigned long long (*hashFn)(const std::string &),
                       const std::vector<std::string> &keys,
                       int bucketCount) {
    std::vector<int> counts(bucketCount, 0);
    int collisions = 0;
    for (const auto &k : keys) {
        int idx = static_cast<int>(hashFn(k) % static_cast<unsigned long long>(bucketCount));
        if (counts[idx] > 0) ++collisions;
        ++counts[idx];
    }
    std::cout << "  - " << std::left << std::setw(18) << name
              << ": " << collisions << " lan dung do (tren " << keys.size()
              << " khoa / " << bucketCount << " buckets)\n";
}

int main() {
    std::cout << "=== 1. SO SANH MA BAM & HIEU UNG TUYET LO (AVALANCHE EFFECT) ===\n";
    std::vector<std::string> samples = {"abc", "bca", "cab", "alg1", "alg2", "cpp17"};

    std::cout << "  " << std::left << std::setw(8) << "Key"
              << std::setw(12) << "SimpleSum"
              << std::setw(16) << "djb2"
              << std::setw(22) << "FNV-1a (64-bit)"
              << "PolyHash\n";
    std::cout << "  " << std::string(70, '-') << "\n";

    for (const auto &s : samples) {
        std::cout << "  " << std::left << std::setw(8) << s
                  << std::setw(12) << hashSimpleSum(s)
                  << std::setw(16) << hashDjb2(s)
                  << std::setw(22) << hashFnv1a(s)
                  << hashPolynomial(s) << "\n";
    }

    std::cout << "\n=== 2. DO TY LE DUNG DO (COLLISION BENCHMARK TREN 16 BUCKETS) ===\n";
    std::vector<std::string> testKeys = {
        "abc", "acb", "bac", "bca", "cab", "cba",
        "eat", "tea", "ate", "tan", "nat", "bat"
    };
    measureCollisions("SimpleSum (Xau)", hashSimpleSum, testKeys, 16);
    measureCollisions("djb2", hashDjb2, testKeys, 16);
    measureCollisions("FNV-1a 64-bit", hashFnv1a, testKeys, 16);

    return 0;
}
