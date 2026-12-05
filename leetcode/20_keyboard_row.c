/* 500. Keyboard Row: https://leetcode.com/problems/keyboard-row/ */
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/*
 * Közvetlen címzésű hasítótábla: a betűből (a..z) mint kulcsból kapjuk a sor számát.
 * Egy szó akkor jó, ha minden betűje ugyanabban a sorban van, mint az első.
 */
char** findWords(char** words, int wordsSize, int* returnSize) {
    static const char *rows[3] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
    int rowOf[26];
    for (int r = 0; r < 3; ++r) {
        for (const char *c = rows[r]; *c; ++c) {
            rowOf[*c - 'a'] = r;
        }
    }

    char **result = (char **)malloc(sizeof(char *) * (size_t)wordsSize);
    *returnSize = 0;
    for (int i = 0; i < wordsSize; ++i) {
        const char *word = words[i];
        int row = rowOf[tolower((unsigned char)word[0]) - 'a'];
        bool sameRow = true;
        for (const char *c = word; *c && sameRow; ++c) {
            sameRow = rowOf[tolower((unsigned char)*c) - 'a'] == row;
        }
        if (sameRow) {
            char *copy = (char *)malloc(strlen(word) + 1);
            strcpy(copy, word);
            result[(*returnSize)++] = copy;
        }
    }
    return result;
}
