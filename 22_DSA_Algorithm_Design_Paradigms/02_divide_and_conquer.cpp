/**
 * @file 02_divide_and_conquer.cpp
 * @brief Bài 4.7: Kỹ thuật chia để trị (Divide & Conquer) với lũy thừa nhị phân, tổng đoạn con lớn nhất và tìm phần tử đa số.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 02_divide_and_conquer.cpp -o 02_divide_and_conquer
 */

#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

// ============================================================================
// 1. LŨY THỪA NHỊ PHÂN (BINARY EXPONENTIATION) - Tính (a^n) % mod trong O(log N)
// ============================================================================
long long binaryPowMod(long long base, long long exp, long long mod) {
    if (exp == 0) return 1 % mod;
    long long half = binaryPowMod(base, exp / 2, mod);
    long long res = (half * half) % mod;
    if (exp % 2 == 1) {
        res = (res * (base % mod)) % mod;
    }
    return res;
}

// ============================================================================
// 2. MAXIMUM SUBARRAY SUM BẰNG CHIA ĐỂ TRỊ - O(N log N)
// (Chia mảng làm 2 nửa: Max nằm ở nửa trái, nửa phải, hoặc vắt ngang qua mid)
// ============================================================================
int maxCrossingSum(const std::vector<int> &a, int left, int mid, int right) {
    int sum = 0;
    int leftMax = INT_MIN;
    for (int i = mid; i >= left; --i) {
        sum += a[i];
        leftMax = std::max(leftMax, sum);
    }

    sum = 0;
    int rightMax = INT_MIN;
    for (int i = mid + 1; i <= right; ++i) {
        sum += a[i];
        rightMax = std::max(rightMax, sum);
    }
    return leftMax + rightMax;
}

int maxSubarrayDivideAndConquer(const std::vector<int> &a, int left, int right) {
    if (left == right) return a[left];
    int mid = left + (right - left) / 2;

    int bestLeft = maxSubarrayDivideAndConquer(a, left, mid);
    int bestRight = maxSubarrayDivideAndConquer(a, mid + 1, right);
    int bestCross = maxCrossingSum(a, left, mid, right);

    return std::max({bestLeft, bestRight, bestCross});
}

// ============================================================================
// 3. TÌM PHẦN TỬ ĐA SỐ (MAJORITY ELEMENT) BẰNG CHIA ĐỂ TRỊ - O(N log N)
// ============================================================================
int countInRange(const std::vector<int> &a, int target, int left, int right) {
    int cnt = 0;
    for (int i = left; i <= right; ++i) {
        if (a[i] == target) ++cnt;
    }
    return cnt;
}

int majorityElementRec(const std::vector<int> &a, int left, int right) {
    if (left == right) return a[left];
    int mid = left + (right - left) / 2;
    int leftMaj = majorityElementRec(a, left, mid);
    int rightMaj = majorityElementRec(a, mid + 1, right);
    if (leftMaj == rightMaj) return leftMaj;

    int leftCnt = countInRange(a, leftMaj, left, right);
    int rightCnt = countInRange(a, rightMaj, left, right);
    return (leftCnt > rightCnt) ? leftMaj : rightMaj;
}

int main() {
    std::cout << "=== 1. LUY THUA NHI PHAN (BINARY EXPONENTIATION - O(log N)) ===\n";
    long long mod = 1000000007LL;
    std::cout << "  2^50 mod (10^9 + 7) = " << binaryPowMod(2, 50, mod) << "\n";
    std::cout << "  3^1000000 mod (10^9 + 7) = " << binaryPowMod(3, 1000000, mod) << "\n\n";

    std::cout << "=== 2. MAXIMUM SUBARRAY SUM (DIVIDE & CONQUER - O(N log N)) ===\n";
    std::vector<int> arr = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    std::cout << "  Mang: {-2, 1, -3, 4, -1, 2, 1, -5, 4}\n";
    std::cout << "  -> Tong doan con lon nhat = "
              << maxSubarrayDivideAndConquer(arr, 0, static_cast<int>(arr.size()) - 1)
              << " ({4, -1, 2, 1})\n\n";

    std::cout << "=== 3. MAJORITY ELEMENT (DIVIDE & CONQUER) ===\n";
    std::vector<int> votes = {2, 2, 1, 1, 1, 2, 2};
    std::cout << "  Phan tu xuat hien > N/2 lan = "
              << majorityElementRec(votes, 0, static_cast<int>(votes.size()) - 1) << "\n";

    return 0;
}
