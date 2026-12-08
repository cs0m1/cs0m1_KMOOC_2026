#ifndef COOKIES_COOKIES_ARRAY_H
#define COOKIES_COOKIES_ARRAY_H

#include <stdbool.h>
#include "cookies.h"

/**
 * Egy struktúra, amely sütiket tartalmazó dinamikus tömböt reprezentál.
 * @param capacity - a tömb kapacitása
 * @param size - a tömb aktuális mérete (hány elem van benne)
 * @param elements - pointer a tömb elemeire
 */
typedef struct {
    int capacity;
    int size;
    Cookies_t *elements;
} CookiesArray;

/**
 * Memóriát foglal egy tömb számára egy adott kapacitással.
 * @param capacity - a tömb kapacitása
 * @param pArray - pointer a tömb struktúrájához
 */
void createArray(int capacity, CookiesArray * pArray);

/**
 * Kiírja a tömb összes elemét.
 * @param array - a tömb struktúrája
 */
void printArray(CookiesArray array);

/**
 * Ellenőrzi, hogy a tömb tele van-e.
 * @param array - a tömb struktúrája
 * @return igaz, ha tele van, hamis egyébként
 */
bool isFull(CookiesArray array);

/**
 * Ellenőrzi, hogy a tömb üres-e.
 * @param array - a tömb struktúrája
 * @return igaz, ha üres, hamis egyébként
 */
bool isEmpty(CookiesArray array);

/**
 * Visszaadja a megadott pozíción lévő sütit.
 * @param array - a tömb struktúrája
 * @param position - az elem pozíciója
 * @return a süti
 */
Cookies_t getItemAt(CookiesArray array, int position);

/**
 * Beszúr egy sütit a tömb elejére.
 * @param pArray - pointer a tömb struktúrájához
 * @param item - a beszúrandó süti
 */
void insertFirst(CookiesArray * pArray, Cookies_t item);

/**
 * Beszúr egy sütit a tömb végére.
 * @param pArray - pointer a tömb struktúrájához
 * @param item - a beszúrandó süti
 */
void insertLast(CookiesArray * pArray, Cookies_t item);

/**
 * Keres egy sütit a tömbben név alapján.
 * @param pArray - a tömb struktúrája
 * @param item - a keresendő süti
 * @return az első előfordulás pozíciója, -1, ha nem található
 */
int search(CookiesArray pArray, Cookies_t item);

/**
 * Frissíti az adott pozíción lévő sütit.
 * @param pArray - pointer a tömb struktúrájához
 * @param position - a pozíció
 * @param newItem - az új süti
 * @return igaz, ha a frissítés sikeres, hamis egyébként
 */
bool update(CookiesArray* pArray, int position, Cookies_t newItem);

/**
 * Felszabadítja a tömb számára lefoglalt memóriát.
 * @param pArray - pointer a tömb struktúrájához
 */
void deallocateArray(CookiesArray *pArray);

#endif
