#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    int roll_no;
    char name[128];
    
    void (*display) (void);
} *StudentPtr;

StudentPtr create_student(int roll_no, char* name) {
    StudentPtr s = malloc(sizeof(struct Student));

    s->roll_no = roll_no;
    
    strcpy(s->name, name);

    return s;
}

void display(StudentPtr s) {
    printf("Student Name: %s", s->name);
    printf("Student Roll Number: %d\n", s->roll_no);
}

void main() {
    StudentPtr s = create_student(1, "name");
    s->display();
}