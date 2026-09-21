#include <stdio.h>

void tower_of_hanoi(int n, char fromRod, char auxRod, char toRod) {
    if (n == 0) return;

    tower_of_hanoi(n - 1, fromRod, auxRod, toRod);
    printf("Disk %d was moved from %c to %c\n", n, fromRod, toRod);
    tower_of_hanoi(n - 1, auxRod, toRod, fromRod);
}

void main() {
    int n = 3;
    tower_of_hanoi(n, 'A', 'B', 'C');
}