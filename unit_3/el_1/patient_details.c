#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { 
    char id[5];
    char name[64];
} patient_data;

typedef struct Node {
    patient_data data;
    struct Node* next;
} *Node;

Node create_node(patient_data data) {
    Node new_node = malloc(sizeof(struct Node));
    if (new_node == NULL) {
        printf("Failed to allocate memory for new node.\n");
        return NULL;
    } 

    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

Node insertFront(Node head, patient_data data) {
    Node new_node = create_node(data);
    if (new_node == NULL) return NULL;

    if (head == NULL) return head = new_node;
    new_node->next = head;
    head = new_node;
    return head;
}

Node insertRear(Node head, patient_data data) {
    Node new_node = create_node(data);
    if (new_node == NULL) return NULL;

    if (head == NULL) {
        head = new_node;
        return head;
    }

    Node temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = new_node;
    return head;
}

void search(Node head, char id[]) {
    Node temp = head;
    int position = 1;

    while (temp != NULL) {
        if ((strcmp(temp->data.id, id) == 0)) {
            printf("Element found at position %d\n", position);
            return;
        }

        temp = temp->next;
        position++;
    }

    printf("Element not found\n");
}

void display(Node head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    Node temp = head;

    while (temp != NULL) {
        printf("%s (%s) -> ", temp->data.id, temp->data.name);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    Node head = NULL;

    // initial state of the linked list
    patient_data existing_patients[3] = { { "P101", "Ramesh" }, { "P102", "Ganesh" }, { "P103", "Manish" } };
    for (int i = 0; i < sizeof(existing_patients) / sizeof(patient_data); i++)
        head = insertRear(head, existing_patients[i]);

    printf("Initial state of linked list: ");
    display(head);

    int choice;
    
    char id[5], name[64];

    int position;
    while (1) {
        printf("\n----- Hospital Patient Records -----\n");
        printf("1. Insert at Front\n");
        printf("2. Insert at Rear\n");
        printf("3. Search\n");
        printf("4. Display\n");
        printf("5. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                patient_data p_data;

                printf("Enter patient ID: ");
                scanf("%s", id);

                printf("Enter Patient Name: ");
                scanf("%63s", name);

                strcpy(p_data.id, id);
                strcpy(p_data.name, name);

                head = insertFront(head, p_data);
                break;

            case 2:
                printf("Enter patient ID: ");
                scanf("%s", id);

                printf("Enter Patient Name: ");
                scanf("%63s", name);

                strcpy(p_data.id, id);
                strcpy(p_data.name, name);

                head = insertRear(head, p_data);
                break;

            case 3:
                printf("Enter Patient ID: ");
                scanf("%s", id);                
                search(head, id);
                break;

            case 4:
                display(head);
                break;

            case 5:
                printf("Program terminated.\n");
                return;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
