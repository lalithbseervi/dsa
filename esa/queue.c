#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef struct Queue {
    int data[MAX];
    int front, rear;
} *Queue;

Queue create_queue() {
    Queue q = malloc(sizeof(struct Queue));
    q->front = -1, q->rear = -1;
    return q;
}

void enqueue(Queue q) {
    if (q->rear == MAX - 1) {
        printf("Queue is full.\n\n");
        return;
    }

    int element;
    printf("Enter the element to be enqueued: ");
    scanf("%d", &element);

    if (q->front == -1) q->front = 0;

    q->rear++;
    q->data[q->rear] = element;
    return;
}

void dequeue(Queue q) {
    if (q->front == -1) {
        printf("Queue is empty.\n\n");
        return;
    }

    printf("Dequeued element: %d\n\n", q->data[q->front++]);
    return;
}

void peek(Queue q) {
    if (q->front == -1 || q->rear == -1) {
        printf("Queue is empty.\n\n");
        return;
    }

    printf("Frontmost element: %d", q->data[q->front]);
    return;
}

void display(Queue q) {
    if (q->front == -1 || q->rear == -1) {
        printf("Queue is empty.\n\n");
        return;
    }

    for (int i = q->front; i <= q->rear; i++) 
        printf("%d ", q->data[i]);
    printf("\n\n");
    return;
}

void main() {
    Queue q = create_queue();

    printf("Queue Operations\n1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\n\n");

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