/**
 * @file 10_task_scheduler.cpp
 * @brief Thuật toán 10.10 - Lập lịch CPU có thời gian hồi (Task Scheduler): công thức tham lam theo tác vụ nhiều nhất.
 *
 * Đề bài    : Các tác vụ A..Z, mỗi tác vụ chạy 1 đơn vị thời gian; hai lần chạy CÙNG loại phải cách nhau ít nhất n đơn vị
 *             (có thể chèn "idle"). Tổng thời gian ít nhất?
 * Ý tưởng   : Loại xuất hiện nhiều nhất (max_f lần) quyết định khung: (max_f - 1) "khối", mỗi khối dài n + 1,
 *             cộng khối cuối chứa các loại cùng tần suất max_f (đếm là cnt_max).
 *             Đáp án = max(số tác vụ, (max_f - 1) * (n + 1) + cnt_max).
 *             Nếu có đủ nhiều loại khác nhau thì không cần idle -> đáp án là tổng số tác vụ.
 *             Kiểm chứng bằng mô phỏng tham lam: mỗi thời điểm chạy loại CÒN NHIỀU NHẤT đã hết thời gian hồi.
 * Độ phức tạp: O(N)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 10_task_scheduler.cpp -o task_scheduler
 */

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <string>

int least_interval(const std::string &tasks, int n) {
    std::array<int, 26> f{};
    for (char c : tasks) ++f[c - 'A'];
    int max_f = *std::max_element(f.begin(), f.end());
    int cnt_max = static_cast<int>(std::count(f.begin(), f.end(), max_f));
    return std::max(static_cast<int>(tasks.size()), (max_f - 1) * (n + 1) + cnt_max);
}

static int simulate(const std::string &tasks, int n) {
    std::array<int, 26> f{}, ready{};
    for (char c : tasks) ++f[c - 'A'];
    int left = static_cast<int>(tasks.size()), time = 0;
    while (left > 0) {
        int pick = -1;
        for (int k = 0; k < 26; ++k)
            if (f[k] > 0 && ready[k] <= time && (pick == -1 || f[k] > f[pick])) pick = k;
        if (pick >= 0) { --f[pick]; --left; ready[pick] = time + n + 1; }
        ++time;
    }
    return time;
}

int main() {
    std::cout << "AAABBB, n = 2: " << least_interval("AAABBB", 2) << " don vi (A B idle A B idle A B)\n";
    assert(least_interval("AAABBB", 2) == 8 && least_interval("AAABBB", 0) == 6);
    assert(least_interval("AAAAAABCDEFG", 2) == 16);

    std::mt19937 rng(410);
    for (int t = 0; t < 1000; ++t) {
        std::string s(1 + rng() % 15, 'A');
        for (char &c : s) c = static_cast<char>('A' + rng() % 4);
        int n = static_cast<int>(rng() % 4);
        assert(least_interval(s, n) == simulate(s, n));
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
