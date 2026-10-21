#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int product_id;
    struct Node *next;
} Node;

Node *insert_at_beginning(Node *head, int product_id) {
    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return head;

    new_node->product_id = product_id;
    new_node->next = head;

    return new_node;
}

void display(Node *head) {
    Node *temp = head;

    printf("Shopping Cart: ");

    while (temp != NULL) {
        printf("%d", temp->product_id);

        if (temp->next != NULL)
            printf(" -> ");

        temp = temp->next;
    }

    printf(" -> NULL\n");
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
    int n, product_id;

    printf("Enter the number of products: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter product ID: ");
        scanf("%d", &product_id);

        head = insert_at_beginning(head, product_id);

        display(head);
    }

    free_list(head);

    return 0;
}
