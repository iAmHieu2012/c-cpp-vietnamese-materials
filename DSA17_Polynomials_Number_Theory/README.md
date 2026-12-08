# Polynomials & Number Theory

Nhóm này nối tiếp nhóm 12 với các công cụ toán học mạnh hơn: nhân đa thức trong O(N log N) (FFT, NTT), và các kỹ thuật đếm nâng cao (bao hàm – loại trừ, hàm Möbius, bổ đề Burnside, logarit rời rạc).

```bash
g++ -std=c++17 -Wall -Wextra -O2 02_ntt.cpp -o ntt && ./ntt
```

Mọi file đều đối chiếu với cách tính trực tiếp: nhân đa thức O(N²), duyệt mọi cặp/hoán vị/cách tô màu, thử mọi số mũ.

## Danh sách bài

| # | File | Thuật toán | Ứng dụng | Độ phức tạp | Độ khó |
|---|------|------------|----------|-------------|--------|
| 1 | `01_fft.cpp` | **FFT** (biến đổi Fourier nhanh) | Nhân đa thức, đếm tổng các cặp | O(N log N) | Rất khó |
| 2 | `02_ntt.cpp` | **NTT** (FFT modulo 998244353) | Nhân đa thức chính xác tuyệt đối | O(N log N) | Rất khó |
| 3 | `03_big_multiply_fft.cpp` | Nhân số lớn bằng FFT | Nhân hai số 200 000 chữ số | O(N log N) | Khó |
| 4 | `04_inclusion_exclusion.cpp` | **Bao hàm – loại trừ** | Chia hết cho ít nhất một số, xáo trộn, nghiệm có chặn | O(2ᵏ) | Trung bình |
| 5 | `05_mobius_function.cpp` | **Hàm Möbius** | Đếm cặp nguyên tố cùng nhau, tổng gcd | O(N) | Khó |
| 6 | `06_burnside_necklaces.cpp` | **Bổ đề Burnside** | Đếm vòng cổ, vòng tay | O(N log N) | Khó |
| 7 | `07_discrete_log_bsgs.cpp` | **Baby-step Giant-step** | Logarit rời rạc a^x ≡ b (mod m) | O(√m) | Khó |

## FFT hay NTT?

| | FFT (số phức) | NTT (số nguyên modulo) |
|---|---|---|
| Kết quả | Gần đúng, phải làm tròn | **Chính xác tuyệt đối** |
| Giới hạn | Hệ số kết quả ≲ 10¹⁴ (sai số `double`) | Chỉ đúng **modulo p** (p = 998244353) |
| Dùng khi | Hệ số nhỏ, cần kết quả số nguyên thật | Bài đếm có yêu cầu "lấy modulo 998244353" |

## Ghi nhớ

* FFT/NTT đều cần độ dài là **lũy thừa của 2**. Phải đệm thêm số 0 tới độ dài ≥ |A| + |B| − 1.
* 998244353 = 119·2²³ + 1 được chọn vì có căn nguyên thủy bậc 2²³, đủ cho đa thức khoảng 8 triệu hệ số. Mod 10⁹ + 7 thì **không** dùng NTT trực tiếp được.
* Bao hàm – loại trừ trên **mọi** số nguyên tố cùng lúc chính là hàm Möbius: μ(d) là dấu ± trong công thức.
* Burnside: số đối tượng khác nhau = **trung bình** số đối tượng mà mỗi phép biến đổi giữ nguyên.
* Logarit rời rạc **khó** về mặt tính toán (chỉ có O(√m)). Mật mã Diffie-Hellman dựa trên chính độ khó này.
