#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee {
    int id;
    char name[30];
    struct Employee *prev, *next;
};

struct Employee *head = NULL;

void insert(int id, char name[]) {
    struct Employee *n = malloc(sizeof(struct Employee));

    n->id = id;
    strcpy(n->name, name);
    n->prev = NULL;
    n->next = head;

    if (head != NULL)
        head->prev = n;

    head = n;
}

void deleteEmployee(int id) {
    struct Employee *t = head;

    while (t != NULL && t->id != id)
        t = t->next;

    if (t == NULL) {
        printf("Employee not found\n");
        return;
    }

    if (t->prev != NULL)
        t->prev->next = t->next;
    else
        head = t->next;

    if (t->next != NULL)
        t->next->prev = t->prev;

    printf("Deleted employee: %s\n", t->name);
    free(t);
}

void display() {
    struct Employee *t = head;

    if (t == NULL) {
        printf("List is empty\n");
        return;
    }

    while (t != NULL) {
        printf("ID: %d  Name: %s\n", t->id, t->name);
        t = t->next;
    }
}

int main() {
    int ch, id;
    char name[30];

    while (1) {
        printf("\n1.Insert");
        printf("\n2.Delete Employee");
        printf("\n3.Display");
        printf("\n4.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter employee ID: ");
                scanf("%d", &id);

                printf("Enter employee name: ");
                scanf(" %29[^\n]", name);

                insert(id, name);
                break;

            case 2:
                printf("Enter employee ID to delete: ");
                scanf("%d", &id);
                deleteEmployee(id);
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
