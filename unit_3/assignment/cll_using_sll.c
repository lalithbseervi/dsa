#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

void insertBegin(int x) {
    struct Node *n = malloc(sizeof(struct Node));
    n->data = x;

    if (head == NULL) {
        head = n;
        n->next = head;
        return;
    }

    struct Node *t = head;
    while (t->next != head)
        t = t->next;

    n->next = head;
    t->next = n;
    head = n;
}

void insertEnd(int x) {
    struct Node *n = malloc(sizeof(struct Node));
    n->data = x;

    if (head == NULL) {
        head = n;
        n->next = head;
        return;
    }

    struct Node *t = head;
    while (t->next != head)
        t = t->next;

    t->next = n;
    n->next = head;
}

void deleteBegin() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *t = head;

    if (head->next == head)
        head = NULL;
    else {
        struct Node *last = head;
        while (last->next != head)
            last = last->next;

        head = head->next;
        last->next = head;
    }

    free(t);
    printf("Deleted successfully\n");
}

void deleteEnd() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *t = head;

    if (head->next == head) {
        head = NULL;
        free(t);
        return;
    }

    while (t->next->next != head)
        t = t->next;

    free(t->next);
    t->next = head;

    printf("Deleted successfully\n");
}

void search(int x) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *t = head;
    int pos = 1;

    do {
        if (t->data == x) {
            printf("Found at position %d\n", pos);
            return;
        }

        t = t->next;
        pos++;
    } while (t != head);

    printf("Not found\n");
}

void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *t = head;

    do {
        printf("%d -> ", t->data);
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
        printf("\n5.Search");
        printf("\n6.Display");
        printf("\n7.Exit");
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
                printf("Enter value: ");
                scanf("%d", &x);
                search(x);
                break;

            case 6:
                display();
                break;

            case 7:
                printf("Program terminated.");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
