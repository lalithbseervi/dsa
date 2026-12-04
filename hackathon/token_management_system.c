#include <stdio.h> 
#define MAX 100

struct Student { 
    int token; 
    char name[100]; 
    char service[100]; 
};

struct Queue { 
    struct Student students[MAX]; 
    int front; 
    int rear; 
};

struct Queue q = {.front = -1, .rear = -1};

int tokenCounter = 0;

void enqueue(struct Student s) {
    if ((q.rear + 1) % MAX == q.front) {
        printf("\nQueue is full! Cannot add student.\n");
        return;
    }

    if (q.front == -1) {
        q.front = 0;
    }

    q.rear = (q.rear + 1) % MAX;
    q.students[q.rear] = s;

    printf("\nToken generated successfully!");
    printf("\nToken Number: %d\n", s.token);
}

void generateToken() {
    struct Student s;

    if ((q.rear + 1) % MAX == q.front) {
        printf("\nQueue is full!\n");
        return;
    }

    s.token = ++tokenCounter;

    printf("\nEnter Student Name: ");
    // [^\n] allows us to accept input until newline
    // that means using this, we can accept input that also contains whitespaces (eg. "Rahul Kumar")
    scanf(" %49[^\n]", s.name); 

    printf("Enter Requested Service: ");
    scanf(" %49[^\n]", s.service);

    enqueue(s);
}

void dequeue() {
    if (q.front == -1) {
        printf("\nQueue is empty! No students to serve.\n");
        return;
    }

    printf("\nServing Student");
    printf("\nToken Number : %d", q.students[q.front].token);
    printf("\nStudent Name : %s", q.students[q.front].name);
    printf("\nService      : %s\n", q.students[q.front].service);

    if (q.front == q.rear) {
        q.front = -1;
        q.rear = -1;
    }
    else {
        q.front = (q.front + 1) % MAX;
    }
}

void displayQueue() {
    int i;

    if (q.front == -1) {
        printf("\nQueue is empty! No students waiting.\n");
        return;
    }

    printf("%-8s %-16s %-12s\n", "Token", "Student Name", "Service");

    i = q.front;

    while (1) {
        printf("%-8d %-16s %-12s\n", q.students[i].token, q.students[i].name, q.students[i].service);

        if (i == q.rear) {
            break;
        }

        i = (i + 1) % MAX;
    }
}

void searchToken() {
    int token, i, found = 0;

    if (q.front == -1) {
        printf("\nQueue is empty! Nothing to search.\n");
        return;
    }

    printf("\nEnter Token Number to Search: ");

    if (scanf("%d", &token) != 1) {
        printf("\nInvalid input!\n");
        return;
    }

    i = q.front;

    while (1) {
        if (q.students[i].token == token) {
            printf("\nStudent Found!");
            printf("\nToken Number : %d", q.students[i].token);
            printf("\nStudent Name : %s", q.students[i].name);
            printf("\nService      : %s\n", q.students[i].service);

            found = 1;
            break;
        }

        if (i == q.rear) {
            break;
        }
        i = (i + 1) % MAX;
    }

    if (found == 0) {
        printf("\nToken Number %d not found!\n", token);
    }
}

void queueStatus() {
    int count = 0;

    if (q.front != -1) {
        count = (q.rear - q.front + MAX) % MAX + 1;
    }

    printf("\nStudents Currently Waiting: %d\n", count);
}

int main() {
    int choice;

    while (1) {
        printf("\n Campus Service Token Management System");

        printf("\n1. Generate New Token");
        printf("\n2. Serve Next Student");
        printf("\n3. Display Waiting Queue");
        printf("\n4. Search by Token Number");
        printf("\n5. View Queue Status");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                generateToken();
                break;

            case 2:
                dequeue();
                break;

            case 3:
                displayQueue();
                break;

            case 4:
                searchToken();
                break;

            case 5:
                queueStatus();
                break;

            case 6:
                printf("\nProgram terminated.\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
}
