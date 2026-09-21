#include <stdio.h>
#include <stdlib.h>
#define MAX 4

typedef struct CircularQueue {
    int data[MAX];
    int front, rear, size;
} *CQ;

CQ createCQ(int size) {
    CQ q = malloc(sizeof(struct CircularQueue));
    q->front = -1, q->rear = -1;
    q->size = size;
    return q;
}

void enqueue(CQ q) {
    if ((q->rear + 1) % q->size == q->front) {
        printf("Queue is full.\n");
        return;
    }

    int value;
    printf("Enter a value: ");
    scanf("%d", &value);

    if (q->front == -1 && q->rear == -1) q->front = 0;

    q->rear = (q->rear + 1) % q->size; 
    q->data[q->rear] = value;
}

void dequeue(CQ q) {
    if (q->front == -1) {
        printf("Queue is empty.\n");
        return;
    }

    if (q->front == q->rear) {
        q->front = -1, q->rear = -1;
    } else {
        q->front = (q->front + 1) % q->size;
    }
}

void peek(CQ q) {
    if (q->front == -1) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Frontmost element: %d\n", q->data[q->front]);
}

void display(CQ q) {
    if (q->front == -1) {
        printf("Queue is empty.\n");
        return;
    }

    int i = q->front;
    while (1) {
        printf("%d ", q->data[i]);
        if (i == q->rear) break;
        i = (i + 1) % q->size;
    }
    printf("\n");
}

void main() {
    CQ q = createCQ(MAX);
    
    while(1) {
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            enqueue(q);
            break;
        
        case 2:
            dequeue(q);
            break;

        case 3:
            display(q);
            break;

        default:
            printf("Invalid option.\n");
            break;
        }
    }
}