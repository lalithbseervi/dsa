#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} *Node;

Node create_node(int data) {
    Node new_node = malloc(sizeof(struct Node));

    if (new_node == NULL) {
        printf("Failed to allocate memory.\n");
        return NULL;
    }

    new_node->data = data;
    new_node->next = NULL;

    return new_node;
}

Node insert_node(Node head, int data) {
    Node new_node = create_node(data);

    if (new_node == NULL) {
        return NULL;
    }

    if (head == NULL) {
        head = new_node;
        return head;
    } else {
        new_node->next = head;
        head = new_node;
        return head;
    }
}

Node insert_at_end(Node head, int data) {
    Node new_node = create_node(data);

    if (new_node == NULL) {
        return NULL;
    }

    if (head == NULL) {
        head = new_node;
        return head;
    } else {
        Node temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
        return head;
    }
}

void display(Node head) {
    Node temp = head;
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void main() {
    Node head = NULL;

    int choice, data;

    printf("SLL Operations\n");
    printf("1. Insert at Front\n");
    printf("2. Insert at End\n");
    printf("3. Display\n");

    while (1) {
        printf("Enter a choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the value to be entered: ");
                scanf("%d", &data);
                head = insert_node(head, data);
                break;
            
            case 2:
                printf("Enter the value to be entered: ");
                scanf("%d", &data);
                head = insert_at_end(head, data);
                break;

            case 3:
                display(head);
                break;
            
            default:
                printf("Invalid option entered\n");
                break;
        }    
    }
}