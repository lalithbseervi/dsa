#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev, *next;
};

struct Node *head = NULL, *tail = NULL;

void insertBegin(int x) {
    struct Node *n = malloc(sizeof(struct Node));
    n->data = x;

    if (head == NULL) {
        head = tail = n;
        n->next = n->prev = n;
        return;
    }

    n->next = head;
    n->prev = tail;
    head->prev = n;
    tail->next = n;
    head = n;
}

void insertEnd(int x) {
    struct Node *n = malloc(sizeof(struct Node));
    n->data = x;

    if (head == NULL) {
        head = tail = n;
        n->next = n->prev = n;
        return;
    }

    n->prev = tail;
    n->next = head;
    tail->next = n;
    head->prev = n;
    tail = n;
}

void deleteBegin() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *t = head;

    if (head == tail)
        head = tail = NULL;
    else {
        head = head->next;
        head->prev = tail;
        tail->next = head;
    }

    free(t);
    printf("Deleted successfully\n");
}

void deleteEnd() {
    if (tail == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *t = tail;

    if (head == tail)
        head = tail = NULL;
    else {
        tail = tail->prev;
        tail->next = head;
        head->prev = tail;
    }

    free(t);
    printf("Deleted successfully\n");
}

void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *t = head;

    do {
        printf("%d <-> ", t->data);
        t = t->next;
    } while (t != head);

    printf("(back to head)\n");
}

int main() {
    int ch, x;

    while (1) {
        printf("\n1.Insert Begin");
        printf("\n2.Insert End");
        printf("\n3.Delete Begin");
        printf("\n4.Delete End");
        printf("\n5.Display");
        printf("\n6.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);
                insertBegin(x);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &x);
                insertEnd(x);
                break;

            case 3:
                deleteBegin();
                break;

            case 4:
                deleteEnd();
                break;

            case 5:
                display();
                break;

            case 6:
                printf("Program terminated\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
