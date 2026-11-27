#ifndef COOKIES_CONSTANTS_H
#define COOKIES_CONSTANTS_H

/*
 * A kurzus constants.h fájlja (Bevezető gyakorlat), kibővítve
 * a tömb-üzenetekkel és a beolvasási hibával.
 */

static const int MEMORY_ALLOCATION_ERROR_CODE = -1;
static const char MEMORY_ALLOCATION_ERROR_MESSAGE[] = "Error when allocating memory";

static const int FILE_OPENING_ERROR_CODE = -2;
static const char FILE_OPENING_ERROR_MESSAGE[] = "Error when opening file";

static const int INPUT_ERROR_CODE = -3;
static const char INPUT_ERROR_MESSAGE[] = "Error when reading input (unexpected end of input)";

static const char EMPTY_MESSAGE[] = "The array is empty";
static const char FULL_MESSAGE[] = "The array is full";
static const char INVALID_POSITION_MESSAGE[] = "Invalid position";

/** A sütiket tartalmazó bemeneti állomány neve. */
static const char COOKIES_INPUT_FILE[] = "cookies.txt";

#endif
