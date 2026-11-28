/**
 * @file 03_n_queens.cpp
 * @brief Bài 2.6: Giải bài toán N-Queens tối ưu kiểm tra cột và hai đường chéo trong O(1), in bàn cờ nghiệm mẫu và tổng số nghiệm cho N = 4 và N = 8.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 03_n_queens.cpp -o 03_n_queens
 */

#include <algorithm>
#include <iostream>

// =============================================================================
// BÀI TOÁN N-QUEENS (N QUÂN HẬU) VỚI KIỂM TRA XUNG ĐỘT O(1)
// =============================================================================
const int MAX_Q = 20;
int queen_col[MAX_Q];       // queen_col[row] = cột đặt quân hậu ở hàng row
bool col_used[MAX_Q];       // Cột đã có quân hậu
bool diag1_used[2 * MAX_Q]; // Đường chéo chính (row - col + n) đã có quân hậu
bool diag2_used[2 * MAX_Q]; // Đường chéo phụ (row + col) đã có quân hậu
int n_queens_solutions = 0;

void print_board(int n) {
    std::cout << "  [Nghiem mau dau tien cho " << n << "-Queens]:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "    ";
        for (int j = 0; j < n; ++j) {
            std::cout << (queen_col[i] == j ? "Q " : ". ");
        }
        std::cout << "\n";
    }
}

void solve_n_queens(int row, int n) {
    if (row == n) {
        ++n_queens_solutions;
        if (n_queens_solutions == 1) { // In ra nghiệm đầu tiên làm mẫu
            print_board(n);
        }
        return;
    }

    for (int col = 0; col < n; ++col) {
        int d1 = row - col + n; // Cộng thêm n để chỉ số luôn dương
        int d2 = row + col;

        if (!col_used[col] && !diag1_used[d1] && !diag2_used[d2]) {
            // 1. CHỌN (Choose)
            queen_col[row] = col;
            col_used[col] = diag1_used[d1] = diag2_used[d2] = true;

            // 2. ĐI SÂU (Explore) sang hàng tiếp theo
            solve_n_queens(row + 1, n);

            // 3. QUAY LUI (Unchoose) - Gỡ quân hậu khỏi bàn cờ
            col_used[col] = diag1_used[d1] = diag2_used[d2] = false;
        }
    }
}

void run_n_queens(int n) {
    std::fill(queen_col, queen_col + MAX_Q, -1);
    std::fill(col_used, col_used + MAX_Q, false);
    std::fill(diag1_used, diag1_used + 2 * MAX_Q, false);
    std::fill(diag2_used, diag2_used + 2 * MAX_Q, false);
    n_queens_solutions = 0;

    std::cout << "=== BAI TOAN " << n << "-QUEENS ===\n";
    solve_n_queens(0, n);
    std::cout << "-> Tong so cach dat " << n << " quan hau khong an nhau: "
              << n_queens_solutions << " cach!\n";
}

int main() {
    run_n_queens(4);
    std::cout << "\n";
    run_n_queens(8);

    return 0;
}
