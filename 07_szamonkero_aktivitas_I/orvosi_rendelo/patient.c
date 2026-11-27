#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "patient.h"
#include "constants.h"

/* Egy páciens kiírása tetszőleges (már megnyitott) kimenetre. */
static void writePatient(FILE *fout, Patient_t patient) {
    fprintf(fout, "%s:\n", patient.name);
    fprintf(fout, "\t- CNP: %s\n", patient.CNP);
    fprintf(fout, "\t- Date of birth: %i/%02i/%02i\n", patient.birthDate.year,
            patient.birthDate.month, patient.birthDate.day);
    fprintf(fout, "\t- Disease: %s\n", getDiseaseDescription(patient.disease));
}

/* Összehasonlít két pácienst név alapján (qsort-hoz). */
static int compareByName(const void *a, const void *b) {
    const Patient_t *aPatient = (const Patient_t *) a;
    const Patient_t *bPatient = (const Patient_t *) b;
    return strcmp(aPatient->name, bPatient->name);
}

/* Összehasonlít két pácienst születési dátum (év, hónap, nap) alapján (qsort-hoz). */
static int compareByAge(const void *a, const void *b) {
    const Patient_t *aPatient = (const Patient_t *) a;
    const Patient_t *bPatient = (const Patient_t *) b;
    if (aPatient->birthDate.year == bPatient->birthDate.year) {
        if (aPatient->birthDate.month == bPatient->birthDate.month) {
            return aPatient->birthDate.day - bPatient->birthDate.day;
        }
        return aPatient->birthDate.month - bPatient->birthDate.month;
    }
    return aPatient->birthDate.year - bPatient->birthDate.year;
}

char *getDiseaseDescription(enum Disease type) {
    switch (type) {
        case INFLUENZA:
            return "INFLUENZA";
        case DIABETES:
            return "DIABETES";
        case CANCER:
            return "CANCER";
        case HYPERTENSION:
            return "HYPERTENSION";
        case ASTHMA:
            return "ASTHMA";
        case HEPATITIS:
            return "HEPATITIS";
        case DEPRESSION:
            return "DEPRESSION";
        case MIGRAINES:
            return "MIGRAINES";
        case ANEMIA:
            return "ANEMIA";
        case OBESITY:
            return "OBESITY";
        case ALLERGIES:
            return "ALLERGIES";
        default:
            return "UNDEFINED";
    }
}

int readPatientDetails(Patient_t *pPatient, FILE *fin) {
    int disease;
    if (fscanf(fin, " %39[^\n]", pPatient->name) != 1) return 0;
    if (fscanf(fin, "%13s", pPatient->CNP) != 1) return 0;
    if (fscanf(fin, "%i%i%i", &pPatient->birthDate.year, &pPatient->birthDate.month,
               &pPatient->birthDate.day) != 3) return 0;
    if (fscanf(fin, "%i", &disease) != 1) return 0;
    if (disease < INFLUENZA || disease > ALLERGIES) return 0;
    pPatient->disease = (enum Disease) disease;
    return 1;
}

void printPatient(Patient_t patient) {
    writePatient(stdout, patient);
}

void allocateMemoryForPatients(Patient_t **dpPatients, int numberOfPatients) {
    *dpPatients = (Patient_t *) malloc(numberOfPatients * sizeof(Patient_t));
    if (!(*dpPatients)) {
        printf(MEMORY_ALLOCATION_ERROR_MESSAGE);
        exit(MEMORY_ALLOCATION_ERROR_CODE);
    }
}

void readAllPatientsDetails(Patient_t **dpPatients, int *pNumberOfPatients, const char *input) {
    /* "CON" = konzol (stdin); Linuxon a freopen("CON") egy CON nevű fájlt nyitna meg */
    FILE *fin = strcmp(input, CONSOLE) == 0 ? stdin : fopen(input, "r");
    if (!fin) {
        printf(FILE_OPENING_ERROR_MESSAGE);
        exit(FILE_OPENING_ERROR_CODE);
    }
    if (fscanf(fin, "%i", pNumberOfPatients) != 1 || *pNumberOfPatients <= 0) {
        if (fin != stdin) fclose(fin);
        printf(FILE_READING_ERROR_MESSAGE);
        exit(FILE_READING_ERROR_CODE);
    }
    allocateMemoryForPatients(dpPatients, *pNumberOfPatients);
    for (int i = 0; i < *pNumberOfPatients; ++i) {
        if (!readPatientDetails((*dpPatients) + i, fin)) {
            deallocateMemoryForPatients(dpPatients);
            if (fin != stdin) fclose(fin);
            printf(FILE_READING_ERROR_MESSAGE);
            exit(FILE_READING_ERROR_CODE);
        }
    }
    if (fin != stdin) fclose(fin);
}

void printAllPatients(Patient_t *pPatients, int numberOfPatients, const char *destination) {
    FILE *fout = strcmp(destination, CONSOLE) == 0 ? stdout : fopen(destination, "w");
    if (!fout) {
        printf(FILE_OPENING_ERROR_MESSAGE);
        exit(FILE_OPENING_ERROR_CODE);
    }
    for (int i = 0; i < numberOfPatients; ++i) {
        writePatient(fout, pPatients[i]);
    }
    if (fout != stdout) fclose(fout);
}

int getNumberOfPatientsByDisease(Patient_t *pPatients, int numberOfPatients, enum Disease disease) {
    int counter = 0;
    for (int i = 0; i < numberOfPatients; ++i) {
        if (pPatients[i].disease == disease) {
            counter++;
        }
    }
    return counter;
}

void *findPatientByCNP(Patient_t *pPatients, int numberOfPatients, const char *cnp) {
    for (int i = 0; i < numberOfPatients; ++i) {
        if (strcmp(pPatients[i].CNP, cnp) == 0) {
            return pPatients + i;
        }
    }
    return NULL;
}

void sortPatientsByName(Patient_t *pPatients, int numberOfPatients) {
    qsort(pPatients, numberOfPatients, sizeof(Patient_t), compareByName);
}

void sortPatientsByAge(Patient_t *pPatients, int numberOfPatients) {
    qsort(pPatients, numberOfPatients, sizeof(Patient_t), compareByAge);
}

void deallocateMemoryForPatients(Patient_t **dpPatients) {
    free(*dpPatients);
    *dpPatients = NULL;
}
