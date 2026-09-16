#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

typedef struct {
    int priority;
    char name[50];
} Patient;

typedef struct HospitalQueue {
    Patient patients[MAX];
    int size;
} *HospitalQueue;

HospitalQueue createHospitalQueue() {
    // Allocate memory for the queue struct
    HospitalQueue q = malloc(sizeof(struct HospitalQueue));
    
    q->size = 0;
    return q;
}

void addPatient(HospitalQueue q, char patientName[], int priority) {
    if (q->size == MAX) {
        printf("Queue is full! Please wait.\n");
        return;
    } 

    int i = q->size - 1;
    while(i >= 0 && q->patients[i].priority > priority) {
        q->patients[i + 1] = q->patients[i];
        i--;
    }

    strcpy(q->patients[i + 1].name, patientName);
    q->patients[i + 1].priority = priority;
    q->size++;
    
    printf("Added %s to position %d\n\n", patientName, i + 1);
}

void treatNextPatient(HospitalQueue q) {
    if (q->size == 0) {
        printf("No patients to treat\n\n");
        return;
    }

    Patient removed_patient = q->patients[0];
    
    for (int i = 1; i < q->size; i++)
        q->patients[i - 1] = q->patients[i];

    q->size--;
    printf("Treated patient %s having priority %d\n\n", removed_patient.name, removed_patient.priority);
}

int main() {
    HospitalQueue q = createHospitalQueue();

    treatNextPatient(q);

    addPatient(q, "Ramesh", 1);
    addPatient(q, "Ganesh", 2);
    addPatient(q, "Mahindra", 0);

    treatNextPatient(q);
    treatNextPatient(q);

    free(q);
    return 0;
}