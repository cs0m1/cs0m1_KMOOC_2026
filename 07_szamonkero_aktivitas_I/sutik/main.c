#include <stdio.h>
#include <stdlib.h>
#include "constants.h"
#include "cookies.h"
#include "cookies_array.h"

int main(void) {
    /* ===== 1. rész: struktúra ===== */
    printf("=== 1. rész: két süti ===\n");
    Cookies_t first;
    readCookiesDetails(&first);                              /* billentyűzetről */
    Cookies_t second = {"Mogyoros szelet", 530, EDES};       /* értékadás deklaráláskor */

    printCookiesDetails(first);
    printCookiesDetails(second);
    if (first.calories > second.calories) {
        printf("Nagyobb kalóriatartalmú: %s\n", first.name);
    } else if (second.calories > first.calories) {
        printf("Nagyobb kalóriatartalmú: %s\n", second.name);
    } else {
        printf("Egyforma a kalóriatartalmuk: %s és %s\n", first.name, second.name);
    }

    /* ===== 2. rész: tömb ===== */
    printf("\n=== 2. rész: CookiesArray ===\n");
    CookiesArray cookies;
    createArray(6, &cookies);

    FILE *input = fopen(COOKIES_INPUT_FILE, "r");
    if (!input) {
        printf("%s: %s\n", FILE_OPENING_ERROR_MESSAGE, COOKIES_INPUT_FILE);
        deallocateArray(&cookies);
        exit(FILE_OPENING_ERROR_CODE);
    }
    Cookies_t item;
    while (readCookiesDetailsFromFile(input, &item)) {
        if (item.type == EDES) {
            insertFirst(&cookies, item);
        } else {
            insertLast(&cookies, item);
        }
    }
    fclose(input);

    printArray(cookies);

    int p;
    printf("\nPozíció (0..%d): ", cookies.size - 1);
    if (scanf("%d", &p) != 1) {
        printf("%s\n", INPUT_ERROR_MESSAGE);
        deallocateArray(&cookies);
        exit(INPUT_ERROR_CODE);
    }
    printf("\n");
    Cookies_t atP = getItemAt(cookies, p);
    if (atP.calories > 0) {
        printf("A(z) %d. pozíción levő süti: ", p);
        printCookiesDetails(atP);
    }

    Cookies_t kinder = {"Kinder Bueno", 0, EDES};            /* keresés név alapján */
    int position = search(cookies, kinder);
    if (position != -1) {
        printf("\nA Kinder Bueno szerepel a tömbben, pozíció: %d\n", position);
    } else {
        printf("\nA Kinder Bueno nem szerepel a tömbben.\n");
    }

    /* extra (nem kötelező): update kipróbálása helyes és helytelen pozícióval */
    if (position != -1) {
        Cookies_t corrected = getItemAt(cookies, position);
        corrected.calories = 117;
        if (update(&cookies, position, corrected)) {
            printf("Frissítve: ");
            printCookiesDetails(getItemAt(cookies, position));
        }
    }
    if (!update(&cookies, cookies.size, kinder)) {
        printf("(update a %d. pozícióra elutasítva, ahogy kell)\n", cookies.size);
    }

    deallocateArray(&cookies);
    return 0;
}
