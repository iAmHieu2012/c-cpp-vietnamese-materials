/**
 * @file 02_namespaces.cpp
 * @brief Bài 1.5: Minh họa namespace — chống đụng độ tên, namespace lồng nhau (C++17), bí danh namespace, using-declaration vs using-directive và namespace ẩn danh.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 02_namespaces.cpp -o 02_namespaces
 */

#include <iostream>
#include <string>

// =============================================================================
// 1. HAI "THƯ VIỆN" CÓ HÀM TRÙNG TÊN init() — namespace giúp chúng sống chung
// =============================================================================
namespace audio {
void init() { std::cout << "  [audio] Khoi tao card am thanh\n"; }
int volume = 50;
} // namespace audio

namespace video {
void init() { std::cout << "  [video] Khoi tao card do hoa\n"; }
int volume = 0; // Trùng tên với audio::volume nhưng hoàn toàn độc lập
} // namespace video

// =============================================================================
// 2. NAMESPACE LỒNG NHAU & CÚ PHÁP GỌN C++17
// =============================================================================
namespace company {
namespace project {
namespace v1 {
std::string version() { return "1.0.0"; }
} // namespace v1
} // namespace project
} // namespace company

// Từ C++17 có thể viết gọn trên 1 dòng (tương đương 3 khối lồng nhau ở trên)
namespace company::project::v2 {
std::string version() { return "2.0.0"; }
} // namespace company::project::v2

// =============================================================================
// 3. NAMESPACE ẨN DANH: Chỉ dùng được trong file này (Internal Linkage)
// =============================================================================
namespace {
int helper_counter = 0;
void tick() { ++helper_counter; }
} // namespace

// Biến toàn cục KHÔNG nằm trong namespace nào (Global Namespace)
int volume = 100;

int main() {
    std::cout << "=== 1. CHONG DUNG DO TEN BANG namespace ===\n";
    audio::init();
    video::init();
    std::cout << "  audio::volume = " << audio::volume
              << " | video::volume = " << video::volume
              << " | ::volume (global) = " << ::volume << "\n";

    std::cout << "\n=== 2. NAMESPACE LONG NHAU & BI DANH (alias) ===\n";
    std::cout << "  company::project::v1::version() = " << company::project::v1::version() << "\n";
    namespace cur = company::project::v2; // Bí danh: đặt tên ngắn cho namespace dài
    std::cout << "  cur::version()                  = " << cur::version() << "\n";

    std::cout << "\n=== 3. USING-DECLARATION vs USING-DIRECTIVE ===\n";
    {
        using audio::init; // using-declaration: chỉ kéo ĐÚNG 1 tên 'init' của audio vào khối này
        init();            // Gọi audio::init()
    }
    {
        using namespace audio; // using-directive: kéo TOÀN BỘ tên trong audio vào khối này
        using namespace video;
        // init();   // LỖI BIÊN DỊCH: "call of overloaded 'init()' is ambiguous"
        //           // vì cả audio::init lẫn video::init đều được kéo vào cùng lúc!
        video::init(); // Vẫn phải ghi rõ namespace để chọn
        // volume;   // Cũng mơ hồ: audio::volume, video::volume hay ::volume?
    }
    std::cout << "  -> using namespace keo qua nhieu ten, de gay mo ho (ambiguous).\n";
    std::cout << "  -> KHONG BAO GIO viet 'using namespace std;' trong file Header!\n";

    std::cout << "\n=== 4. NAMESPACE AN DANH ===\n";
    tick();
    tick();
    std::cout << "  helper_counter = " << helper_counter
              << " (chi file nay thay duoc, file khac co bien trung ten cung khong sao)\n";

    return 0;
}
