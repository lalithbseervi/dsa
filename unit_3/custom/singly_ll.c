#include <stdio.h>
#include <stdlib.h>

typedef struct NodeType {
    int data;
    struct NodeType *next;
} *Node;

Node create_node(int data) {
    Node new_node = malloc(sizeof(struct NodeType));

    if (new_node == NULL) {
        printf("Failed to create new node.\n");
        return NULL;
    }

    new_node->data = data;
    new_node->next = NULL;

    return new_node;
}

Node insert(Node head, int data) {
    Node new_node = create_node(data);

    if (new_node == NULL) return head;

    new_node->next = head;
    return new_node;
}

Node insert_at_end(Node head, int data) {
    Node new_node = create_node(data);

    if (new_node == NULL) return head;
    if (head == NULL) return new_node;

    Node temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = new_node;

    return head;
}

Node insert_at_position(Node head, int data, int position) {
    Node new_node = create_node(data);

    if (new_node == NULL) return head;

    if (position == 1) {
        new_node->next = head;
        return new_node;
    }

    if (position < 1) {
        printf("Invalid position.\n");
        free(new_node);
        return head;
    }

    Node temp = head;

    for (int i = 1; i < position - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL) {
        printf("Position out of range.\n");
        free(new_node);
        return head;
    }

    new_node->next = temp->next;
    temp->next = new_node;

    return head;
}

Node remove_node(Node head) {
    if (head == NULL) {
        printf("Linked List is empty.\n");
        return NULL;
    }

    Node temp = head;
    head = head->next;

    free(temp);

    return head;
}

Node remove_at_end(Node head) {
    if (head == NULL) {
        printf("Linked List is empty.\n");
        return NULL;
    }

    if (head->next == NULL) {
        free(head);
        return NULL;
    }

    Node temp = head;

    while (temp->next->next != NULL)
        temp = temp->next;

    free(temp->next);
    temp->next = NULL;

    return head;
}

Node remove_at_position(Node head, int position) {
    if (head == NULL) {
        printf("Linked List is empty.\n");
        return NULL;
    }

    if (position < 1) {
        printf("Invalid position.\n");
        return head;
    }

    /* Remove first node */
    if (position == 1)
        return remove_node(head);

    Node temp = head;

    for (int i = 1; i < position - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL || temp->next == NULL) {
        printf("Position out of range.\n");
        return head;
    }

    Node node_to_delete = temp->next;
    temp->next = node_to_delete->next;

    free(node_to_delete);

    return head;
}

Node remove_by_value(Node head, int value) {
    if (head == NULL) {
        printf("Linked List is empty.\n");
        return NULL;
    }

    /* Value is in first node */
    if (head->data == value)
        return remove_node(head);

    Node temp = head;

    while (temp->next != NULL && temp->next->data != value)
        temp = temp->next;

    if (temp->next == NULL) {
        printf("Value %d not found.\n", value);
        return head;
    }

    Node node_to_delete = temp->next;
    temp->next = node_to_delete->next;

    free(node_to_delete);

    return head;
}

void display(Node head) {
    if (head == NULL) {
        printf("Linked List is empty.\n");
        return;
    }

    Node temp = head;

    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL)
            printf(" -> ");
        temp = temp->next;
    }

    printf(" -> NULL\n");
}

void free_list(Node head) {
    Node temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    Node head = NULL;

    printf("Linked List Operations\n");
    printf("1. Add Node\n");
    printf("2. Add Node at End\n");
    printf("3. Insert Node at Position\n");
    printf("4. Remove Node\n");
    printf("5. Remove Node at End\n");
    printf("6. Remove Node at Position\n");
    printf("7. Remove Node by Value\n");
    printf("8. Display Linked List\n");
    printf("9. Exit\n");

    while (1) {
        int choice;
        int value;
        int position;

        printf("\nEnter a choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter the value to be entered: ");
                scanf("%d", &value);

                head = insert(head, value);
                break;

            case 2:
                printf("Enter the value to be entered: ");
                scanf("%d", &value);

                head = insert_at_end(head, value);
                break;

            case 3:
                printf("Enter the value: ");
                scanf("%d", &value);

                printf("Enter the position: ");
                scanf("%d", &position);

                head = insert_at_position(head, value, position);
                break;

            case 4:
                head = remove_node(head);
                break;

            case 5:
                head = remove_at_end(head);
                break;

            case 6:
                printf("Enter the position to remove: ");
                scanf("%d", &position);

                head = remove_at_position(head, position);
                break;

            case 7:
                printf("Enter the value to remove: ");
                scanf("%d", &value);

                head = remove_by_value(head, value);
                break;

            case 8:
                display(head);
                break;

            case 9:
                free_list(head);
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid option entered.\n");
        }
    }

    return 0;
}