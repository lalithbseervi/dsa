#include <stdio.h>
#include <string.h>

char stack[100];
int top = -1;

char pop() {
    if (top == -1) {
        printf("Stack underflow\n");
        return;
    }

    return stack[top--];
}

void main() {
    char str[100];
    printf("Enter a string to be reversed: ");
    scanf("%s", str);

    strcpy(stack, str);
    top = strlen(str);

    printf("Reversed string: ");
    for (int i = top; i >= 0; i--) {
        printf("%c", pop());
    }
    printf("\n");
}