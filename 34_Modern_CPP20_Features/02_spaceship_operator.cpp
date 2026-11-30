/**
 * @file 02_spaceship_operator.cpp
 * @brief Bài 6.5: C++20 Toán tử so sánh 3 chiều Spaceship (<=>), std::strong_ordering, so sánh struct đa trường và Designated Initializers (.field = val).
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++20 02_spaceship_operator.cpp -o 02_spaceship_operator
 */

#include <iostream>
#include <compare> // Toán tử 3 chiều <=> (Spaceship operator) và std::strong_ordering
#include <string>
#include <vector>
#include <algorithm>

// =============================================================================
// 1. SPACESHIP OPERATOR (= DEFAULT): 1 DÒNG TỰ SINH ĐỦ 6 TOÁN TỬ SO SÁNH
// =============================================================================
struct AppVersion {
    int major = 0;
    int minor = 0;
    int patch = 0;

    // Chỉ cần 1 dòng duy nhất: Trình biên dịch tự sinh ==, !=, <, <=, >, >=
    // So sánh lần lượt từng trường từ trên xuống: major -> minor -> patch
    auto operator<=>(const AppVersion &other) const = default;
};

// =============================================================================
// 2. SO SÁNH STRUCT ĐA TRƯỜNG THEO THỨ TỰ TỪ ĐIỂN (LEXICOGRAPHICAL ORDER)
// =============================================================================
struct ReleaseTask {
    int priority = 0;       // So sánh trước (số nhỏ hơn = ưu tiên cao hơn)
    std::string module_name{};
    int ticket_id = 0;

    auto operator<=>(const ReleaseTask &other) const = default;
};

// =============================================================================
// 3. TÙY BIẾN SPACESHIP OPERATOR TRẢ VỀ STD::STRONG_ORDERING
// Lưu ý: Khi tự viết <=> (không dùng = default), cần định nghĩa thêm operator==
// =============================================================================
struct PlayerScore {
    std::string name{};
    int score = 0;
    std::string note{}; // Trường ghi chú phụ, cố tình bỏ qua khi xếp hạng

    std::strong_ordering operator<=>(const PlayerScore &other) const {
        // Điểm cao hơn xếp trước (so sánh ngược other.score <=> score)
        if (std::strong_ordering cmp = other.score <=> score; cmp != 0) {
            return cmp;
        }
        // Bằng điểm thì xếp theo tên A -> Z
        return name <=> other.name;
    }

    bool operator==(const PlayerScore &other) const {
        return score == other.score && name == other.name;
    }
};

const char *ordering_to_text(std::strong_ordering ord) {
    if (ord < 0) return "std::strong_ordering::less (<)";
    if (ord > 0) return "std::strong_ordering::greater (>)";
    return "std::strong_ordering::equal (==)";
}

int main() {
    std::cout << "=== 1. DESIGNATED INITIALIZERS (.field = val) & SPACESHIP (= default) ===\n";
    // C++20 Designated Initializers: khởi tạo rõ tên trường (phải đúng thứ tự khai báo trong struct)
    AppVersion v1{.major = 2, .minor = 4, .patch = 1};
    AppVersion v2{.major = 2, .minor = 5, .patch = 0};
    AppVersion v3{.major = 2, .minor = 4, .patch = 1};
    AppVersion v4{.major = 3}; // minor và patch tự nhận giá trị mặc định 0 -> 3.0.0

    std::cout << "  v1 (2.4.1) <  v2 (2.5.0)? " << (v1 <  v2 ? "True" : "False") << "\n";
    std::cout << "  v2 (2.5.0) >  v1 (2.4.1)? " << (v2 >  v1 ? "True" : "False") << "\n";
    std::cout << "  v1 (2.4.1) == v3 (2.4.1)? " << (v1 == v3 ? "True" : "False") << "\n";
    std::cout << "  v1 (2.4.1) != v2 (2.5.0)? " << (v1 != v2 ? "True" : "False") << "\n";
    std::cout << "  v1 (2.4.1) <= v3 (2.4.1)? " << (v1 <= v3 ? "True" : "False") << "\n";
    std::cout << "  v4 (3.0.0) >= v2 (2.5.0)? " << (v4 >= v2 ? "True" : "False") << "\n";

    std::cout << "\n=== 2. KIEM TRA TRUC TIEP KET QUA STD::STRONG_ORDERING ===\n";
    std::strong_ordering cmp_12 = (v1 <=> v2);
    std::strong_ordering cmp_21 = (v2 <=> v1);
    std::strong_ordering cmp_13 = (v1 <=> v3);

    std::cout << "  v1 <=> v2 : " << ordering_to_text(cmp_12) << "\n";
    std::cout << "  v2 <=> v1 : " << ordering_to_text(cmp_21) << "\n";
    std::cout << "  v1 <=> v3 : " << ordering_to_text(cmp_13) << "\n";

    std::cout << "\n=== 3. SAP XEP STRUCT DA TRUONG KHONG CAN LAMBDA ===\n";
    std::vector<ReleaseTask> tasks = {
        {.priority = 2, .module_name = "Network", .ticket_id = 105},
        {.priority = 1, .module_name = "Core",    .ticket_id = 102},
        {.priority = 1, .module_name = "Auth",    .ticket_id = 108},
        {.priority = 1, .module_name = "Core",    .ticket_id = 101}
    };

    std::sort(tasks.begin(), tasks.end());
    for (const auto &t : tasks) {
        std::cout << "  [P" << t.priority << "] " << t.module_name
                  << " #" << t.ticket_id << "\n";
    }

    std::cout << "\n=== 4. TUY BIEN <=> TRA VE STD::STRONG_ORDERING ===\n";
    std::vector<PlayerScore> board = {
        {.name = "Chau", .score = 950, .note = "Run 1"},
        {.name = "An",   .score = 950, .note = "Run 2"},
        {.name = "Binh", .score = 1200, .note = "MVP"}
    };

    std::sort(board.begin(), board.end());
    for (const auto &p : board) {
        std::cout << "  - " << p.name << ": " << p.score << " pts (" << p.note << ")\n";
    }

    PlayerScore dup_a{.name = "An", .score = 950, .note = "Khac ghi chu"};
    PlayerScore dup_b{.name = "An", .score = 950, .note = "Ban sao"};
    std::cout << "  dup_a == dup_b (bo qua truong note)? "
              << (dup_a == dup_b ? "True" : "False") << "\n";

    return 0;
}
