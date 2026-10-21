#include <stdio.h>
#include <stdlib.h>

typedef struct NodeType {
    int data;
    struct NodeType *next;
} *Node;

Node create_note(int value) {
    Node new_node = malloc(sizeof(struct NodeType));

    if (new_node == NULL) {
        printf("Failed to create new node.\n");
        return NULL;
    }

    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

Node insert_at_beginning(Node head, int value) {
    Node new_node = create_note(value);

    if (new_node == NULL) return head;

    new_node->next = head;
    return new_node;
}

void display(Node head) {
    if (head == NULL) {
        printf("SLL is empty.\n");
        return;
    }

    Node temp = head;
    if (head->next == NULL) {
        printf("Head = %d\n", head->data);
        return;
    } else {
        while (temp != NULL) {
            printf("%d->", temp->data);
            temp = temp->next;
        }
    }

    printf("NULL\n");
}

void main() {
    Node head = NULL;

    head = insert_at_beginning(head, 10);
    head = insert_at_beginning(head, 10);
    display(head);
}