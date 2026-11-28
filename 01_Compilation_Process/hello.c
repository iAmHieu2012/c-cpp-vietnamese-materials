/**
 * @file hello.c
 * @brief Bài 1.1: Chương trình Hello World cơ bản bằng C với macro #define để minh họa quy trình biên dịch.
 *
 * Biên dịch: gcc -Wall -Wextra -std=c11 hello.c -o hello
 */

#include <stdio.h>
#define AUTHOR "Developer"

int main() {
    printf("Hello World from C! Written by %s\n", AUTHOR);
    return 0;
}