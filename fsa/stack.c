#include <stdio.h>
#define MAX 5

int stack[MAX];
int top = -1;

void push(int element) {
    if (top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }

    if (top == -1) top = 0;
    else top++;

    stack[top] = element;
} 

void pop() {
    if (top < 0) {
        printf("Stack underflow\n");
        return;
    }

    int popped = stack[top--];
    printf("Popped element %d from the stack\n", popped);
}

int size() {
    return top + 1;
}

int display() {
    if (top == -1) {
        printf("Stack underflow\n");
        return;
    }
    
    for (int i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");
}

int peek() {
    return stack[top];
}

void main() {
    int choice, value;
    
    printf("Stack Operations\n");
    printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Size\n");

    while (1) {
        printf("Enter a choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a value to be pushed: ");
                scanf("%d", &value);

                push(value);
                break;

            case 2:
                pop();
                break;
            
            case 3:
                peek();
                break;

            case 4:
                display();
                break;
            
            case 5: 
                printf("Size of the stack is: %d", size());
                break;
            
            default:
                printf("Invalid Operation\n");
                break;
            }
    }
}