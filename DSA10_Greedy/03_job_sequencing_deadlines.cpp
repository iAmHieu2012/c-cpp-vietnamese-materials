/**
 * @file 03_job_sequencing_deadlines.cpp
 * @brief Thuật toán 10.3 - Xếp lịch công việc có hạn chót (Job Sequencing with Deadlines) bằng tham lam + DSU.
 *
 * Đề bài    : Mỗi việc mất đúng 1 đơn vị thời gian, có hạn chót d và lợi nhuận p (chỉ nhận nếu xong trước hạn).
 *             Chọn việc để tổng lợi nhuận lớn nhất.
 * Ý tưởng   : Xét việc theo lợi nhuận GIẢM dần; đặt mỗi việc vào khe thời gian TRỐNG MUỘN NHẤT <= hạn chót của nó
 *             (để chừa khe sớm cho việc có hạn chót sớm). Không còn khe thì bỏ.
 *             Tìm "khe trống muộn nhất <= d" bằng DSU: parent[t] trỏ tới khe trống gần nhất bên trái; dùng khe t
 *             thì nối t vào t - 1. Khe 0 nghĩa là hết chỗ.
 * Độ phức tạp: O(N log N) (O(N * maxD) nếu tìm khe bằng vòng lặp)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 03_job_sequencing_deadlines.cpp -o job_sequencing
 */

#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

struct Job {
    int deadline, profit;
};

long long job_sequencing(std::vector<Job> jobs) {
    std::sort(jobs.begin(), jobs.end(), [](const Job &a, const Job &b) { return a.profit > b.profit; });
    int max_d = 0;
    for (auto &j : jobs) max_d = std::max(max_d, j.deadline);
    std::vector<int> parent(max_d + 1);
    std::iota(parent.begin(), parent.end(), 0);
    auto find = [&](int x) { while (parent[x] != x) x = parent[x] = parent[parent[x]]; return x; };
    long long total = 0;
    for (auto &j : jobs) {
        int slot = find(std::min(j.deadline, max_d));
        if (slot == 0) continue; // Không còn khe nào <= hạn chót
        total += j.profit;
        parent[slot] = slot - 1;
    }
    return total;
}

int main() {
    std::vector<Job> jobs = {{2, 100}, {1, 19}, {2, 27}, {1, 25}, {3, 15}};
    std::cout << "Loi nhuan lon nhat = " << job_sequencing(jobs) << '\n';
    assert(job_sequencing(jobs) == 142); // 27 (t=1), 100 (t=2), 15 (t=3)

    std::mt19937 rng(403);
    for (int t = 0; t < 300; ++t) {
        int n = static_cast<int>(rng() % 10);
        std::vector<Job> v(n);
        for (auto &j : v) { j.deadline = 1 + static_cast<int>(rng() % 5); j.profit = static_cast<int>(rng() % 50); }
        long long best = 0; // Vét cạn: tập con khả thi <=> sắp theo hạn chót, việc thứ k có hạn >= k
        for (int mask = 0; mask < (1 << n); ++mask) {
            std::vector<int> ds;
            long long s = 0;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) { ds.push_back(v[i].deadline); s += v[i].profit; }
            std::sort(ds.begin(), ds.end());
            bool ok = true;
            for (size_t k = 0; k < ds.size(); ++k) if (ds[k] < static_cast<int>(k) + 1) ok = false;
            if (ok) best = std::max(best, s);
        }
        assert(job_sequencing(v) == best);
    }
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
