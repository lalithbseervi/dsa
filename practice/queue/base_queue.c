#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

// FIFO
// [0, 1,    2,    3]
//     front     rear

// []
// rear = MAX - 1

// 1, 2, 3, 4

void enqueue() {
    if (rear == MAX - 1) {
        printf("Queue is full.\n\n");
        return;
    }

    int element;
    printf("Enter the value to be enqueued: ");
    scanf("%d", &element);

    if (front == -1) front = 0; 
    rear++;
    queue[rear] = element;
    
    printf("Added element %d to the queue.\n\n", queue[rear]);
}

void dequeue() {
    if (front == -1 || front > rear) {
        printf("Cannot dequeue any more elements.\n\n");
        return;
    }

    printf("Removed element %d from the queue.\n\n", queue[front]);
    front++;
    return;
}

void peek() {
    if (front == -1) {
        printf("Cannot display frontmost element because queue is empty.\n\n");
        return;
    }
    printf("Front element: %d\n\n", queue[front]);
}

void display() {
    if (front == -1) {
        printf("Cannot display queue elements since queue is empty.\n\n");
    }

    for (int i = front; i <= rear; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");
}

void main() {
    printf("Queue Operations\n1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\n\n");

    while(1) {
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                enqueue();
                break;
            
            case 2:
                dequeue();
                break;
            
            case 3:
                peek();
                break;
            
            case 4:
                display();
                break;

            case 5:
                printf("Program terminated.\n\n");
                return;

            default:
                printf("Invalid option selected. Please try again.\n\n");
                break; 
        }
    }
}