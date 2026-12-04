#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} *Node;
int size = 0;

Node createNode(int data) {
    Node nn = malloc(sizeof(struct Node));
    if (nn == NULL) {
        printf("Failed to allocate memory for new node.\n");
        return NULL;
    }

    nn->data = data;
    nn->next = NULL;
    size++;
    return nn;
}

Node display(Node head) {
    Node temp = head;
    if (temp == NULL) {
        printf("Linked list is empty.\n");
    }

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

Node insert_begin(Node head, int data) {
    Node nn = createNode(data);
    nn->next = head;
    head = nn;
    display(head);
    return head;
}

Node insert_end(Node head, int data) {
    Node nn = createNode(data);

    if (head == NULL) {
        head = nn;
        return head;
    }

    Node temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = nn;
    display(head);
    return head;
}

Node insert_at_position(Node head, int data, int position) {
    Node nn = createNode(data);

    if (position < 1) {
        return NULL;
    }

    Node temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        free(nn);
        return;
    }

    nn->next = temp->next;
    temp->next = nn;
    return head;
}

Node delete_end(Node head) {
    if (head == NULL) return NULL;
    if (head->next == NULL) {
        free(head);
        head = NULL;
        return head;
    }

    Node temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;

    Node del_node = temp->next;

    temp->next = NULL;
    free(del_node);
    display(head);
    size--;
    return head;
}

Node delete_begin(Node head) {
    if (head == NULL) return NULL;

    Node temp = head;
    if (temp->next != NULL) {
        head = temp->next;
    } else {
        head = NULL;
    }

    free(temp);
    display(head);
    size--;
    return head;
}

Node search(Node head, int key) {
    Node temp = head;

    int i = 0;
    while (temp != NULL) {
        if (temp->data == key) {
            printf("Search element %d found at index %d\n", key, i);
            return head;
        }
        temp = temp->next;
    }

    printf("Search element %d does not exist in the linked list.\n", key);
    return head;
}

void destroy(Node head) {
    Node temp = head;

    while (temp != NULL) {
        Node del = temp;
        temp = temp->next;

        free(del);
    }
}

void main() {
    Node head = NULL;
    int choice, value;

    printf("Linked List Operations\n");
    printf("1. Insert at beginning\n2. Insert at end\n3.Insert at position\n4.Delete from beginning\n5. Delete from end\n6. Search\n7. Display\n8. Exit\n");

    while (1) {
        printf("Enter a choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a value: ");
                scanf("%d", &value);
                head = insert_begin(head, value);
                break;

            case 2:
                printf("Enter a value: ");
                scanf("%d", &value);
                head = insert_end(head, value);
                break;

            case 3:
                printf("Enter a value and position: ");
                int position;
                scanf("%d %d", &value, &position);
                head = insert_at_position(head, value, position);
                break;

            case 4:
                head = delete_begin(head);
                break;
            
            case 5:
                head = delete_end(head);
                break;
            
            case 6:
                printf("Enter a value to search: ");
                scanf("%d", &value);
                search(head, value);
                break;
            
            case 7:
                display(head);
                break;

            case 8:
                destroy(head);
                printf("Program terminated.\n");
                return;

            default:
                printf("Invalid choice entered.\n");
                break;
        }
    }
}