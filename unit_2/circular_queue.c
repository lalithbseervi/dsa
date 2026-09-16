#include <stdio.h>
#define MAX 4

struct CircularQueue {
    int data[MAX];
    int front;
    int rear;
};

/* Enqueue */
void enqueue(struct CircularQueue *q) {
    int value;

    if ((q->rear + 1) % MAX == q->front) {
        printf("Queue is Full!\n");
        return;
    }
        printf("Enter value: ");
        scanf("%d", &value);

    if (q->front == -1){
        q->front = 0;
    }
    
    q->rear = (q->rear + 1) % MAX;
    q->data[q->rear] = value;

    printf("%d inserted successfully.\n", value);
}

/* Dequeue */
void dequeue(struct CircularQueue *q) {
    int value;

    if (q->front == -1) {
        printf("Queue is Empty!\n");
        return;
    }

    value = q->data[q->front];
    printf("Deleted element: %d\n", value);

    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    }
    else {
        q->front = (q->front + 1) % MAX;
    }
}

/* Peek */
void peek(struct CircularQueue *q) {
    if (q->front == -1)
    {
        printf("Queue is Empty!\n");
        return;
    }

    printf("Peek element: %d\n", q->data[q->front]);
}

/* Display */
void display(struct CircularQueue *q) {
    int i;

    if (q->front == -1) {
        printf("Queue is Empty!\n");
        return;
    }

    printf("Circular Queue num: ");

    i = q->front;

    while (1) {
        printf("%d ", q->data[i]);
        if (i == q->rear){
            break;
        }
        i = (i + 1) % MAX;
    }

    printf("\n");
}

int main() {
    struct CircularQueue q;
    int choice;

    q.front = -1;
    q.rear = -1;

    printf("\n===== CIRCULAR QUEUE =====\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                enqueue(&q);
                break;

            case 2:
                dequeue(&q);
                break;

            case 3:
                peek(&q);
                break;

            case 4:
                display(&q);
                break;

            case 5:
                printf("Program ended.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}