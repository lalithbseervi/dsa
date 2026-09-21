#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef struct {
    int priority;
    int data;
} Node;

typedef struct PriorityQueue {
    Node items[MAX];
    int size;
} *PQ;

PQ createPQ() {
    PQ q = malloc(sizeof(struct PriorityQueue));
    q->size = 0;
    return q;
}

void enqueue(PQ q, int value, int priority) {
    if (q->size == MAX) {
        printf("Queue is full.\n\n");
        return;
    }

    int i = q->size - 1;
    while (i >= 0 && q->items[i].priority > priority) {
        q->items[i + 1] = q->items[i];
        i--;
    }

    q->items[i + 1].data = value;
    q->items[i + 1].priority = priority;
    q->size++;
}

void dequeue(PQ q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }

    int value_rm = q->items[0].data;
    int priority_rm = q->items[0].priority;

    for (int i = 1; i <= q->size - 1; i++) {
        q->items[i - 1] = q->items[i];
    }
    q->size--;
}

