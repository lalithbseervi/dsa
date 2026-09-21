#include <stdio.h>

int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(a, b % a);
}

void main() {
    int a, b;
    printf("Enter two numbers: ");
    scanf("%d %d", &a, &b);

    int result = gcd(a, b);

    printf("GCD(%d, %d) = %d\n", a, b, result);
}