#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 5

typedef struct TicketQueueStruct {
    char names[MAX][64];
    int front, rear;
} *TicketQueue;

TicketQueue createQueue() {
    TicketQueue q = malloc(sizeof(struct TicketQueueStruct));
    q->front = -1, q->rear = -1;
    return q;
}

void takeToken(TicketQueue q, char customerName[]) {
    if (q->rear == MAX - 1) {
        printf("Queue is full! Please wait.\n");
        return;
    } 

    if (q->front == -1) q->front = 0;

    q->rear++;
    strcpy(q->names[q->rear], customerName);
    
    printf("Added %s to position %d\n", customerName, q->rear + 1);
}

void serveNext(TicketQueue q) {
    if (q->front == -1) {
        printf("No customers to serve\n");
        return;
    }

    printf("Served customer %s\n", q->names[q->front]);
    q->front++;
    return;
}

void main() {
    TicketQueue q = createQueue();

    serveNext(q);

    takeToken(q, "Ramesh");
    takeToken(q, "Ganesh");

    serveNext(q);
    serveNext(q);
}