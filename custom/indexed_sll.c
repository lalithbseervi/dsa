#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} *Node;

Node* addresses = NULL;
size_t count = 0;
size_t capacity = 2;

int initialize_index(void) {
    addresses = malloc(capacity * sizeof *addresses);

    if (addresses == NULL) {
        printf("Failed to allocate index array.\n");
        return 0;
    }

    return 1;
}

int ensure_capacity(void) {
    if (count < capacity)
        return 1;

    size_t new_capacity = capacity * 2;

    Node* new_addresses = realloc(addresses, new_capacity * sizeof *addresses);

    if (new_addresses == NULL) {
        printf("Failed to resize index array.\n");
        return 0;
    }

    addresses = new_addresses;
    capacity = new_capacity;

    return 1;
}

Node create_node(int data) {
    if (!ensure_capacity())
        return NULL;

    Node new_node = malloc(sizeof *new_node);

    if (new_node == NULL) {
        printf("Failed to create new node.\n");
        return NULL;
    }

    new_node->data = data;
    new_node->next = NULL;

    return new_node;
}

void rebuild_index(Node head) {
    count = 0;

    while (head != NULL) {
        addresses[count++] = head;
        head = head->next;
    }
}

/* Insert at the beginning */
Node insert(Node head, int data) {
    Node new_node = create_node(data);

    if (new_node == NULL)
        return head;

    new_node->next = head;
    head = new_node;

    rebuild_index(head);

    return head;
}

Node insert_at_end(Node head, int data) {
    Node new_node = create_node(data);

    if (new_node == NULL)
        return head;

    if (head == NULL) {
        head = new_node;
    } else {
        Node temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = new_node;
    }

    rebuild_index(head);

    return head;
}

Node insert_at_position(Node head, int data, int position) {
    if (position < 1 || (size_t)position > count + 1) {
        printf("Invalid position.\n");
        return head;
    }

    Node new_node = create_node(data);

    if (new_node == NULL)
        return head;

    if (position == 1) {
        new_node->next = head;
        head = new_node;
    } else {
        Node temp = head;

        for (int i = 1; i < position - 1; i++)
            temp = temp->next;

        new_node->next = temp->next;
        temp->next = new_node;
    }

    rebuild_index(head);

    return head;
}

Node remove_node(Node head) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return NULL;
    }

    Node temp = head;
    head = head->next;

    free(temp);

    rebuild_index(head);

    return head;
}

Node remove_at_end(Node head) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return NULL;
    }

    if (head->next == NULL) {
        free(head);
        head = NULL;
    } else {
        Node temp = head;

        while (temp->next->next != NULL)
            temp = temp->next;

        free(temp->next);
        temp->next = NULL;
    }

    rebuild_index(head);

    return head;
}

Node remove_at_position(Node head, int position) {
    if (position < 1 || (size_t)position > count) {
        printf("Invalid position.\n");
        return head;
    }

    if (position == 1)
        return remove_node(head);

    Node temp = head;

    for (int i = 1; i < position - 1; i++)
        temp = temp->next;

    Node node_to_delete = temp->next;

    temp->next = node_to_delete->next;

    free(node_to_delete);

    rebuild_index(head);

    return head;
}

Node remove_by_value(Node head, int value) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return NULL;
    }

    if (head->data == value)
        return remove_node(head);

    Node temp = head;

    while (temp->next != NULL && temp->next->data != value)
        temp = temp->next;

    if (temp->next == NULL) {
        printf("Value %d not found.\n", value);
        return head;
    }

    Node node_to_delete = temp->next;

    temp->next = node_to_delete->next;

    free(node_to_delete);

    rebuild_index(head);

    return head;
}

Node get_node(size_t index) {
    if (index >= count)
        return NULL;

    return addresses[index];
}

/* Display the linked list */
void display(Node head) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return;
    }

    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }

    printf("NULL\n");
}

void display_index(void) {
    printf("\nIndex array:\n");

    for (size_t i = 0; i < count; i++) {
        printf("addresses[%zu] -> data: %d, address: %p\n",
               i,
               addresses[i]->data,
               (void *)addresses[i]);
    }
}

/* Free all nodes */
void free_list(Node head) {
    while (head != NULL) {
        Node temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    if (!initialize_index())
        return EXIT_FAILURE;

    Node head = NULL;

    head = insert_at_end(head, 10);
    head = insert_at_end(head, 20);
    head = insert_at_end(head, 30);
    head = insert_at_end(head, 40);

    display(head);
    display_index();

    printf("\nAccessing nodes by index:\n");

    Node second = get_node(1);

    if (second != NULL)
        printf("Second node: %d\n", second->data);

    Node fourth = get_node(3);

    if (fourth != NULL)
        printf("Fourth node: %d\n", fourth->data);

    printf("\nRemoving the second node...\n");

    head = remove_at_position(head, 2);

    display(head);
    display_index();

    free_list(head);
    free(addresses);

    return EXIT_SUCCESS;
}
