/**
 * @file 03_backtracking.cpp
 * @brief Bài 4.7: Thuật toán quay lui (Backtracking) với bài toán sinh tập con (Subsets) và xếp hậu N-Queens tối ưu cắt tỉa.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 03_backtracking.cpp -o 03_backtracking
 */

#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// 1. SINH TẤT CẢ TẬP CON (SUBSETS - O(N * 2^N))
// ============================================================================
void generateSubsets(int idx, const std::vector<int> &nums,
                     std::vector<int> &curr, std::vector<std::vector<int>> &res) {
    res.push_back(curr);
    for (int i = idx; i < static_cast<int>(nums.size()); ++i) {
        curr.push_back(nums[i]);                 // Choose
        generateSubsets(i + 1, nums, curr, res); // Explore
        curr.pop_back();                         // Unchoose (Backtrack)
    }
}

// ============================================================================
// 2. BÀI TOÁN N-QUEENS (Tối ưu kiểm tra O(1) bằng 3 mảng đánh dấu cột & đường chéo)
// ============================================================================
void solveNQueensRec(int row, int n, std::vector<std::string> &board,
                     std::vector<bool> &colUsed,
                     std::vector<bool> &diag1Used, // row - col + (n - 1)
                     std::vector<bool> &diag2Used, // row + col
                     int &solutionCount) {
    if (row == n) {
        ++solutionCount;
        if (solutionCount == 1) {
            std::cout << "  Nghiem mau dau tien cho " << n << "-Queens:\n";
            for (const auto &line : board) std::cout << "    " << line << "\n";
        }
        return;
    }

    for (int col = 0; col < n; ++col) {
        int d1 = row - col + (n - 1);
        int d2 = row + col;
        if (colUsed[col] || diag1Used[d1] || diag2Used[d2]) continue;

        board[row][col] = 'Q';
        colUsed[col] = diag1Used[d1] = diag2Used[d2] = true;

        solveNQueensRec(row + 1, n, board, colUsed, diag1Used, diag2Used, solutionCount);

        board[row][col] = '.';
        colUsed[col] = diag1Used[d1] = diag2Used[d2] = false;
    }
}

int main() {
    std::cout << "=== 1. SINH TAP CON (SUBSETS - BACKTRACKING) ===\n";
    std::vector<int> nums = {1, 2, 3};
    std::vector<int> curr;
    std::vector<std::vector<int>> subsets;
    generateSubsets(0, nums, curr, subsets);

    std::cout << "  Tong so tap con: " << subsets.size() << " -> ";
    for (const auto &s : subsets) {
        std::cout << "{";
        for (size_t i = 0; i < s.size(); ++i) {
            std::cout << s[i] << (i + 1 < s.size() ? "," : "");
        }
        std::cout << "} ";
    }
    std::cout << "\n\n";

    std::cout << "=== 2. BAI TOAN N-QUEENS (N = 8) ===\n";
    int n = 8, count = 0;
    std::vector<std::string> board(n, std::string(n, '.'));
    std::vector<bool> colUsed(n, false), diag1(2 * n, false), diag2(2 * n, false);
    solveNQueensRec(0, n, board, colUsed, diag1, diag2, count);
    std::cout << "  -> Tong so cach xep hop le voi N = 8: " << count << "\n";

    return 0;
}
