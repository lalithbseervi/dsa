#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} *Node;

Node create_node(int data) {
    Node nn = malloc(sizeof(struct Node));
    if (nn == NULL) {
        printf("Failed to allocate memory.\n");
        return NULL;
    }

    nn->data = data;
    nn->next = NULL;
    nn->prev = NULL;
}

Node insert_beginning(Node head, int data) {
    Node nn = create_node(data);

    if (head == NULL) {
        head = nn;
        return head;
    }

    nn->next = head;
    head->prev = nn;
    head = nn;
    return head;
}

Node insert_end(Node head, int data) {
    Node nn = create_node(data);

    if (head == NULL) {
        head = nn;
        return head;
    }
    
    Node temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = nn;
    nn->prev = temp;
    return nn;
}

void display(Node head) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return;
    }

    Node temp = head;
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void main() {
    printf("DLL operations\n");
    int choice, value, position;
    Node head = NULL;

    while (1) {
        printf("Enter a choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a value: ");
                scanf("%d", &value);
                head = insert_beginning(head, value);
                break;

            case 2:
                printf("Enter a value: ");
                scanf("%d", &value);
                insert_end(head, value);
                break;

            case 3:
                display(head);
                break;

            default:
                break;
        }
    }
}