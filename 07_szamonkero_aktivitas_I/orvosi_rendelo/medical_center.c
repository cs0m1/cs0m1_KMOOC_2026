#include <stdlib.h>
#include <stdio.h>
#include "constants.h"
#include <string.h>
#include "medical_center.h"

void createMedicalCenter(int capacity, MedicalCenter* medicalCenter) {
    medicalCenter->capacity = capacity;
    medicalCenter->front = medicalCenter->rear = -1;
    medicalCenter->patients = (Patient_t*) calloc(medicalCenter->capacity, sizeof (Patient_t));
    if(!medicalCenter->patients) {
        printf(MEMORY_ALLOCATION_ERROR_MESSAGE);
        exit(MEMORY_ALLOCATION_ERROR_CODE);
    }
}

void destroyMedicalCenter(MedicalCenter* medicalCenter) {
    free(medicalCenter->patients);
    medicalCenter->patients = NULL;   /* javítás: ne maradjon lógó pointer */
    medicalCenter->front = medicalCenter->rear = -1;
    medicalCenter->capacity = 0;
    medicalCenter = NULL;
}

bool isFull(MedicalCenter medicalCenter) {
    /* javítás: zárójelek az && köré (-Wparentheses figyelmeztetés), a jelentés ugyanaz */
    return (medicalCenter.front == 0 && medicalCenter.rear == medicalCenter.capacity-1)
    || medicalCenter.rear == medicalCenter.front-1;
}

bool isEmpty(MedicalCenter medicalCenter) {
    return medicalCenter.front == -1;
}

void enqueue(MedicalCenter* medicalCenter, Patient_t newPatient) {
    if(isFull(*medicalCenter)) {
        printf(FULL_MESSAGE);
        return;
    }
    if(isEmpty(*medicalCenter)) {
        medicalCenter->front = 0;
    }
    medicalCenter->rear = (medicalCenter->rear + 1) % medicalCenter->capacity;
    medicalCenter->patients[medicalCenter->rear] = newPatient;
}

Patient_t dequeue(MedicalCenter* medicalCenter) {
    /* javítás: üres sorból a lapban patients[-1]-et olvasnánk ki */
    if(isEmpty(*medicalCenter)) {
        Patient_t empty = {0};
        printf(EMPTY_MESSAGE);
        return empty;
    }
    Patient_t save = medicalCenter->patients[medicalCenter->front];
    if(medicalCenter->front == medicalCenter->rear)
    {
        medicalCenter->front = medicalCenter->rear = -1;
    }
    else {
        medicalCenter->front = (medicalCenter->front + 1) % medicalCenter->capacity;
    }
    return save;
}

void display(MedicalCenter medicalCenter) {
    if (isEmpty(medicalCenter)) {
        printf(EMPTY_MESSAGE);
        return;
    }
    printf("The patients are:\n");
    int i = medicalCenter.front;
    if(i != medicalCenter.rear) {
        do {
             printPatient(medicalCenter.patients[i]);
             i = (i + 1) % medicalCenter.capacity;
        } while (i != medicalCenter.rear);
    }
    printPatient(medicalCenter.patients[i]);
    printf("\n");
}

int findPatient(MedicalCenter medicalCenter, char *cnp) {
    if (isEmpty(medicalCenter)) {
        printf(EMPTY_MESSAGE);
        return -1;
    }
    int i = medicalCenter.front;
    if(i != medicalCenter.rear) {
        do {
             if(strcmp(medicalCenter.patients[i].CNP, cnp) == 0){
                 return i;
             }
             i = (i + 1) % medicalCenter.capacity;
        } while (i != medicalCenter.rear);
    }
    /* javítás: az utolsó (rear) elemet akkor is meg kell nézni, ha csak egy beteg van
       (a lapban ez az if-en belül volt, így egyelemű sorban sosem talált semmit) */
    if(strcmp(medicalCenter.patients[i].CNP, cnp) == 0){
        return i;
    }
    return -1;
}
