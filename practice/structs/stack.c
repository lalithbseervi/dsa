#include <stdio.h>
#define MAX 5

int data[MAX];
int top = -1;

void push(int element) {
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot add any more elements.\n");
        return;
    }

    top++;
    data[top] = element;
    printf("Added %d to the stack.\n\n", element);
    return;
}

void pop() {
    if (top == -1) {
        printf("Stack Underflow! Cannot remove any element.\n");
        return;
    }

    printf("Removed %d from the stack.\n\n", data[top--]);
}

void peek() {
    if (top == -1) {
        printf("Stack is empty. Cannot return top element.\n");
        return;
    }

    printf("Top element: %d\n\n", data[top]);
}

void display() {
    if (top == -1) {
        printf("Stack underflow. Cannot display elements.\n");
        return;
    }

    for (int i = top; i >= 0; i--)
        printf("%d ", data[top]);
    printf("\n");
}

void main() {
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
                push(element);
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
                printf("Program terminated\n");
                return;

            default:
                printf("Invalid option entered. Please try again.\n");
                break;
        }
    }
}