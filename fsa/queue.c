#include <stdio.h>
#define MAX 10

int queue[MAX];
int front, rear = -1;

void enqueue(int value) {
    if (rear == MAX - 1) {
        printf("Queue is full.\n");
        return;
    }

    if (front == -1 && rear == -1) {
        front++;
        rear++;
    } else {
        rear++;
    }

    queue[rear] = value;
}

void dequeue() {
    if (front == -1) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Removed element %d from the queue.\n", queue[front++]);
}

void display() {
    for (int i = front; i <= rear; i++)
        printf("%d ", queue[i]);
    printf("\n");
}

void peek() {
    printf("Frontmost element is: %d", queue[front]);
}

void main() {
    printf("Queue Opertions");
    printf("\n1. Enqueue\n2. Dequeue\n3. Display\n4. Peek\n5. Exit");

    int choice, value;

    while (1) {
        printf("Enter a choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a value to enqueue: ");
                scanf("%d", &value);
                enqueue(value);
                break;
            
            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                peek();
                break;

            case 5:
                printf("Program terminated.\n");
                return;

            default:
                printf("Invalid option entered.\n");
                break;
        }
    }
}