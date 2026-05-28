#include <stdio.h>

typedef int (*Operation)(int, int);

static int add(int a, int b) { return a + b; }
static int subtract(int a, int b) { return a - b; }
static int multiply(int a, int b) { return a * b; }
static int divide(int a, int b) { return a / b; }

int main(void) {
    int a;
    int b;
    char op;
    char operators[] = "+-*/";
    Operation operations[] = {add, subtract, multiply, divide};
    int index = -1;

    printf("输入两个整数和一个运算符 (+, -, *, /): ");
    if (scanf("%d %d %c", &a, &b, &op) != 3) {
        printf("输入错误\n");
        return 0;
    }

    for (int i = 0; i < 4; i++) {
        if (op == operators[i]) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        printf("无效的运算符\n");
        return 0;
    }
    if (op == '/' && b == 0) {
        printf("错误: 除数不能为零\n");
        return 0;
    }

    printf("%d %c %d = %d\n", a, op, b, operations[index](a, b));
    return 0;
}
