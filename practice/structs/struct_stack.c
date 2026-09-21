#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef struct Stack {
    int data[MAX];
    int top;
} *StackPtr;

StackPtr create_stack() {
    StackPtr s = malloc(sizeof(struct Stack));
    s->top = -1;
    return s;
}

void push(StackPtr s, int element) {
    if (s->top == MAX - 1) {
        printf("Stack Overflow! Cannot add any more elements.\n");
        return;
    }

    s->top++;
    s->data[s->top] = element;
    printf("Added %d to the stack.\n\n", element);
    return;
}

void pop(StackPtr s) {
    if (s->top == -1) {
        printf("Stack Underflow! Cannot remove any element.\n");
        return;
    }

    printf("Removed %d from the stack.\n\n", s->data[s->top--]);
}

void peek(StackPtr s) {
    if (s->top == -1) {
        printf("Stack is empty. Cannot return top element.\n");
        return;
    }

    printf("Top element: %d\n\n", s->data[s->top]);
}

void display(StackPtr s) {
    if (s->top == -1) {
        printf("Stack underflow. Cannot display elements.\n");
        return;
    }

    for (int i = s->top; i >= 0; i--)
        printf("%d ", s->data[s->top]);
    printf("\n");
}

void main() {
    StackPtr s = create_stack();

    while(1) {
        printf("Stack Operations\n1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n\n");
        int choice;
        printf("Enter a choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int element;
                printf("Enter an element to add to the stack: ");
                scanf("%d", &element);
                push(s, element);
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
                printf("Program terminated\n");
                return;

            default:
                printf("Invalid option entered. Please try again.\n");
                break;
        }
    }
}