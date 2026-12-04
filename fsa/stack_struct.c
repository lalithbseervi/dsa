#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct Stack {
    int data[MAX];
    int top;
} *stack;

stack create_stack() {
    stack s = malloc(sizeof(struct Stack));
    s->top = -1;
    return s;
}

void push(stack s, int data) {
    if (s->top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }

    if (s->top == -1) s->top = 0;
    else s->top++;

    s->data[s->top] = data;
}

void pop(stack s) {
    if (s->top == -1) {
        printf("Stack is empty.\n");
        return;
    }

    return s->data[s->top--];
}

void display(stack s) {
    for (int i = s->top; i >= 0; i--)
        printf("%d ", s->data[i]);
    printf("\n");
}

void peek(stack s) {
    return s->data[s->top];
}