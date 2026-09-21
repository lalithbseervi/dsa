#include <stdio.h>

void main() {
    int a[] = { 64, 25, 12, 34, 7, 56, 18 };
    int n = sizeof(a) / sizeof(int), i, j, min, temp;

    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++) {
            if (a[j] < a[min]) {
                min = j;
            }
        }

        temp = a[min];
        a[min] = a[i];
        a[i] = temp;
    }

    for (int i = 0; i < n; i++)
        printf("a[%d] = %d\n", i, a[i]);
}
