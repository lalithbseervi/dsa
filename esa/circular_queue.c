#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef struct CircularQueue {
    int data[MAX];
    int front, rear;
} *CircularQueue;

CircularQueue create_queue() {
    CircularQueue q = malloc(sizeof(struct CircularQueue));
    q->front = -1, q->rear = -1;
    return q;
}

void enqueue(CircularQueue q) {
    if ((q->rear + 1) % MAX == q->front) {
        printf("CircularQueue is full.\n\n");
        return;
    }

    int element;
    printf("Enter the element to be enqueued: ");
    scanf("%d", &element);

    if (q->front == -1) q->front = 0;

    q->rear = (q->rear + 1) % MAX;
    q->data[q->rear] = element;
    return;
}

void dequeue(CircularQueue q) {
    if (q->front == -1) {
        printf("CircularQueue is empty.\n\n");
        return;
    }

    printf("Dequeued element: %d\n\n", q->data[q->front]);
    if (q->front == q->rear)
        q->front = -1, q->rear = -1;

    q->front = (q->front + 1) % MAX;
    return;
}

void peek(CircularQueue q) {
    if (q->front == -1 || q->rear == -1) {
        printf("CircularQueue is empty.\n\n");
        return;
    }

    printf("Frontmost element: %d", q->data[q->front]);
    return;
}

void display(CircularQueue q) {
    if (q->front == -1 || q->rear == -1) {
        printf("CircularQueue is empty.\n\n");
        return;
    }

    int i = q->front;

    while (1) {
        printf("%d ", q->data[i]);
        if (i == q->rear) break;

        i = (i + 1) % MAX;
    }

    printf("\n\n");
    return;
}

void main() {
    CircularQueue q = create_queue();

    printf("CircularQueue Operations\n1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\n\n");

    int choice;
    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                enqueue(q);
                break;
            
            case 2:
                dequeue(q);
                break;

            case 3:
                peek(q);
                break;

            case 4:
                display(q);
                break;

            case 5:
                printf("Program terminated.\n");
                return;

            default:
                printf("Invalid choice selected.\n\n");
                break;
        }
    }
}