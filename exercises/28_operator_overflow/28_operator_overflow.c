#include <limits.h>
#include <stdio.h>

#define CHECK_OVERFLOW(carry) ((carry) ? "Overflow" : "Not Overflow")

int check_add_overflow_asm(unsigned int a, unsigned int b) {
    return b > UINT_MAX - a;
}

int check_sub_overflow_asm(unsigned int a, unsigned int b) {
    return a < b;
}

int check_mul_overflow_asm(unsigned int a, unsigned int b) {
    return b != 0 && a > UINT_MAX / b;
}

int check_div_overflow_asm(unsigned int a, unsigned int b) {
    (void)a;
    return b == 0;
}

int main(void) {
    printf("(UINT_MAX + 1)Add: %s\n", CHECK_OVERFLOW(check_add_overflow_asm(UINT_MAX, 1)));
    printf("(1, 0)Add: %s\n", CHECK_OVERFLOW(check_add_overflow_asm(1, 0)));
    printf("(0, 1)Sub: %s\n", CHECK_OVERFLOW(check_sub_overflow_asm(0, 1)));
    printf("(2, 1)Sub: %s\n", CHECK_OVERFLOW(check_sub_overflow_asm(2, 1)));
    printf("(UINT_MAX, 2)Mul: %s\n", CHECK_OVERFLOW(check_mul_overflow_asm(UINT_MAX, 2)));
    printf("(1, 2)Mul: %s\n", CHECK_OVERFLOW(check_mul_overflow_asm(1, 2)));
    printf("(10, 0)Div: %s\n", CHECK_OVERFLOW(check_div_overflow_asm(10, 0)));
    printf("(2, 1)Div: %s\n", CHECK_OVERFLOW(check_div_overflow_asm(2, 1)));
    return 0;
}
