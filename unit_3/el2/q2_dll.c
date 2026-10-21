#include <stdio.h>
#include <stdlib.h>

typedef struct NodeType {
    int data;
    struct NodeType *next;
    struct NodeType *prev;
} *Node;

Node create_node(int data) {
    Node new_node = malloc(sizeof(struct NodeType));

    if (new_node == NULL) {
        printf("Failed to create new node.\n");
        return NULL;
    }

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

    return new_node;
}

Node insert(Node head, int data) {
    Node new_node = create_node(data);

    if (new_node == NULL) return head;

    new_node->next = head;

    if (head != NULL)
        head->prev = new_node;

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
    new_node->prev = temp;

    return head;
}

Node insert_at_position(Node head, int data, int position) {
    Node new_node = create_node(data);

    if (new_node == NULL) return head;

    if (position == 1) {
        new_node->next = head;

        if (head != NULL)
            head->prev = new_node;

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
    new_node->prev = temp;

    if (temp->next != NULL)
        temp->next->prev = new_node;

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

    if (head != NULL)
        head->prev = NULL;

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

    while (temp->next != NULL)
        temp = temp->next;

    temp->prev->next = NULL;
    free(temp);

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

    if (position == 1)
        return remove_node(head);

    Node temp = head;

    for (int i = 1; i < position && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL) {
        printf("Position out of range.\n");
        return head;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);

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
            printf(" <-> ");

        temp = temp->next;
    }

    printf(" <-> NULL\n");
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

    printf("Doubly Linked List Operations\n");
    printf("1. Add Node\n");
    printf("2. Add Node at End\n");
    printf("3. Insert Node at Position\n");
    printf("4. Remove Node\n");
    printf("5. Remove Node at End\n");
    printf("6. Remove Node at Position\n");
    printf("7. Display Linked List\n");
    printf("8. Exit\n");

    while (1) {
        int choice;
        int value;
        int position;

        printf("\nEnter a choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            free_list(head);
            return 1;
        }

        switch (choice) {

            case 1:
                printf("Enter the value to be entered: ");
                if (scanf("%d", &value) != 1) {
                    free_list(head);
                    return 1;
                }

                head = insert(head, value);
                break;

            case 2:
                printf("Enter the value to be entered: ");
                if (scanf("%d", &value) != 1) {
                    free_list(head);
                    return 1;
                }

                head = insert_at_end(head, value);
                break;

            case 3:
                printf("Enter the value: ");
                if (scanf("%d", &value) != 1) {
                    free_list(head);
                    return 1;
                }

                printf("Enter the position: ");
                if (scanf("%d", &position) != 1) {
                    free_list(head);
                    return 1;
                }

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
                if (scanf("%d", &position) != 1) {
                    free_list(head);
                    return 1;
                }

                head = remove_at_position(head, position);
                break;

            case 7:
                display(head);
                break;

            case 8:
                free_list(head);
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid option entered.\n");
        }
    }

    return 0;
}
