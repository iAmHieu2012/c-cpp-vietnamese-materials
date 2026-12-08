/**
 * @file 18_restore_ip_addresses.cpp
 * @brief Thuật toán 11.18 - Khôi phục địa chỉ IPv4 từ chuỗi chữ số (Restore IP Addresses) bằng quay lui có cắt tỉa.
 *
 * Đề bài    : "25525511135" -> "255.255.11.135", "255.255.111.35".
 *             Mỗi phần 0..255, không có số 0 đứng đầu (trừ chính "0"), đúng 4 phần, dùng hết chữ số.
 * Ý tưởng   : Quay lui chọn độ dài phần tiếp theo (1..3 chữ số).
 *             Cắt tỉa theo số chữ số còn lại: phải nằm trong [số phần còn thiếu, 3 * số phần còn thiếu].
 * Độ phức tạp: O(3^4) = O(1) (chuỗi dài tối đa 12)
 *
 * Biên dịch: g++ -std=c++17 -Wall -Wextra 18_restore_ip_addresses.cpp -o restore_ip
 */

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

static bool valid_part(const std::string &p) {
    if (p.empty() || p.size() > 3 || (p.size() > 1 && p[0] == '0')) return false;
    return std::stoi(p) <= 255;
}

static void bt(const std::string &s, size_t pos, int parts, std::string cur, std::vector<std::string> &out) {
    size_t remain = s.size() - pos;
    int need = 4 - parts;
    if (remain < static_cast<size_t>(need) || remain > static_cast<size_t>(3 * need)) return; // Cắt tỉa
    if (need == 0) { out.push_back(cur); return; }
    for (size_t len = 1; len <= 3 && pos + len <= s.size(); ++len) {
        std::string part = s.substr(pos, len);
        if (!valid_part(part)) continue;
        bt(s, pos + len, parts + 1, cur.empty() ? part : cur + "." + part, out);
    }
}

std::vector<std::string> restore_ip(const std::string &s) {
    std::vector<std::string> out;
    bt(s, 0, 0, "", out);
    return out;
}

int main() {
    auto r = restore_ip("25525511135");
    std::cout << "25525511135 ->";
    for (auto &ip : r) std::cout << ' ' << ip;
    std::cout << '\n';
    assert(r == std::vector<std::string>({"255.255.11.135", "255.255.111.35"}));
    assert(restore_ip("0000") == std::vector<std::string>({"0.0.0.0"}));
    assert(restore_ip("101023") == std::vector<std::string>({"1.0.10.23", "1.0.102.3", "10.1.0.23", "10.10.2.3", "101.0.2.3"}));
    assert(restore_ip("1234567890123").empty());
    std::cout << "Tat ca test deu PASS\n";
    return 0;
}
