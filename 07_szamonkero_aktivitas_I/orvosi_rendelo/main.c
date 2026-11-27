/*
 * Rendelő gyakorlat: a rendelőbe érkező betegek kiszolgálása sorral (körkörös tömb).
 *
 * Használat:  ./rendelo [bemenet]
 *   bemenet: fájlnév (alapértelmezés: patients.txt) vagy "CON" (konzol / stdin)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "constants.h"
#include "patient.h"
#include "medical_center.h"

#define CAPACITY 3            /* ennyi beteg fér el a váróban */
#define ARRIVALS_PER_ROUND 2  /* körönként ennyi beteg érkezik, az orvos egyet lát el */

/* Rövid, egysoros kiírás a sor állapotáról (front/rear indexekkel). */
static void printQueueLine(MedicalCenter medicalCenter) {
    printf("  queue [front=%d, rear=%d]:", medicalCenter.front, medicalCenter.rear);
    if (isEmpty(medicalCenter)) {
        printf(" (empty)\n");
        return;
    }
    int i = medicalCenter.front;
    while (1) {
        printf(" %s@%d", medicalCenter.patients[i].name, i);
        if (i == medicalCenter.rear) break;
        i = (i + 1) % medicalCenter.capacity;
    }
    printf("%s\n", isFull(medicalCenter) ? "  (FULL)" : "");
}

/* Üres rendelő: minden műveletnek üres esetben is helyesen kell viselkednie. */
static void testEmptyCenter(void) {
    MedicalCenter center;
    printf("\n=== 2. Empty medical center (capacity %d) ===\n", CAPACITY);
    createMedicalCenter(CAPACITY, &center);
    printf("isEmpty: %s, isFull: %s\n", isEmpty(center) ? "true" : "false",
           isFull(center) ? "true" : "false");
    printf("display(): ");
    display(center);
    printf("dequeue(): ");
    dequeue(&center);
    printf("findPatient(): ");
    printf("-> %d\n", findPatient(center, "038416723"));
    destroyMedicalCenter(&center);
}

/* A nap szimulációja: a betegek a fájl sorrendjében érkeznek, az orvos érkezési sorrendben lát el. */
static void simulateDay(Patient_t *patients, int numberOfPatients) {
    MedicalCenter center;
    int next = 0;          /* a következő érkező beteg indexe a fájlból beolvasott tömbben */
    int round = 1;
    int fullShown = 0;     /* display() egyszer, amikor először telik meg a váró */

    printf("\n=== 3. Simulation: capacity %d, %d arrivals and 1 service per round ===\n",
           CAPACITY, ARRIVALS_PER_ROUND);
    createMedicalCenter(CAPACITY, &center);

    while (next < numberOfPatients || !isEmpty(center)) {
        printf("Round %d\n", round);
        for (int k = 0; k < ARRIVALS_PER_ROUND && next < numberOfPatients; ++k) {
            if (isFull(center)) {
                printf("  arrives: %s -> ", patients[next].name);
                enqueue(&center, patients[next]);   /* tele: az enqueue kiírja a FULL_MESSAGE-et */
                printf("  %s waits outside until the next round\n", patients[next].name);
                break;
            }
            printf("  arrives: %s\n", patients[next].name);
            enqueue(&center, patients[next]);
            next++;
        }
        printQueueLine(center);
        if (isFull(center) && !fullShown) {
            display(center);
            fullShown = 1;
        }
        Patient_t served = dequeue(&center);
        printf("  served:  %s (%s)\n", served.name, getDiseaseDescription(served.disease));
        round++;
    }
    printQueueLine(center);
    printf("display(): ");
    display(center);
    destroyMedicalCenter(&center);
}

/* Keresés TAJ-szám alapján, körbefordult sorban és egyelemű sorban is. */
static void testSearch(Patient_t *patients, int numberOfPatients) {
    MedicalCenter center;
    if (numberOfPatients < 5) {
        printf("testSearch needs at least 5 patients\n");
        return;
    }
    printf("\n=== 4. findPatient in a wrapped queue ===\n");
    createMedicalCenter(CAPACITY, &center);
    for (int i = 0; i < 3; ++i) enqueue(&center, patients[i]);
    dequeue(&center);
    dequeue(&center);
    enqueue(&center, patients[3]);
    enqueue(&center, patients[4]);
    printQueueLine(center);
    printf("findPatient(%s, %s) -> %d\n", patients[4].CNP, patients[4].name,
           findPatient(center, patients[4].CNP));
    printf("findPatient(%s, %s) -> %d\n", patients[2].CNP, patients[2].name,
           findPatient(center, patients[2].CNP));
    printf("findPatient(%s, %s) -> %d\n", patients[0].CNP, patients[0].name,
           findPatient(center, patients[0].CNP));
    dequeue(&center);
    dequeue(&center);
    printQueueLine(center);
    printf("findPatient(%s, %s) -> %d   (single patient)\n", patients[4].CNP, patients[4].name,
           findPatient(center, patients[4].CNP));
    destroyMedicalCenter(&center);
}

/* A páciens-műveletek tesztje a beolvasott tömbön (a diákos gyakorlat mintájára). */
static void testPatientOperations(Patient_t *patients, int numberOfPatients) {
    printf("\n=== 5. Patient operations ===\n");
    printf("Patients by disease:");
    for (int d = INFLUENZA; d <= ALLERGIES; ++d) {
        int count = getNumberOfPatientsByDisease(patients, numberOfPatients, (enum Disease) d);
        if (count > 0) {
            printf(" %s=%d", getDiseaseDescription((enum Disease) d), count);
        }
    }
    printf("\n");

    Patient_t *found = (Patient_t *) findPatientByCNP(patients, numberOfPatients, "061238845");
    printf("findPatientByCNP(061238845): ");
    if (found) {
        printPatient(*found);
    } else {
        printf("not found\n");
    }
    found = (Patient_t *) findPatientByCNP(patients, numberOfPatients, "000000000");
    printf("findPatientByCNP(000000000): %s\n", found ? found->name : "not found");

    sortPatientsByName(patients, numberOfPatients);
    printf("Sorted by name:");
    for (int i = 0; i < numberOfPatients; ++i) printf(" %s;", patients[i].name);
    printf("\n");

    sortPatientsByAge(patients, numberOfPatients);
    printf("Sorted by age (oldest first):");
    for (int i = 0; i < numberOfPatients; ++i) printf(" %s;", patients[i].name);
    printf("\n");
    printAllPatients(patients, numberOfPatients, "patients_by_age.txt");
    printf("printAllPatients -> patients_by_age.txt written\n");
}

int main(int argc, char *argv[]) {
    const char *input = argc > 1 ? argv[1] : "patients.txt";
    Patient_t *patients = NULL;
    int numberOfPatients = 0;

    readAllPatientsDetails(&patients, &numberOfPatients, input);
    printf("=== 1. %d patients read from %s ===\n", numberOfPatients, input);
    printAllPatients(patients, numberOfPatients, CONSOLE);

    testEmptyCenter();
    simulateDay(patients, numberOfPatients);
    testSearch(patients, numberOfPatients);
    testPatientOperations(patients, numberOfPatients);

    deallocateMemoryForPatients(&patients);
    return 0;
}
