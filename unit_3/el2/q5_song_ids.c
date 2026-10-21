#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int song_id;
    struct Node *next;
} Node;

Node *insert_at_end(Node *head, int song_id) {
    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return head;

    new_node->song_id = song_id;
    new_node->next = NULL;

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
        printf("%d", temp->song_id);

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
    int n, song_id;

    printf("Enter the number of songs: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter song ID: ");
        scanf("%d", &song_id);

        head = insert_at_end(head, song_id);
    }

    printf("\nPlaylist in Playing Order:\n");
    display(head);

    free_list(head);

    return 0;
}
