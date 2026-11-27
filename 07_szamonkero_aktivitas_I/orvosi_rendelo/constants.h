#ifndef MEDICALCENTER_CONSTANTS_H
#define MEDICALCENTER_CONSTANTS_H

#include <stdlib.h>
#include <stdio.h>

/* A bevezető gyakorlat konstansai */
static const int MEMORY_ALLOCATION_ERROR_CODE = -1;
static const char MEMORY_ALLOCATION_ERROR_MESSAGE[] = "Error when allocating memory\n";

static const int FILE_OPENING_ERROR_CODE = -2;
static const char FILE_OPENING_ERROR_MESSAGE[] = "Error when opening file\n";

static const char INVALID_INDEX_ERROR_MESSAGE[] = "Invalid index\n";
static const char DIVISION_BY_ZERO_ERROR_MESSAGE[] = "Division by zero\n";

/* Bővítés a rendelő gyakorlathoz */
static const int FILE_READING_ERROR_CODE = -3;
static const char FILE_READING_ERROR_MESSAGE[] = "Error when reading input data\n";

static const char FULL_MESSAGE[] = "The medical center is full, the patient has to wait\n";
static const char EMPTY_MESSAGE[] = "There are no patients in the medical center\n";

/* A konzolt jelölő név (a kurzusban "CON") */
static const char CONSOLE[] = "CON";

#endif
