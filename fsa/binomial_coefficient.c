#include <stdio.h>

int bc(int n, int r) {
    if (r == 0 || n == r) {
        printf("1");
        return 1;
    }
    return bc(n - 1, r - 1) + bc(n - 1, r);
}

void main() {
    printf("\n%d", bc(5, 2));
}