#ifndef MEDICALCENTER_MEDICAL_CENTER_H
#define MEDICALCENTER_MEDICAL_CENTER_H

#include <stdbool.h>
#include "patient.h"

/**
 * Egy struktúra, amely egy orvosi központot reprezentál.
 * @param capacity - a központ kapacitása (hány beteget tud fogadni)
 * @param front - a sor elejének indexe
 * @param rear - a sor végének indexe
 * @param patients - pointer a betegek tömbjére
 */
typedef struct {
    int capacity;
    int front;
    int rear;
    Patient_t *patients;
} MedicalCenter;

/**
 * Létrehozza az orvosi központ adatstruktúrát, memóriát foglal a betegek számára.
 * @param capacity - a központ kapacitása
 * @param medicalCenter - pointer az orvosi központ struktúrájához
 */
void createMedicalCenter(int capacity, MedicalCenter *medicalCenter);

/**
 * Felszabadítja a betegek tömbjéhez lefoglalt memóriát.
 * @param medicalCenter - pointer az orvosi központ struktúrájához
 */
void destroyMedicalCenter(MedicalCenter* medicalCenter);

/**
 * Ellenőrzi, hogy az orvosi központ tele van-e.
 * @param medicalCenter - az orvosi központ struktúrája
 * @return igaz, ha tele van, hamis egyébként
 */
bool isFull(MedicalCenter medicalCenter);

/**
 * Ellenőrzi, hogy az orvosi központ üres-e.
 * @param medicalCenter - az orvosi központ struktúrája
 * @return igaz, ha üres, hamis egyébként
 */
bool isEmpty(MedicalCenter medicalCenter);

/**
 * Új beteget ad a sor végéhez.
 * @param medicalCenter - pointer az orvosi központ struktúrájához
 * @param newPatient - az új beteg adatai
 */
void enqueue(MedicalCenter* medicalCenter, Patient_t newPatient);

/**
 * Eltávolítja a sor elején lévő beteget.
 * @param medicalCenter - pointer az orvosi központ struktúrájához
 * @return a törölt beteg adatai
 */
Patient_t dequeue(MedicalCenter* medicalCenter);

/**
 * Kiírja az orvosi központ összes betegének adatait.
 * @param medicalCenter - az orvosi központ struktúrája
 */
void display(MedicalCenter medicalCenter);

/**
 * Megkeresi egy beteg adatait a TAJ-szám alapján.
 * @param medicalCenter - az orvosi központ struktúrája
 * @param cnp - a beteg TAJ-száma (karakterlánc)
 * @return a beteg pozíciója, ha megtalálja, -1 egyébként
 */
int findPatient(MedicalCenter medicalCenter, char *cnp);

#endif
