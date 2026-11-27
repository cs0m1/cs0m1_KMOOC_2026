#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "cookies.h"
#include "constants.h"

/** Egy beolvasott sor maximális hossza (a túl hosszú sor maradékát eldobjuk). */
#define LINE_LENGTH 128

/**
 * Beolvassa a következő nem üres sort, a sorvége jel nélkül.
 * @return - hamis, ha elfogyott a bemenet
 */
static bool readLine(FILE *input, char *line, int size) {
    while (fgets(line, size, input)) {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] != '\n' && !feof(input)) {
            int c;                                  /* túl hosszú sor: maradék eldobása */
            while ((c = fgetc(input)) != '\n' && c != EOF) {
            }
        }
        line[strcspn(line, "\r\n")] = '\0';
        for (char *p = line; *p; ++p) {
            if (!isspace((unsigned char)*p)) {
                return true;                        /* van benne nem szóköz karakter */
            }
        }
    }
    return false;
}

/** A nevet bemásolja a struktúrába, a végéről levágja a szóközöket, legtöbb 25 karaktert tart meg. */
static void setName(Cookies_t *pCookies, const char *line) {
    size_t length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        length--;
    }
    if (length > COOKIE_NAME_MAX_LENGTH) {
        printf("Figyelem: a név túl hosszú, %d karakterre vágva.\n", COOKIE_NAME_MAX_LENGTH);
        length = COOKIE_NAME_MAX_LENGTH;
    }
    memcpy(pCookies->name, line, length);
    pCookies->name[length] = '\0';
}

/** Pozitív egész kalóriaérték feldolgozása; hamis, ha hibás. */
static bool parseCalories(const char *line, int *pCalories) {
    char rest;
    return sscanf(line, "%d %c", pCalories, &rest) == 1 && *pCalories > 0;
}

/** Típus feldolgozása: "EDES"/"SOS" (kis-nagybetű mindegy) vagy 0/1; hamis, ha hibás. */
static bool parseType(const char *line, enum Type *pType) {
    char word[16];
    if (sscanf(line, "%15s", word) != 1) {
        return false;
    }
    for (char *p = word; *p; ++p) {
        *p = (char)toupper((unsigned char)*p);
    }
    if (strcmp(word, "EDES") == 0 || strcmp(word, "0") == 0) {
        *pType = EDES;
        return true;
    }
    if (strcmp(word, "SOS") == 0 || strcmp(word, "1") == 0) {
        *pType = SOS;
        return true;
    }
    return false;
}

/** Billentyűzetes beolvasásnál a bemenet vége hiba: üzenet és kilépés. */
static void readLineOrExit(char *line, int size) {
    if (!readLine(stdin, line, size)) {
        printf("%s\n", INPUT_ERROR_MESSAGE);
        exit(INPUT_ERROR_CODE);
    }
}

char* getTypeDescription(enum Type type) {
    switch (type) {
        case EDES:
            return "EDES";
        case SOS:
            return "SOS";
        default:
            return "UNDEFINED";
    }
}

void readCookiesDetails(Cookies_t *pCookies) {
    char line[LINE_LENGTH];

    printf("Süti neve (max. %d karakter): ", COOKIE_NAME_MAX_LENGTH);
    readLineOrExit(line, LINE_LENGTH);
    setName(pCookies, line);

    printf("Kalóriatartalom (pozitív egész): ");
    readLineOrExit(line, LINE_LENGTH);
    while (!parseCalories(line, &pCookies->calories)) {
        printf("Hibás érték, pozitív egész számot adj meg: ");
        readLineOrExit(line, LINE_LENGTH);
    }

    printf("Típus (EDES/SOS vagy 0/1): ");
    readLineOrExit(line, LINE_LENGTH);
    while (!parseType(line, &pCookies->type)) {
        printf("Hibás típus, EDES vagy SOS: ");
        readLineOrExit(line, LINE_LENGTH);
    }
    printf("\n");
}

bool readCookiesDetailsFromFile(FILE *input, Cookies_t *pCookies) {
    char nameLine[LINE_LENGTH], caloriesLine[LINE_LENGTH], typeLine[LINE_LENGTH];
    while (readLine(input, nameLine, LINE_LENGTH)) {
        if (!readLine(input, caloriesLine, LINE_LENGTH) || !readLine(input, typeLine, LINE_LENGTH)) {
            printf("Hiányos rekord az állomány végén (%s), kihagyva.\n", nameLine);
            return false;
        }
        if (!parseCalories(caloriesLine, &pCookies->calories) || !parseType(typeLine, &pCookies->type)) {
            printf("Hibás rekord (%s), kihagyva.\n", nameLine);
            continue;
        }
        setName(pCookies, nameLine);
        return true;
    }
    return false;
}

void printCookiesDetails(Cookies_t cookies) {
    printf("%s:\n", cookies.name);
    printf("\t- Kalória: %d kcal\n", cookies.calories);
    printf("\t- Típus: %s\n", getTypeDescription(cookies.type));
}
