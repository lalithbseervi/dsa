#include <stdio.h>
#include <stdlib.h>
#define MAX 6

typedef struct Stack {
    int data[MAX];
    int top;
} *StackPtr;

StackPtr create_stack() {
    StackPtr new_stack = malloc(sizeof(struct Stack));
    new_stack->top = -1;
    return new_stack;
}

void push(StackPtr s) {
    if (s->top == MAX - 1) {
        printf("Stack overflow.\n\n");
        return;
    }

    int element;
    printf("Enter the element to be pushed onto the stack: ");
    scanf("%d", &element);

    s->top++;
    s->data[s->top] = element;
    return;
}

void pop(StackPtr s) {
    if (s->top == -1) {
        printf("Stack underflow.\n\n");
        return;
    }

    printf("Popped %d from the stack.\n\n", s->data[s->top--]);
    return;
}

void peek(StackPtr s) {
    if (s->top == -1) {
        printf("Cannot peek because stack is empty.\n\n");
        return;
    }

    printf("Top element: %d\n\n", s->data[s->top]);
    return;
}

void display(StackPtr s) {
    if (s->top == -1) {
        printf("Stack underflow.\n\n");
        return;
    }

    for (int i = s->top; i >= 0; i--)
        printf("%d ", s->data[s->top]);
    printf("\n\n");
    return;
}

void main() {
    StackPtr s = create_stack();

    printf("Stack Operations\n1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n\n");
    int choice;
    while (1) {
        printf("Enter a choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                push(s);
                break;
            
            case 2:
                pop(s);
                break;

            case 3:
                peek(s);
                break;
            
            case 4:
                display(s);
                break;

            case 5:
                printf("Program terminated.\n\n");
                return;

            default:
                printf("You entered an invalid option.Please try a different option.\n\n");
                break;
        }
    }
}