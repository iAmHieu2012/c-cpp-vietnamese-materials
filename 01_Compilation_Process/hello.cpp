/**
 * @file hello.cpp
 * @brief Bài 1.1: Chương trình Hello World cơ bản bằng C++ với macro #define để minh họa quy trình biên dịch.
 *
 * Biên dịch: g++ -Wall -Wextra -std=c++17 hello.cpp -o hello
 */

#include <iostream>
#define AUTHOR "Developer"

int main() {
    std::cout << "Hello World from C++! Written by " << AUTHOR << std::endl;
    return 0;
}