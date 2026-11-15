#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head = NULL;

// Create a new node
struct Node *createNode(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = newNode;
    return newNode;
}

// Insert at beginning
void insertBegin(int value)
{
    struct Node *newNode = createNode(value);
    if (head == NULL)
    {
        head = newNode;
        return;
    }
    struct Node *last = head;
    while (last->next != head)
        last = last->next;
    newNode->next = head;
    last->next = newNode;
    head = newNode;
}

// Insert at end
void insertEnd(int value)
{
    struct Node *newNode = createNode(value);
    if (head == NULL)
    {
        head = newNode;
        return;
    }
    struct Node *last = head;
    while (last->next != head)
        last = last->next;
    last->next = newNode;
    newNode->next = head;
}

// Delete from beginning
void deleteBegin()
{
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    printf("Deleted: %d\n", head->data);
    if (head->next == head)
    { // only one node
        free(head);
        head = NULL;
        return;
    }
    struct Node *last = head;
    while (last->next != head)
        last = last->next;
    struct Node *temp = head;
    head = head->next;
    last->next = head;
    free(temp);
}

// Delete from end
void deleteEnd()
{
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    if (head->next == head)
    { // only one node
        printf("Deleted: %d\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    struct Node *temp = head;
    while (temp->next->next != head) // go to the second last node
        temp = temp->next;
    printf("Deleted: %d\n", temp->next->data);
    free(temp->next);
    temp->next = head;
}

// Search for a value
void search(int value)
{
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    struct Node *temp = head;
    int pos = 1;
    do
    {
        if (temp->data == value)
        {
            printf("%d found at position %d\n", value, pos);
            return;
        }
        temp = temp->next;
        pos++;
    } while (temp != head);
    printf("%d not found in the list\n", value);
}

// Display the list
void display()
{
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    struct Node *temp = head;
    printf("List: ");
    do
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(back to head: %d)\n", head->data);
}

int main()
{
    int choice, value;

    while (1)
    {
        printf("\n--- Circular Linked List ---\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Delete from beginning\n");
        printf("4. Delete from end\n");
        printf("5. Search\n");
        printf("6. Display\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            insertBegin(value);
            break;
        case 2:
            printf("Enter value: ");
            scanf("%d", &value);
            insertEnd(value);
            break;
        case 3:
            deleteBegin();
            break;
        case 4:
            deleteEnd();
            break;
        case 5:
            printf("Enter value to search: ");
            scanf("%d", &value);
            search(value);
            break;
        case 6:
            display();
            break;
        case 7:
            return 0;
        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}