#ifndef COOKIES_COOKIES_H
#define COOKIES_COOKIES_H

#include <stdio.h>
#include <stdbool.h>

/** A süti nevének maximális hossza (a lezáró '\0' nélkül). */
#define COOKIE_NAME_MAX_LENGTH 25

/**
 * A süti típusainak felsorolása: édes vagy sós.
 */
enum Type {EDES, SOS};

/**
 * Egy sütit reprezentáló struktúra.
 * @param name - a süti neve (legtöbb 25 karakter, tartalmazhat szóközt)
 * @param calories - a süti kalóriatartalma (pozitív egész)
 * @param type - a süti típusa (EDES / SOS)
 */
typedef struct {
    char name[COOKIE_NAME_MAX_LENGTH + 1];
    int calories;
    enum Type type;
} Cookies_t;

/**
 * Visszaadja a típus szöveges reprezentációját.
 * @param type - a süti típusa
 * @return - a típus megnevezése karakterláncként ("EDES", "SOS" vagy "UNDEFINED")
 */
char* getTypeDescription(enum Type type);

/**
 * Beolvassa egy süti adatait billentyűzetről (stdin), soronként egy mezőt:
 * név (szóközökkel is), kalória (pozitív egész), típus (EDES/SOS vagy 0/1).
 * Hibás kalória vagy típus esetén újra kéri az adatot.
 * A sütit referencia szerint kell átadni.
 * @param pCookies - pointer egy süti struktúrára
 */
void readCookiesDetails(Cookies_t *pCookies);

/**
 * Beolvassa a következő süti adatait egy megnyitott állományból
 * (ugyanaz a formátum, mint billentyűzetről; az üres sorokat átugorja).
 * Hibás rekordot hibaüzenettel átugor.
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
