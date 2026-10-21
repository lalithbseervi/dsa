#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int roll;
    struct Node *next;
} Node;

Node *create_node(int roll) {
    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return NULL;

    new_node->roll = roll;
    new_node->next = NULL;

    return new_node;
}

Node *insert_at_end(Node *head, int roll) {
    Node *new_node = create_node(roll);

    if (new_node == NULL)
        return head;

    if (head == NULL)
        return new_node;

    Node *temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = new_node;

    return head;
}

void display(Node *head) {
    Node *temp = head;

    while (temp != NULL) {
        printf("Roll Number: %d\n", temp->roll);
        temp = temp->next;
    }
}

void free_list(Node *head) {
    Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    Node *head = NULL;
    int n, roll;

    printf("Enter the number of students: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter roll number: ");
        scanf("%d", &roll);

        head = insert_at_end(head, roll);
    }

    printf("\nStudent Records:\n");
    display(head);

    free_list(head);

    return 0;
}
