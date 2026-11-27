#ifndef MEDICALCENTER_PATIENT_H
#define MEDICALCENTER_PATIENT_H

#include <stdio.h>

/**
 * A betegségek típusainak felsorolása.
 */
enum Disease {INFLUENZA, DIABETES, CANCER,
    HYPERTENSION, ASTHMA, HEPATITIS, DEPRESSION, MIGRAINES,
    ANEMIA, OBESITY, ALLERGIES};

/**
 * Egy dátumot reprezentáló struktúra: év, hónap és nap.
 */
typedef struct {
    int year, month, day;
}Date_t;

/**
 * Egy pácienst reprezentáló struktúra.
 * Tartalmazza a nevet, a TAJ-számot (CNP), a születési dátumot és a betegséget.
 */
typedef struct {
    char name[40];
    char CNP[14];
    Date_t birthDate;
    enum Disease disease;
}Patient_t;

/**
 * Visszaadja a betegség szöveges reprezentációját.
 * @param type - a betegség típusa
 * @return - a betegség megnevezése karakterláncként
 */
char* getDiseaseDescription(enum Disease type);

/**
 * Beolvassa egy páciens adatait egy megnyitott bemenetről.
 * A pácienst referencia szerint kell átadni.
 * @param pPatient - pointer egy páciens struktúrára
 * @param fin - a bemenet (stdin vagy egy megnyitott fájl)
 * @return - 1, ha sikerült a beolvasás, 0 egyébként
 */
int readPatientDetails(Patient_t *pPatient, FILE *fin);

/**
 * Kiírja egy páciens összes adatát a konzolra.
 * @param patient - a páciens adatai
 */
void printPatient(Patient_t patient);

/**
 * Memóriát foglal egy pácienseket tartalmazó tömb számára.
 * A tömb referencia szerint kerül átadásra.
 * @param dpPatients - duplán pointerezett páciens tömb
 * @param numberOfPatients - a páciensek száma
 */
void allocateMemoryForPatients(Patient_t **dpPatients, int numberOfPatients);

/**
 * Beolvassa az összes páciens adatait egy bemeneti forrásból.
 * Meghívja az @allocateMemoryForPatients függvényt.
 * @param dpPatients - duplán pointerezett páciens tömb
 * @param pNumberOfPatients - pointer a páciensek számához
 * @param input - "CON" vagy egy fájl neve, ahonnan olvasni kell
 */
void readAllPatientsDetails(Patient_t **dpPatients, int *pNumberOfPatients, const char *input);

/**
 * Kiírja az összes páciens adatait egy megadott célhelyre.
 * @param pPatients - pointer a páciens tömb kezdőcímére
 * @param numberOfPatients - a páciensek száma
 * @param destination - "CON" vagy egy fájl neve, ahova írni kell
 */
void printAllPatients(Patient_t *pPatients, int numberOfPatients, const char *destination);

/**
 * Megadja, hogy hány páciens szenved egy adott betegségben.
 * @param pPatients - pointer a páciens tömb kezdőcímére
 * @param numberOfPatients - a páciensek száma
 * @param disease - a keresett betegség
 * @return - az adott betegségben szenvedő páciensek száma
 */
int getNumberOfPatientsByDisease(Patient_t *pPatients, int numberOfPatients, enum Disease disease);

/**
 * Megkeresi a pácienst egy adott TAJ-szám alapján.
 * @param pPatients - pointer a páciens tömb kezdőcímére
 * @param numberOfPatients - a páciensek száma
 * @param cnp - a keresett TAJ-szám
 * @return - a páciens adataira mutató pointer, ha megtalálja, egyébként NULL
 */
void* findPatientByCNP(Patient_t *pPatients, int numberOfPatients, const char *cnp);

/**
 * Sorba rendezi a pácienseket név szerint ABC sorrendben.
 * @param pPatients - pointer a páciens tömb kezdőcímére
 * @param numberOfPatients - a páciensek száma
 */
void sortPatientsByName(Patient_t *pPatients, int numberOfPatients);

/**
 * Sorba rendezi a pácienseket születési dátum szerint (növekvő: a legidősebb elöl).
 * @param pPatients - pointer a páciens tömb kezdőcímére
 * @param numberOfPatients - a páciensek száma
 */
void sortPatientsByAge(Patient_t *pPatients, int numberOfPatients);

/**
 * Felszabadítja a páciens tömbhöz lefoglalt memóriát, és NULL-ra állítja a pointert.
 * @param dpPatients - duplán pointerezett páciens tömb
 */
void deallocateMemoryForPatients(Patient_t **dpPatients);

#endif
