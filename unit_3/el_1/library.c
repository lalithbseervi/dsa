#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int id;
    char name[20];
    struct Node *next;
};

struct Node *head = NULL;

void insertFront(int id, char name[]) {
    struct Node *newnode = malloc(sizeof(struct Node));
    newnode->id = id;
    strcpy(newnode->name, name);
    newnode->next = head;
    head = newnode;
}

void insertRear(int id, char name[]) {
    struct Node *newnode = malloc(sizeof(struct Node));
    newnode->id = id;
    strcpy(newnode->name, name);
    newnode->next = NULL;

    if (head == NULL) {
        head = newnode;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newnode;
}

void display() {
    struct Node *temp = head;

    while (temp != NULL) {
        printf("%d (%s) -> ", temp->id, temp->name);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    insertRear(201, "Amit");
    insertRear(205, "Ravi");
    insertRear(210, "Priya");

    insertRear(215, "Rahul");
    insertFront(198, "Anu");

    printf("Final waiting list:\n");
    display();

    return 0;
}