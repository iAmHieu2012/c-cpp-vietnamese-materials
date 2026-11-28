/**
 * @file 04_sudoku_solver.cpp
 * @brief Bài 2.6: Bộ giải Sudoku 9x9 bằng thuật toán quay lui (Backtracking) kết hợp cắt tỉa ràng buộc hợp lệ, in bàn cờ dạng lưới 3x3 trước và sau khi giải.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 04_sudoku_solver.cpp -o 04_sudoku_solver
 */

#include <iostream>

// =============================================================================
// BỘ GIẢI SUDOKU 9x9 BẰNG QUAY LUI (BACKTRACKING) + CẮT TỈA HỢP LỆ
// =============================================================================

// Kiểm tra số 'num' có thể đặt hợp lệ vào ô (row, col) hay không
bool is_valid_sudoku(const int board[9][9], int row, int col, int num) {
    // Kiểm tra trùng trên cùng hàng và cùng cột
    for (int i = 0; i < 9; ++i) {
        if (board[row][i] == num || board[i][col] == num) {
            return false;
        }
    }

    // Kiểm tra trùng trong khối vuông nhỏ 3x3 chứa ô (row, col)
    int start_r = (row / 3) * 3;
    int start_c = (col / 3) * 3;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[start_r + i][start_c + j] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solve_sudoku(int board[9][9]) {
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (board[row][col] == 0) { // Tìm thấy ô trống cần điền
                for (int num = 1; num <= 9; ++num) {
                    if (is_valid_sudoku(board, row, col, num)) { // Cắt tỉa nhánh không hợp lệ
                        board[row][col] = num;      // 1. CHỌN (Choose)
                        if (solve_sudoku(board)) {  // 2. ĐI SÂU (Explore)
                            return true;            // Đã giải xong toàn bộ bàn cờ!
                        }
                        board[row][col] = 0;        // 3. QUAY LUI (Unchoose) - Ngõ cụt -> Xóa số vừa điền
                    }
                }
                return false; // Thử cả 1..9 đều thất bại -> Báo lùi về ô trước đó
            }
        }
    }
    return true; // Không còn ô trống nào -> Thành công!
}

// In bàn cờ Sudoku dạng lưới phân tách rõ 9 khối 3x3 (ô trống hiển thị bằng '.')
void print_sudoku(const int board[9][9]) {
    std::cout << "  +-------+-------+-------+\n";
    for (int i = 0; i < 9; ++i) {
        if (i % 3 == 0 && i != 0) {
            std::cout << "  +-------+-------+-------+\n";
        }
        std::cout << "  | ";
        for (int j = 0; j < 9; ++j) {
            if (j % 3 == 0 && j != 0) {
                std::cout << "| ";
            }
            if (board[i][j] == 0) {
                std::cout << ". ";
            } else {
                std::cout << board[i][j] << " ";
            }
        }
        std::cout << "|\n";
    }
    std::cout << "  +-------+-------+-------+\n";
}

int main() {
    std::cout << "=== BO GIAI SUDOKU 9x9 BANG QUAY LUI ===\n\n";
    int sudoku[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    std::cout << "[Ban co ban dau (dau '.' la o trong)]:\n";
    print_sudoku(sudoku);
    std::cout << "\n";

    if (solve_sudoku(sudoku)) {
        std::cout << "-> Da tim ra loi giai Sudoku:\n";
        print_sudoku(sudoku);
    } else {
        std::cout << "-> Bai toan Sudoku vo nghiem!\n";
    }

    return 0;
}
