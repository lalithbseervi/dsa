#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int product_id;
    struct Node *prev;
    struct Node *next;
} Node;

Node *insert_at_end(Node *head, int product_id) {
    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return head;

    new_node->product_id = product_id;
    new_node->prev = NULL;
    new_node->next = NULL;

    if (head == NULL)
        return new_node;

    Node *temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = new_node;
    new_node->prev = temp;

    return head;
}

Node *find_product(Node *head, int product_id) {
    while (head != NULL) {
        if (head->product_id == product_id)
            return head;

        head = head->next;
    }

    return NULL;
}

void traverse_forward(Node *current) {
    printf("Forward: ");

    while (current != NULL) {
        printf("%d ", current->product_id);
        current = current->next;
    }

    printf("\n");
}

void traverse_backward(Node *current) {
    while (current->next != NULL)
        current = current->next;

    printf("Backward: ");

    while (current != NULL) {
        printf("%d ", current->product_id);
        current = current->prev;
    }

    printf("\n");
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
    Node *current;
    int n, product_id, start_id;

    printf("Enter the number of products: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter product ID: ");
        scanf("%d", &product_id);

        head = insert_at_end(head, product_id);
    }

    printf("Enter the product ID to start from: ");
    scanf("%d", &start_id);

    current = find_product(head, start_id);

    if (current == NULL) {
        printf("Product not found.\n");
    } else {
        traverse_forward(current);
        traverse_backward(current);
    }

    free_list(head);

    return 0;
}
