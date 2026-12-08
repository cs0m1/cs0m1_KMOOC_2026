#ifndef COOKIES_COOKIES_H
#define COOKIES_COOKIES_H

#include <stdio.h>
#include <stdbool.h>

#define COOKIE_NAME_MAX_LENGTH 25

/**
 * A süti típusainak felsorolása.
 */
enum Type {EDES, SOS};

/**
 * Egy sütit reprezentáló struktúra.
 * @param name - a süti neve
 * @param calories - a süti kalóriatartalma
 * @param type - a süti típusa
 */
typedef struct {
    char name[COOKIE_NAME_MAX_LENGTH + 1];
    int calories;
    enum Type type;
} Cookies_t;

/**
 * Visszaadja a típus szöveges reprezentációját.
 * @param type - a süti típusa
 * @return - a típus megnevezése karakterláncként
 */
char* getTypeDescription(enum Type type);

/**
 * Beolvassa egy süti adatait billentyűzetről.
 * @param pCookies - pointer egy süti struktúrára
 */
void readCookiesDetails(Cookies_t *pCookies);

/**
 * Beolvassa a következő süti adatait egy megnyitott állományból.
 * @param input - a megnyitott bemeneti állomány
 * @param pCookies - pointer egy süti struktúrára
 * @return - igaz, ha sikerült beolvasni egy sütit, hamis az állomány végén
 */
bool readCookiesDetailsFromFile(FILE *input, Cookies_t *pCookies);

/**
 * Kiírja egy süti összes adatát.
 * @param cookies - a süti adatai
 */
void printCookiesDetails(Cookies_t cookies);

#endif
