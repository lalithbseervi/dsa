#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int roll;
    char name[20];
    struct Node *next;
};

struct Node *head = NULL;

void insertFront(int roll, char name[]) {
    struct Node *newnode = malloc(sizeof(struct Node));
    newnode->roll = roll;
    strcpy(newnode->name, name);
    newnode->next = head;
    head = newnode;
}

void insertRear(int roll, char name[]) {
    struct Node *newnode = malloc(sizeof(struct Node));
    newnode->roll = roll;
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

void insertMiddle(int roll, char name[]) {
    struct Node *newnode = malloc(sizeof(struct Node));
    newnode->roll = roll;
    strcpy(newnode->name, name);

    struct Node *temp = head;

    while (temp->next != NULL && temp->next->roll < roll)
        temp = temp->next;

    newnode->next = temp->next;
    temp->next = newnode;
}

void display() {
    struct Node *temp = head;

    while (temp != NULL) {
        printf("%d (%s) -> ", temp->roll, temp->name);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    insertRear(101, "Amit");
    insertRear(105, "Ravi");
    insertRear(110, "Priya");

    insertRear(115, "Rahul");
    insertFront(100, "Anu");
    insertMiddle(104, "Kiran");

    printf("Final waiting list:\n");
    display();

    return 0;
}