#include <stdio.h>

int binomial(int n, int r) {
    if (r == 0 || n == r) return 1;

    return binomial(n - 1, r - 1) + binomial(n - 1, r);
}

void main() {
    int n, r;
    printf("Enter the value for n and r: ");
    scanf("%d %d", &n, &r);

    int c = binomial(n, r);

    printf("c(%d, %d) = %d\n", n, r, c);
}