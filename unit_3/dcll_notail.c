#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} node;

node *head = NULL;

node *createNode(int data) {
    node *nn = (node *) malloc(sizeof(node));

    if (nn == NULL) {
        printf("Failed to allocate memory for new node.");
        return NULL;
    }

    nn->data = data;
    nn->next = nn;
    nn->prev = nn;

    return nn;
}

node *insertFront(node *head, int data) {
    node *nn = createNode(data);

    if (nn == NULL) return head;

    if (head == NULL) {
        head = nn;
        return head;
    }

    node *temp;
    for (temp = head; temp->next != head; temp = temp->next);
    
    nn->prev = temp;
    nn->next = head;
    head->prev = nn;
    temp->next = nn;
    head = nn;

    return nn;
}

node *insertRear(node *head, int data) {
    node *nn = createNode(data);
    node *temp = head;

    if (head == NULL) {
        head = nn;
        return head;
    }

    for (temp = head; temp->next != head; temp = temp->next);

    nn->prev = temp;
    nn->next = head;
    temp->next = nn;
    head->prev = nn;

    return nn;
}

node *deleteFront(node *head) {
    node *temp, *last;

    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }

    if (head->next = head) {
        free(head);
        return NULL;
    }

    temp = head;

    for (last = head; last->next != head; last = last->next);

    head = head->next;
    head->prev = last;
    last->next = head;

    free(temp);

    return head;
}

node *deleteRear(node *head) {
    node *temp, *del;

    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }

    if (head->next == head) {
        free(head);
        return NULL;
    }

    for (temp = head; temp->next->next != head; temp = temp->next);

    del = temp->next;

    temp->next = head;
    head->prev = temp;

    free(del);

    return head;
}

void displayForward(node *head) {
    node *temp;

    if (head == NULL) {
        printf("List is empty\n");
        return NULL;
    }

    temp = head;

    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("\n");
}

void displayBackward(node *head) {
    node *temp;

    if (head == NULL) {
        printf("List is empty\n");
        return NULL;
    }

    temp = head->prev;

    do {
        printf("%d ", temp->data);
        temp = temp->prev;
    } while (temp != head);
    printf("\n");
}