#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Employee {
    int id;
    char name[50];
    struct Employee *prev;
    struct Employee *next;
} Employee;

Employee *insert_at_end(Employee *head, int id, const char *name) {
    Employee *new_node = malloc(sizeof(Employee));

    if (new_node == NULL)
        return head;

    new_node->id = id;
    strcpy(new_node->name, name);
    new_node->prev = NULL;
    new_node->next = NULL;

    if (head == NULL)
        return new_node;

    Employee *temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = new_node;
    new_node->prev = temp;

    return head;
}

Employee *delete_employee(Employee *head, int id) {
    Employee *temp = head;

    while (temp != NULL && temp->id != id)
        temp = temp->next;

    if (temp == NULL) {
        printf("Employee ID %d not found.\n", id);
        return head;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);

    printf("Employee deleted successfully.\n");

    return head;
}

void display(Employee *head) {
    while (head != NULL) {
        printf("Employee ID: %d, Name: %s\n",
               head->id, head->name);

        head = head->next;
    }
}

void free_list(Employee *head) {
    Employee *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    Employee *head = NULL;
    int n, id, delete_id;
    char name[50];

    printf("Enter the number of employees: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter employee ID: ");
        scanf("%d", &id);

        printf("Enter employee name: ");
        scanf(" %49[^\n]", name);

        head = insert_at_end(head, id, name);
    }

    printf("\nEmployee Records:\n");
    display(head);

    printf("\nEnter employee ID to delete: ");
    scanf("%d", &delete_id);

    head = delete_employee(head, delete_id);

    printf("\nUpdated Employee Records:\n");
    display(head);

    free_list(head);

    return 0;
}
